/*
 * SPDX-File版权文本: 2022 乐鑫科技（上海）有限公司
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include "esp_check.h"             // 参数校验和错误处理宏
#include "led_strip_rmt_encoder.h" // RMT编码器相关定义

static const char *TAG = "led_rmt_encoder"; // 定义日志标签

typedef struct
{
    rmt_encoder_t base;           // 基础RMT编码器结构体
    rmt_encoder_t *bytes_encoder; // 字节编码器，用于编码RGB数据
    rmt_encoder_t *copy_encoder;  // 复制编码器，用于发送复位信号
    int state;                    // 编码状态机的状态
    rmt_symbol_word_t reset_code; // 复位信号的符号表示
} rmt_led_strip_encoder_t;

/**
 * @brief RMT编码器的核心实现，用于将LED灯带数据编码为RMT符号
 *
 * @param encoder RMT编码器句柄
 * @param channel RMT通道句柄
 * @param primary_data 主要数据（RGB或RGBW像素缓冲区）
 * @param data_size 数据大小（字节数）
 * @param ret_state 返回的编码状态
 *
 * @return 编码后的符号数量
 */
static size_t rmt_encode_led_strip(rmt_encoder_t *encoder, rmt_channel_handle_t channel, const void *primary_data, size_t data_size, rmt_encode_state_t *ret_state)
{
    rmt_led_strip_encoder_t *led_encoder = __containerof(encoder, rmt_led_strip_encoder_t, base); // 获取LED编码器对象
    rmt_encoder_handle_t bytes_encoder = led_encoder->bytes_encoder;                              // 获取字节编码器
    rmt_encoder_handle_t copy_encoder = led_encoder->copy_encoder;                                // 获取复制编码器
    rmt_encode_state_t session_state = 0;                                                         // 当前会话状态
    rmt_encode_state_t state = 0;                                                                 // 总体编码状态
    size_t encoded_symbols = 0;                                                                   // 已编码的符号数量

    switch (led_encoder->state)
    {
    case 0: // 发送RGB数据
        encoded_symbols += bytes_encoder->encode(bytes_encoder, channel, primary_data, data_size, &session_state);
        if (session_state & RMT_ENCODING_COMPLETE)
        {
            led_encoder->state = 1; // 当前会话完成，切换到下一个状态
        }
        if (session_state & RMT_ENCODING_MEM_FULL)
        {
            state |= RMT_ENCODING_MEM_FULL;
            goto out; // 如果内存不足，退出编码
        }
    // 跳转到下一个状态
    case 1: // 发送复位信号
        encoded_symbols += copy_encoder->encode(copy_encoder, channel, &led_encoder->reset_code,
                                                sizeof(led_encoder->reset_code), &session_state);
        if (session_state & RMT_ENCODING_COMPLETE)
        {
            led_encoder->state = 0; // 回到初始状态
            state |= RMT_ENCODING_COMPLETE;
        }
        if (session_state & RMT_ENCODING_MEM_FULL)
        {
            state |= RMT_ENCODING_MEM_FULL;
            goto out; // 如果内存不足，退出编码
        }
    }
out:
    *ret_state = state;     // 返回编码状态
    return encoded_symbols; // 返回已编码的符号数量
}

/**
 * @brief 删除LED灯带编码器并释放资源
 *
 * @param encoder RMT编码器句柄
 *
 * @return
 *      - ESP_OK: 删除成功
 *      - ESP_FAIL: 删除失败
 */
static esp_err_t rmt_del_led_strip_encoder(rmt_encoder_t *encoder)
{
    rmt_led_strip_encoder_t *led_encoder = __containerof(encoder, rmt_led_strip_encoder_t, base); // 获取LED编码器对象
    rmt_del_encoder(led_encoder->bytes_encoder);                                                  // 删除字节编码器
    rmt_del_encoder(led_encoder->copy_encoder);                                                   // 删除复制编码器
    free(led_encoder);                                                                            // 释放内存
    return ESP_OK;
}

/**
 * @brief 重置LED灯带编码器的状态
 *
 * @param encoder RMT编码器句柄
 *
 * @return
 *      - ESP_OK: 重置成功
 *      - ESP_FAIL: 重置失败
 */
static esp_err_t rmt_led_strip_encoder_reset(rmt_encoder_t *encoder)
{
    rmt_led_strip_encoder_t *led_encoder = __containerof(encoder, rmt_led_strip_encoder_t, base); // 获取LED编码器对象
    rmt_encoder_reset(led_encoder->bytes_encoder);                                                // 重置字节编码器
    rmt_encoder_reset(led_encoder->copy_encoder);                                                 // 重置复制编码器
    led_encoder->state = 0;                                                                       // 恢复到初始状态
    return ESP_OK;
}

