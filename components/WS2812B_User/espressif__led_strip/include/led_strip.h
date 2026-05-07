/*
 * SPDX-File版权文本: 2022-2024 乐鑫科技（上海）有限公司
 *
 * SPDX-License-Identifier: Apache-2.0
 */
#pragma once

#include <stdint.h>
#include "esp_err.h"
#include "led_strip_rmt.h"
#include "led_strip_spi.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 为指定像素设置RGB颜色
 *
 * @param strip: LED灯带句柄
 * @param index: 要设置的像素索引
 * @param red: 颜色的红色分量
 * @param green: 颜色的绿色分量
 * @param blue: 颜色的蓝色分量
 *
 * @return
 *      - ESP_OK: 成功为指定像素设置RGB颜色
 *      - ESP_ERR_INVALID_ARG: 设置失败，参数无效
 *      - ESP_FAIL: 设置失败，其他错误发生
 */
esp_err_t led_strip_set_pixel(led_strip_handle_t strip, uint32_t index, uint32_t red, uint32_t green, uint32_t blue);

/**
 * @brief 为指定像素设置RGBW颜色
 *
 * @note 仅当LED灯带支持白色分量时调用此函数（例如SK6812-RGBW）
 * @note 如果只需设置RGB部分并绕过白色分量，请参考 `led_strip_set_pixel`
 *
 * @param strip: LED灯带句柄
 * @param index: 要设置的像素索引
 * @param red: 颜色的红色分量
 * @param green: 颜色的绿色分量
 * @param blue: 颜色的蓝色分量
 * @param white: 独立的白色分量
 *
 * @return
 *      - ESP_OK: 成功为指定像素设置RGBW颜色
 *      - ESP_ERR_INVALID_ARG: 设置失败，参数无效
 *      - ESP_FAIL: 设置失败，其他错误发生
 */
esp_err_t led_strip_set_pixel_rgbw(led_strip_handle_t strip, uint32_t index, uint32_t red, uint32_t green, uint32_t blue, uint32_t white);

/**
 * @brief 为指定像素设置HSV颜色
 *
 * @param strip: LED灯带句柄
 * @param index: 要设置的像素索引
 * @param hue: 颜色的色调分量（范围：0 - 360）
 * @param saturation: 颜色的饱和度分量（范围：0 - 255，从0 - 1重新缩放。例如saturation = 0.5，缩放为127）
 * @param value: 颜色的明度分量（范围：0 - 255，从0 - 1重新缩放。例如value = 0.5，缩放为127）
 *
 * @return
 *      - ESP_OK: 成功为指定像素设置HSV颜色
 *      - ESP_ERR_INVALID_ARG: 设置失败，参数无效
 *      - ESP_FAIL: 设置失败，其他错误发生
 */
esp_err_t led_strip_set_pixel_hsv(led_strip_handle_t strip, uint32_t index, uint16_t hue, uint8_t saturation, uint8_t value);

/**
 * @brief 刷新内存中的颜色到LED灯带
 *
 * @param strip: LED灯带句柄
 *
 * @return
 *      - ESP_OK: 刷新成功
 *      - ESP_FAIL: 刷新失败，发生其他错误
 *
 * @note:
 *      在内存中更新LED颜色后，需要调用此API将颜色刷新到灯带。
 */
esp_err_t led_strip_refresh(led_strip_handle_t strip);

/**
 * @brief 清除LED灯带（关闭所有LED）
 *
 * @param strip: LED灯带句柄
 *
 * @return
 *      - ESP_OK: 成功清除LED
 *      - ESP_FAIL: 清除失败，发生其他错误
 */
esp_err_t led_strip_clear(led_strip_handle_t strip);

/**
 * @brief 释放LED灯带资源
 *
 * @param strip: LED灯带句柄
 *
 * @return
 *      - ESP_OK: 成功释放资源
 *      - ESP_FAIL: 释放失败，发生错误
 */
esp_err_t led_strip_del(led_strip_handle_t strip);

#ifdef __cplusplus
}
#endif
