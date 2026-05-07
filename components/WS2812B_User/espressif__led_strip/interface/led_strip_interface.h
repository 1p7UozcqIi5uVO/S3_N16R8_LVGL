/*
 * SPDX-File版权文本: 2022 乐鑫科技（上海）有限公司
 *
 * SPDX-License-Identifier: Apache-2.0
 */
#pragma once

#include <stdint.h>  // 标准整数类型定义
#include "esp_err.h" // ESP错误码定义

#ifdef __cplusplus
extern "C"
{
#endif

    typedef struct led_strip_t led_strip_t; /*!< LED灯带类型 */

    /**
     * @brief LED灯带接口定义
     * @note 该结构体定义了LED灯带的核心操作接口，包括设置像素颜色、刷新灯带、清除灯带和释放资源等功能。
     */
    struct led_strip_t
    {
        /**
         * @brief 设置指定像素的RGB颜色
         *
         * @param strip LED灯带句柄
         * @param index 要设置的像素索引
         * @param red 红色分量值（范围：0~255）
         * @param green 绿色分量值（范围：0~255）
         * @param blue 蓝色分量值（范围：0~255）
         *
         * @return
         *      - ESP_OK: 成功设置指定像素的RGB颜色
         *      - ESP_ERR_INVALID_ARG: 参数无效导致设置失败
         *      - ESP_FAIL: 其他错误导致设置失败
         */
        esp_err_t (*set_pixel)(led_strip_t *strip, uint32_t index, uint32_t red, uint32_t green, uint32_t blue);

        /**
         * @brief 设置指定像素的RGBW颜色
         * @note 与 `set_pixel` 类似，但额外设置了白色分量。
         *
         * @param strip LED灯带句柄
         * @param index 要设置的像素索引
         * @param red 红色分量值（范围：0~255）
         * @param green 绿色分量值（范围：0~255）
         * @param blue 蓝色分量值（范围：0~255）
         * @param white 白色分量值（范围：0~255）
         *
         * @return
         *      - ESP_OK: 成功设置指定像素的RGBW颜色
         *      - ESP_ERR_INVALID_ARG: 参数无效导致设置失败
         *      - ESP_FAIL: 其他错误导致设置失败
         */
        esp_err_t (*set_pixel_rgbw)(led_strip_t *strip, uint32_t index, uint32_t red, uint32_t green, uint32_t blue, uint32_t white);

        /**
         * @brief 刷新内存中的颜色到LED灯带
         * @note 在更新内存中的颜色后，需要调用此接口将颜色刷新到灯带。
         *
         * @param strip LED灯带句柄
         *
         * @return
         *      - ESP_OK: 刷新成功
         *      - ESP_FAIL: 刷新失败
         */
        esp_err_t (*refresh)(led_strip_t *strip);

        /**
         * @brief 清除LED灯带（关闭所有LED）
         * @note 该接口会将灯带上的所有LED关闭。
         *
         * @param strip LED灯带句柄
         *
         * @return
         *      - ESP_OK: 清除成功
         *      - ESP_FAIL: 清除失败
         */
        esp_err_t (*clear)(led_strip_t *strip);

        /**
         * @brief 释放LED灯带资源
         * @note 该接口用于释放与LED灯带相关的资源，例如内存和硬件资源。
         *
         * @param strip LED灯带句柄
         *
         * @return
         *      - ESP_OK: 释放成功
         *      - ESP_FAIL: 释放失败
         */
        esp_err_t (*del)(led_strip_t *strip);
    };

#ifdef __cplusplus
}
#endif
