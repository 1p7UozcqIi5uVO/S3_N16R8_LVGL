/*
 * SPDX-File版权文本: 2022-2024 乐鑫科技（上海）有限公司
 *
 * SPDX-License-Identifier: Apache-2.0
 */
#include <stdlib.h>                // 标准库，用于动态内存分配
#include <string.h>                // 字符串操作函数
#include <sys/cdefs.h>             // 系统定义宏
#include "esp_log.h"               // 日志记录功能
#include "esp_check.h"             // 参数校验和错误处理宏
#include "driver/rmt_tx.h"         // RMT驱动，用于发送信号
#include "led_strip.h"             // LED灯带的头文件
#include "led_strip_interface.h"   // LED灯带接口定义
#include "led_strip_rmt_encoder.h" // RMT编码器相关定义

#define LED_STRIP_RMT_DEFAULT_RESOLUTION 10000000 // 默认RMT分辨率：10MHz
#define LED_STRIP_RMT_DEFAULT_TRANS_QUEUE_SIZE 4  // 默认传输队列大小
// 每个RMT通道的内存块大小（单位：字，4字节）
#if CONFIG_IDF_TARGET_ESP32 || CONFIG_IDF_TARGET_ESP32S2
#define LED_STRIP_RMT_DEFAULT_MEM_BLOCK_SYMBOLS 64 // ESP32/ESP32-S2默认内存块符号数
#else
#define LED_STRIP_RMT_DEFAULT_MEM_BLOCK_SYMBOLS 48 // 其他芯片默认内存块符号数
#endif

static const char *TAG = "led_strip_rmt"; // 定义日志标签

typedef struct
{
    led_strip_t base;                           // 基础LED灯带结构体
    rmt_channel_handle_t rmt_chan;              // RMT通道句柄
    rmt_encoder_handle_t strip_encoder;         // RMT编码器句柄
    uint32_t strip_len;                         // 灯带长度（像素数）
    uint8_t bytes_per_pixel;                    // 每个像素占用的字节数
    led_color_component_format_t component_fmt; // 颜色分量格式
    uint8_t pixel_buf[];                        // 像素缓冲区
} led_strip_rmt_obj;

/**
 * @brief 设置指定像素的RGB颜色
 *
 * @param strip LED灯带句柄
 * @param index 要设置的像素索引
 * @param red 红色分量值
 * @param green 绿色分量值
 * @param blue 蓝色分量值
 *
 * @return
 *      - ESP_OK: 成功设置像素颜色
 *      - ESP_ERR_INVALID_ARG: 参数无效
 */
static esp_err_t led_strip_rmt_set_pixel(led_strip_t *strip, uint32_t index, uint32_t red, uint32_t green, uint32_t blue)
{
    led_strip_rmt_obj *rmt_strip = __containerof(strip, led_strip_rmt_obj, base);                       // 获取RMT灯带对象
    ESP_RETURN_ON_FALSE(index < rmt_strip->strip_len, ESP_ERR_INVALID_ARG, TAG, "索引超出最大LED数量"); // 检查索引是否有效

    led_color_component_format_t component_fmt = rmt_strip->component_fmt; // 获取颜色分量格式
    uint32_t start = index * rmt_strip->bytes_per_pixel;                   // 计算像素起始位置
    uint8_t *pixel_buf = rmt_strip->pixel_buf;                             // 获取像素缓冲区指针

    // 设置RGB颜色分量
    pixel_buf[start + component_fmt.format.r_pos] = red & 0xFF;
    pixel_buf[start + component_fmt.format.g_pos] = green & 0xFF;
    pixel_buf[start + component_fmt.format.b_pos] = blue & 0xFF;
    if (component_fmt.format.num_components > 3)
    { // 如果支持白色分量，清零
        pixel_buf[start + component_fmt.format.w_pos] = 0;
    }

    return ESP_OK;
}

/**
 * @brief 设置指定像素的RGBW颜色
 *
 * @param strip LED灯带句柄
 * @param index 要设置的像素索引
 * @param red 红色分量值
 * @param green 绿色分量值
 * @param blue 蓝色分量值
 * @param white 白色分量值
 *
 * @return
 *      - ESP_OK: 成功设置像素颜色
 *      - ESP_ERR_INVALID_ARG: 参数无效
 */