/**
 * @brief 创建一个新的LED灯带RMT编码器
 *
 * @param config LED灯带编码器配置
 * @param ret_encoder 返回的RMT编码器句柄
 *
 * @return
 *      - ESP_OK: 创建成功
 *      - ESP_ERR_INVALID_ARG: 参数无效
 *      - ESP_ERR_NO_MEM: 内存不足
 */
esp_err_t rmt_new_led_strip_encoder(const led_strip_encoder_config_t *config, rmt_encoder_handle_t *ret_encoder)
{
    esp_err_t ret = ESP_OK;
    rmt_led_strip_encoder_t *led_encoder = NULL;
    ESP_GOTO_ON_FALSE(config && ret_encoder, ESP_ERR_INVALID_ARG, err, TAG, "参数无效"); // 检查输入参数有效性
    ESP_GOTO_ON_FALSE(config->led_model < LED_MODEL_INVALID, ESP_ERR_INVALID_ARG, err, TAG, "无效的LED型号");

    led_encoder = calloc(1, sizeof(rmt_led_strip_encoder_t)); // 分配内存
    ESP_GOTO_ON_FALSE(led_encoder, ESP_ERR_NO_MEM, err, TAG, "内存不足");

    // 初始化编码器接口
    led_encoder->base.encode = rmt_encode_led_strip;
    led_encoder->base.del = rmt_del_led_strip_encoder;
    led_encoder->base.reset = rmt_led_strip_encoder_reset;

    rmt_bytes_encoder_config_t bytes_encoder_config; // 字节编码器配置
    if (config->led_model == LED_MODEL_SK6812)
    {
        // SK6812的时序要求
        bytes_encoder_config = (rmt_bytes_encoder_config_t){
            .bit0 = {
                .level0 = 1,
                .duration0 = 0.3 * config->resolution / 1000000, // T0H=0.3us
                .level1 = 0,
                .duration1 = 0.9 * config->resolution / 1000000, // T0L=0.9us
            },
            .bit1 = {
                .level0 = 1,
                .duration0 = 0.6 * config->resolution / 1000000, // T1H=0.6us
                .level1 = 0,
                .duration1 = 0.6 * config->resolution / 1000000, // T1L=0.6us
            },
            .flags.msb_first = 1 // SK6812传输顺序：G7...G0R7...R0B7...B0(W7...W0)
        };
    }
    else if (config->led_model == LED_MODEL_WS2812)
    {
        // WS2812的时序要求
        bytes_encoder_config = (rmt_bytes_encoder_config_t){
            .bit0 = {
                .level0 = 1,
                .duration0 = 0.3 * config->resolution / 1000000, // T0H=0.3us
                .level1 = 0,
                .duration1 = 0.9 * config->resolution / 1000000, // T0L=0.9us
            },
            .bit1 = {
                .level0 = 1,
                .duration0 = 0.9 * config->resolution / 1000000, // T1H=0.9us
                .level1 = 0,
                .duration1 = 0.3 * config->resolution / 1000000, // T1L=0.3us
            },
            .flags.msb_first = 1 // WS2812传输顺序：G7...G0R7...R0B7...B0
        };
    }
    else
    {
        assert(false); // 不支持的LED型号
    }

    // 创建字节编码器
    ESP_GOTO_ON_ERROR(rmt_new_bytes_encoder(&bytes_encoder_config, &led_encoder->bytes_encoder), err, TAG, "创建字节编码器失败");

    // 创建复制编码器
    rmt_copy_encoder_config_t copy_encoder_config = {};
    ESP_GOTO_ON_ERROR(rmt_new_copy_encoder(&copy_encoder_config, &led_encoder->copy_encoder), err, TAG, "创建复制编码器失败");

    // 配置复位信号，默认持续时间为280us以兼容WS2812B-V5
    uint32_t reset_ticks = config->resolution / 1000000 * 280 / 2;
    led_encoder->reset_code = (rmt_symbol_word_t){
        .level0 = 0,
        .duration0 = reset_ticks,
        .level1 = 0,
        .duration1 = reset_ticks,
    };

    *ret_encoder = &led_encoder->base; // 返回RMT编码器句柄
    return ESP_OK;

err:
    if (led_encoder)
    {
        if (led_encoder->bytes_encoder)
        {
            rmt_del_encoder(led_encoder->bytes_encoder); // 删除字节编码器
        }
        if (led_encoder->copy_encoder)
        {
            rmt_del_encoder(led_encoder->copy_encoder); // 删除复制编码器
        }
        free(led_encoder); // 释放内存
    }
    return ret;
}
