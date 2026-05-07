/*
 * SPDX-File版权文本: 2022-2024 乐鑫科技（上海）有限公司
 *
 * SPDX-License-Identifier: Apache-2.0
 */
#pragma once

#include <stdint.h> // 标准整数类型定义

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief LED灯带句柄类型
     * @note 用于表示LED灯带的抽象句柄。
     */
    typedef struct led_strip_t *led_strip_handle_t;

    /**
     * @brief LED灯带型号
     * @note 不同的LED型号可能有不同的时序参数，因此需要区分它们。
     */
    typedef enum
    {
        LED_MODEL_WS2812, /*!< LED灯带型号：WS2812 */
        LED_MODEL_SK6812, /*!< LED灯带型号：SK6812 */
        LED_MODEL_INVALID /*!< 无效的LED灯带型号 */
    } led_model_t;

    /**
     * @brief LED颜色分量格式
     * @note 该格式用于指定每个像素中颜色分量的顺序以及颜色分量的数量。
     */
    typedef union
    {
        struct format_layout
        {
            uint32_t r_pos : 2;          /*!< 红色通道在颜色顺序中的位置：0~3 */
            uint32_t g_pos : 2;          /*!< 绿色通道在颜色顺序中的位置：0~3 */
            uint32_t b_pos : 2;          /*!< 蓝色通道在颜色顺序中的位置：0~3 */
            uint32_t w_pos : 2;          /*!< 白色通道在颜色顺序中的位置：0~3 */
            uint32_t reserved : 21;      /*!< 保留位 */
            uint32_t num_components : 3; /*!< 每个像素的颜色分量数量：3或4。如果设置为0，则默认为3 */
        } format;                        /*!< 格式布局 */
        uint32_t format_id;              /*!< 格式ID，用于快速比较格式 */
    } led_color_component_format_t;

/// 辅助宏，用于设置颜色分量格式
#define LED_STRIP_COLOR_COMPONENT_FMT_GRB \
    (led_color_component_format_t) { .format = {.r_pos = 1, .g_pos = 0, .b_pos = 2, .w_pos = 3, .reserved = 0, .num_components = 3} }
#define LED_STRIP_COLOR_COMPONENT_FMT_GRBW \
    (led_color_component_format_t) { .format = {.r_pos = 1, .g_pos = 0, .b_pos = 2, .w_pos = 3, .reserved = 0, .num_components = 4} }
#define LED_STRIP_COLOR_COMPONENT_FMT_RGB \
    (led_color_component_format_t) { .format = {.r_pos = 0, .g_pos = 1, .b_pos = 2, .w_pos = 3, .reserved = 0, .num_components = 3} }
#define LED_STRIP_COLOR_COMPONENT_FMT_RGBW \
    (led_color_component_format_t) { .format = {.r_pos = 0, .g_pos = 1, .b_pos = 2, .w_pos = 3, .reserved = 0, .num_components = 4} }

    /**
     * @brief LED灯带通用配置
     * @note 这些配置不特定于任何后端外设。
     */
    typedef struct
    {
        int strip_gpio_num;                                  /*!< 用于LED灯带的GPIO编号 */
        uint32_t max_leds;                                   /*!< 单个灯带中可控制的最大LED数量 */
        led_model_t led_model;                               /*!< 指定LED灯带型号（例如WS2812、SK6812） */
        led_color_component_format_t color_component_format; /*!< 指定每个像素中颜色分量的顺序。
                                                                  使用辅助宏（如`LED_STRIP_COLOR_COMPONENT_FMT_GRB`）来设置格式 */
        /*!< LED灯带额外驱动标志 */
        struct led_strip_extra_flags
        {
            uint32_t invert_out : 1; /*!< 反转输出信号 */
        } flags;                     /*!< 额外驱动标志 */
    } led_strip_config_t;

#ifdef __cplusplus
}
#endif
