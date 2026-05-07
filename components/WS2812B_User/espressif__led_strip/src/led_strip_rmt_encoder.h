/*
 * SPDX-File版权文本: 2022 乐鑫科技（上海）有限公司
 *
 * SPDX-License-Identifier: Apache-2.0
 */
#pragma once

#include <stdint.h> // 标准整数类型定义
#include "driver/rmt_encoder.h" // RMT编码器相关定义
#include "led_strip_types.h" // LED灯带类型定义

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief LED灯带编码器配置结构体
 */
typedef struct {
    uint32_t resolution;   /*!< 编码器分辨率，单位为Hz */
    led_model_t led_model; /*!< LED型号，例如WS2812或SK6812 */
} led_strip_encoder_config_t;

/**
 * @brief 创建一个用于将LED灯带像素编码为RMT符号的编码器
 *
 * @param[in] config 编码器配置参数
 * @param[out] ret_encoder 返回的编码器句柄
 * @return
 *      - ESP_ERR_INVALID_ARG: 输入参数无效
 *      - ESP_ERR_NO_MEM: 创建编码器时内存不足
 *      - ESP_OK: 编码器创建成功
 *
 * @note
 *      - `resolution` 参数决定了RMT信号的时间精度，通常设置为10MHz。
 *      - `led_model` 参数指定LED灯带的型号，不同型号可能有不同的时序要求。
 */
esp_err_t rmt_new_led_strip_encoder(const led_strip_encoder_config_t *config, rmt_encoder_handle_t *ret_encoder);

#ifdef __cplusplus
}
#endif