static esp_err_t led_strip_rmt_set_pixel_rgbw(led_strip_t *strip, uint32_t index, uint32_t red, uint32_t green, uint32_t blue, uint32_t white)
{
    led_strip_rmt_obj *rmt_strip = __containerof(strip, led_strip_rmt_obj, base);                                // 获取RMT灯带对象
    led_color_component_format_t component_fmt = rmt_strip->component_fmt;                                       // 获取颜色分量格式
    ESP_RETURN_ON_FALSE(index < rmt_strip->strip_len, ESP_ERR_INVALID_ARG, TAG, "索引超出最大LED数量");          // 检查索引是否有效
    ESP_RETURN_ON_FALSE(component_fmt.format.num_components == 4, ESP_ERR_INVALID_ARG, TAG, "LED不支持4个分量"); // 检查是否支持白色分量

    uint32_t start = index * rmt_strip->bytes_per_pixel; // 计算像素起始位置
    uint8_t *pixel_buf = rmt_strip->pixel_buf;           // 获取像素缓冲区指针

    // 设置RGBW颜色分量
    pixel_buf[start + component_fmt.format.r_pos] = red & 0xFF;
    pixel_buf[start + component_fmt.format.g_pos] = green & 0xFF;
    pixel_buf[start + component_fmt.format.b_pos] = blue & 0xFF;
    pixel_buf[start + component_fmt.format.w_pos] = white & 0xFF;

    return ESP_OK;
}

/**
 * @brief 刷新内存中的颜色到LED灯带
 *
 * @param strip LED灯带句柄
 *
 * @return
 *      - ESP_OK: 刷新成功
 *      - ESP_FAIL: 刷新失败
 */
static esp_err_t led_strip_rmt_refresh(led_strip_t *strip)
{
    led_strip_rmt_obj *rmt_strip = __containerof(strip, led_strip_rmt_obj, base); // 获取RMT灯带对象
    rmt_transmit_config_t tx_conf = {
        .loop_count = 0, // 不循环发送
    };

    // 启用RMT通道并发送数据
    ESP_RETURN_ON_ERROR(rmt_enable(rmt_strip->rmt_chan), TAG, "启用RMT通道失败");
    ESP_RETURN_ON_ERROR(rmt_transmit(rmt_strip->rmt_chan, rmt_strip->strip_encoder, rmt_strip->pixel_buf,
                                     rmt_strip->strip_len * rmt_strip->bytes_per_pixel, &tx_conf),
                        TAG, "通过RMT发送像素失败");
    ESP_RETURN_ON_ERROR(rmt_tx_wait_all_done(rmt_strip->rmt_chan, -1), TAG, "刷新RMT通道失败");
    ESP_RETURN_ON_ERROR(rmt_disable(rmt_strip->rmt_chan), TAG, "禁用RMT通道失败");
    return ESP_OK;
}

/**
 * @brief 清除LED灯带（关闭所有LED）
 *
 * @param strip LED灯带句柄
 *
 * @return
 *      - ESP_OK: 清除成功
 *      - ESP_FAIL: 清除失败
 */
static esp_err_t led_strip_rmt_clear(led_strip_t *strip)
{
    led_strip_rmt_obj *rmt_strip = __containerof(strip, led_strip_rmt_obj, base); // 获取RMT灯带对象
    // 将缓冲区清零以关闭所有LED
    memset(rmt_strip->pixel_buf, 0, rmt_strip->strip_len * rmt_strip->bytes_per_pixel);
    return led_strip_rmt_refresh(strip); // 刷新灯带
}

/**
 * @brief 释放LED灯带资源
 *
 * @param strip LED灯带句柄
 *
 * @return
 *      - ESP_OK: 释放成功
 *      - ESP_FAIL: 释放失败
 */
static esp_err_t led_strip_rmt_del(led_strip_t *strip)
{
    led_strip_rmt_obj *rmt_strip = __containerof(strip, led_strip_rmt_obj, base); // 获取RMT灯带对象
    ESP_RETURN_ON_ERROR(rmt_del_channel(rmt_strip->rmt_chan), TAG, "删除RMT通道失败");
    ESP_RETURN_ON_ERROR(rmt_del_encoder(rmt_strip->strip_encoder), TAG, "删除RMT编码器失败");
    free(rmt_strip); // 释放内存
    return ESP_OK;
}

/**
 * @brief 创建一个新的RMT设备实例
 *
 * @param led_config LED灯带配置
 * @param rmt_config RMT配置
 * @param ret_strip 返回的LED灯带句柄
 *
 * @return
 *      - ESP_OK: 创建成功
 *      - ESP_ERR_INVALID_ARG: 参数无效
 *      - ESP_ERR_NO_MEM: 内存不足
 */
esp_err_t led_strip_new_rmt_device(const led_strip_config_t *led_config, const led_strip_rmt_config_t *rmt_config, led_strip_handle_t *ret_strip)
{
    led_strip_rmt_obj *rmt_strip = NULL; // 初始化RMT灯带对象
    esp_err_t ret = ESP_OK;
    ESP_GOTO_ON_FALSE(led_config && rmt_config && ret_strip, ESP_ERR_INVALID_ARG, err, TAG, "参数无效"); // 检查输入参数有效性

    led_color_component_format_t component_fmt = led_config->color_component_format; // 获取颜色分量格式
    // 如果未指定RGB顺序，默认使用GRB顺序
    if (component_fmt.format_id == 0)
    {
        component_fmt = LED_STRIP_COLOR_COMPONENT_FMT_GRB;
    }
    // 验证颜色分量格式的有效性
    uint8_t mask = 0;
    if (component_fmt.format.num_components == 3)
    { // RGB模式
        mask = BIT(component_fmt.format.r_pos) | BIT(component_fmt.format.g_pos) | BIT(component_fmt.format.b_pos);
        ESP_RETURN_ON_FALSE(mask == 0x07, ESP_ERR_INVALID_ARG, TAG, "颜色分量顺序无效");
    }
    else if (component_fmt.format.num_components == 4)
    { // RGBW模式
        mask = BIT(component_fmt.format.r_pos) | BIT(component_fmt.format.g_pos) | BIT(component_fmt.format.b_pos) | BIT(component_fmt.format.w_pos);
        ESP_RETURN_ON_FALSE(mask == 0x0F, ESP_ERR_INVALID_ARG, TAG, "颜色分量顺序无效");
    }
    else
    {
        ESP_RETURN_ON_FALSE(false, ESP_ERR_INVALID_ARG, TAG, "无效的颜色分量数量：%d", component_fmt.format.num_components);
    }

    uint8_t bytes_per_pixel = component_fmt.format.num_components;                             // 每个像素占用的字节数
    rmt_strip = calloc(1, sizeof(led_strip_rmt_obj) + led_config->max_leds * bytes_per_pixel); // 分配内存
    ESP_GOTO_ON_FALSE(rmt_strip, ESP_ERR_NO_MEM, err, TAG, "内存不足");

    uint32_t resolution = rmt_config->resolution_hz ? rmt_config->resolution_hz : LED_STRIP_RMT_DEFAULT_RESOLUTION; // 获取分辨率
    rmt_clock_source_t clk_src = RMT_CLK_SRC_DEFAULT;                                                               // 默认时钟源
    if (rmt_config->clk_src)
    {
        clk_src = rmt_config->clk_src; // 使用用户指定的时钟源
    }
    size_t mem_block_symbols = LED_STRIP_RMT_DEFAULT_MEM_BLOCK_SYMBOLS; // 默认内存块符号数
    if (rmt_config->mem_block_symbols)
    {
        mem_block_symbols = rmt_config->mem_block_symbols; // 使用用户指定的内存块符号数
    }

    // 配置RMT通道
    rmt_tx_channel_config_t rmt_chan_config = {
        .clk_src = clk_src,
        .gpio_num = led_config->strip_gpio_num,
        .mem_block_symbols = mem_block_symbols,
        .resolution_hz = resolution,
        .trans_queue_depth = LED_STRIP_RMT_DEFAULT_TRANS_QUEUE_SIZE,
        .flags.with_dma = rmt_config->flags.with_dma,
        .flags.invert_out = led_config->flags.invert_out,
    };
    ESP_GOTO_ON_ERROR(rmt_new_tx_channel(&rmt_chan_config, &rmt_strip->rmt_chan), err, TAG, "创建RMT TX通道失败");

    // 配置LED灯带编码器
    led_strip_encoder_config_t strip_encoder_conf = {
        .resolution = resolution,
        .led_model = led_config->led_model};
    ESP_GOTO_ON_ERROR(rmt_new_led_strip_encoder(&strip_encoder_conf, &rmt_strip->strip_encoder), err, TAG, "创建LED灯带编码器失败");

    // 初始化RMT灯带对象
    rmt_strip->component_fmt = component_fmt;
    rmt_strip->bytes_per_pixel = bytes_per_pixel;
    rmt_strip->strip_len = led_config->max_leds;
    rmt_strip->base.set_pixel = led_strip_rmt_set_pixel;
    rmt_strip->base.set_pixel_rgbw = led_strip_rmt_set_pixel_rgbw;
    rmt_strip->base.refresh = led_strip_rmt_refresh;
    rmt_strip->base.clear = led_strip_rmt_clear;
    rmt_strip->base.del = led_strip_rmt_del;

    *ret_strip = &rmt_strip->base; // 返回LED灯带句柄
    return ESP_OK;

err:
    if (rmt_strip)
    {
        if (rmt_strip->rmt_chan)
        {
            rmt_del_channel(rmt_strip->rmt_chan); // 删除RMT通道
        }
        if (rmt_strip->strip_encoder)
        {
            rmt_del_encoder(rmt_strip->strip_encoder); // 删除RMT编码器
        }
        free(rmt_strip); // 释放内存
    }
    return ret;
}
