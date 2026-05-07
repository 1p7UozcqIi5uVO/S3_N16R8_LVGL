/*
 * SPDX-FileCopyrightText: 2023-2025 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Apache-2.0
 */
/**
 * @file  esp_panel_drivers_conf.h
 * @brief ESP 面板驱动配置文件
 *
 * 该文件包含 ESP 面板驱动所需的所有配置。
 * 用户可以根据自己的需求修改这些配置。
 */

#pragma once

// *INDENT-OFF*

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////// Bus Configurations //////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * @brief 总线驱动可用性
 *
 * 启用或禁用在工厂类中使用的总线驱动。禁用以减少代码大小。
 * 设置为 `1` 启用,`0` 禁用。
 */
#define ESP_PANEL_DRIVERS_BUS_USE_ALL                   (1)
#if !ESP_PANEL_DRIVERS_BUS_USE_ALL
    #define ESP_PANEL_DRIVERS_BUS_USE_SPI               (0)
    #define ESP_PANEL_DRIVERS_BUS_USE_QSPI              (0)
    #define ESP_PANEL_DRIVERS_BUS_USE_RGB               (0)
    #define ESP_PANEL_DRIVERS_BUS_USE_I2C               (0)
    #define ESP_PANEL_DRIVERS_BUS_USE_MIPI_DSI          (0)
#endif // ESP_PANEL_DRIVERS_BUS_USE_ALL

/**
 * @brief 控制未使用的总线驱动是否编译
 *
 * 启用或禁用未使用的总线驱动的编译。
 * 当设置为 `0` 时,未使用的总线驱动代码将被排除以加快编译速度。此时,
 * 用户应确保不使用该总线驱动。
 *
 * 以 SPI 为例:
 * (CONF1 = ESP_PANEL_DRIVERS_BUS_USE_SPI, CONF2 = ESP_PANEL_DRIVERS_BUS_COMPILE_UNUSED_DRIVERS)
 *
 * | CONF1 | CONF2 | 驱动可用 ( = CONF1 ^ CONF2) | 工厂支持 ( = CONF1) |
 * |-------|-------|-------------------------------------|----------------------------|
 * |   0   |   0   |                 否                  |              否            |
 * |   1   |   0   |                 是                  |              是            |
 * |   0   |   1   |                 是                  |              否            |
 * |   1   |   1   |                 是                  |              是            |
 */
#define ESP_PANEL_DRIVERS_BUS_COMPILE_UNUSED_DRIVERS    (1)

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////// LCD Configurations ///////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * @brief LCD 驱动可用性
 *
 * 启用或禁用在工厂类中使用的 LCD 驱动。禁用以减少代码大小。
 * 设置为 `1` 启用,`0` 禁用。
 */
#define ESP_PANEL_DRIVERS_LCD_USE_ALL                   (1)
#if !ESP_PANEL_DRIVERS_LCD_USE_ALL
    #define ESP_PANEL_DRIVERS_LCD_USE_AXS15231B         (0)
    #define ESP_PANEL_DRIVERS_LCD_USE_EK9716B           (0)
    #define ESP_PANEL_DRIVERS_LCD_USE_EK79007           (0)
    #define ESP_PANEL_DRIVERS_LCD_USE_GC9A01            (0)
    #define ESP_PANEL_DRIVERS_LCD_USE_GC9B71            (0)
    #define ESP_PANEL_DRIVERS_LCD_USE_GC9503            (0)
    #define ESP_PANEL_DRIVERS_LCD_USE_HX8399            (0)
    #define ESP_PANEL_DRIVERS_LCD_USE_ILI9341           (0)
    #define ESP_PANEL_DRIVERS_LCD_USE_ILI9881C          (0)
    #define ESP_PANEL_DRIVERS_LCD_USE_JD9165            (0)
    #define ESP_PANEL_DRIVERS_LCD_USE_JD9365            (0)
    #define ESP_PANEL_DRIVERS_LCD_USE_NV3022B           (0)
    #define ESP_PANEL_DRIVERS_LCD_USE_SH8601            (0)
    #define ESP_PANEL_DRIVERS_LCD_USE_SPD2010           (0)
    #define ESP_PANEL_DRIVERS_LCD_USE_ST7262            (0)
    #define ESP_PANEL_DRIVERS_LCD_USE_ST7701            (0)
    #define ESP_PANEL_DRIVERS_LCD_USE_ST7703            (0)
    #define ESP_PANEL_DRIVERS_LCD_USE_ST7789            (0)
    #define ESP_PANEL_DRIVERS_LCD_USE_ST7796            (1)
    #define ESP_PANEL_DRIVERS_LCD_USE_ST77903           (0)
    #define ESP_PANEL_DRIVERS_LCD_USE_ST77916           (0)
    #define ESP_PANEL_DRIVERS_LCD_USE_ST77922           (0)
#endif // ESP_PANEL_DRIVERS_LCD_USE_ALL

/**
 * @brief 控制未使用的 LCD 驱动是否编译
 *
 * 启用或禁用未使用的 LCD 驱动的编译。
 * 当设置为 `0` 时,未使用的 LCD 驱动代码将被排除以加快编译速度。此时,
 * 用户应确保不使用该 LCD 驱动。
 *
 * 以 ILI9341 为例:
 * (CONF1 = ESP_PANEL_DRIVERS_LCD_USE_ILI9341, CONF2 = ESP_PANEL_DRIVERS_LCD_COMPILE_UNUSED_DRIVERS)
 *
 * | CONF1 | CONF2 | 驱动可用 ( = CONF1 ^ CONF2) | 工厂支持 ( = CONF1) |
 * |-------|-------|-------------------------------------|----------------------------|
 * |   0   |   0   |                 否                  |              否            |
 * |   1   |   0   |                 是                  |              是            |
 * |   0   |   1   |                 是                  |              否            |
 * |   1   |   1   |                 是                  |              是            |
 */
#define ESP_PANEL_DRIVERS_LCD_COMPILE_UNUSED_DRIVERS    (1)

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////// Touch Configurations /////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * @brief 触摸面板配置参数
 */
#define ESP_PANEL_DRIVERS_TOUCH_MAX_POINTS              (10)    // 支持的最大触摸点数
#define ESP_PANEL_DRIVERS_TOUCH_MAX_BUTTONS             (5)     // 支持的最大触摸按钮数

/**
 * @brief 触摸驱动可用性
 *
 * 启用或禁用在工厂类中使用的触摸驱动。禁用以减少代码大小。
 * 设置为 `1` 启用,`0` 禁用。
 */
#define ESP_PANEL_DRIVERS_TOUCH_USE_ALL                 (0)
#if !ESP_PANEL_DRIVERS_TOUCH_USE_ALL
    #define ESP_PANEL_DRIVERS_TOUCH_USE_AXS15231B       (0)
    #define ESP_PANEL_DRIVERS_TOUCH_USE_CHSC6540        (0)
    #define ESP_PANEL_DRIVERS_TOUCH_USE_CST816S         (0)
    #define ESP_PANEL_DRIVERS_TOUCH_USE_CST820          (0)
    #define ESP_PANEL_DRIVERS_TOUCH_USE_FT5x06          (0)
    #define ESP_PANEL_DRIVERS_TOUCH_USE_GT911           (0)
    #define ESP_PANEL_DRIVERS_TOUCH_USE_GT1151          (0)
    #define ESP_PANEL_DRIVERS_TOUCH_USE_SPD2010         (0)
    #define ESP_PANEL_DRIVERS_TOUCH_USE_ST1633          (0)
    #define ESP_PANEL_DRIVERS_TOUCH_USE_ST7123          (0)
    #define ESP_PANEL_DRIVERS_TOUCH_USE_STMPE610        (0)
    #define ESP_PANEL_DRIVERS_TOUCH_USE_TT21100         (0)
    #define ESP_PANEL_DRIVERS_TOUCH_USE_XPT2046         (1)
#endif // ESP_PANEL_DRIVERS_TOUCH_USE_ALL

/**
 * @brief 控制未使用的触摸驱动是否编译
 *
 * 启用或禁用未使用的触摸驱动的编译。
 * 当设置为 `0` 时,未使用的触摸驱动代码将被排除以加快编译速度。此时,
 * 用户应确保不使用该触摸驱动。
 *
 * 以 GT911 为例:
 * (CONF1 = ESP_PANEL_DRIVERS_TOUCH_USE_GT911, CONF2 = ESP_PANEL_DRIVERS_TOUCH_COMPILE_UNUSED_DRIVERS)
 *
 * | CONF1 | CONF2 | 驱动可用 ( = CONF1 ^ CONF2) | 工厂支持 ( = CONF1) |
 * |-------|-------|-------------------------------------|----------------------------|
 * |   0   |   0   |                 否                  |              否            |
 * |   1   |   0   |                 是                  |              是            |
 * |   0   |   1   |                 是                  |              否            |
 * |   1   |   1   |                 是                  |              是            |
 */
#define ESP_PANEL_DRIVERS_TOUCH_COMPILE_UNUSED_DRIVERS          (1)

#if ESP_PANEL_DRIVERS_TOUCH_USE_XPT2046 || ESP_PANEL_DRIVERS_TOUCH_COMPILE_UNUSED_DRIVERS
/**
 * @brief XPT2046 触摸面板特定配置
 */

#define ESP_PANEL_DRIVERS_TOUCH_XPT2046_Z_THRESHOLD             (400)  // 触摸检测的最小压力阈值

/**
 * @brief 启用中断 (PENIRQ) 输出模式
 *
 * 启用时,当检测到触摸时 XPT2046 在 PENIRQ 引脚输出低电平(全电源模式)。
 * 消耗更多功耗但提供中断能力。
 */
#define ESP_PANEL_DRIVERS_TOUCH_XPT2046_INTERRUPT_MODE          (1)

/**
 * @brief 保持内部电压参考开启
 *
 * 启用时,内部 Vref 在转换之间保持开启。功耗略高,
 * 但需要更少的事务来读取电池电压、辅助电压和温度。
 */
#define ESP_PANEL_DRIVERS_TOUCH_XPT2046_VREF_ON_MODE            (0)

/**
 * @brief 启用自动坐标转换
 *
 * 启用时,原始 ADC 值 (0-4096) 将转换为屏幕坐标。
 * 禁用时,必须手动调用 `process_coordinates` 来转换值。
 */
#define ESP_PANEL_DRIVERS_TOUCH_XPT2046_CONVERT_ADC_TO_COORDS   (1)

/**
 * @brief 启用数据结构锁定
 *
 * 启用时,驱动程序在读取期间锁定触摸位置数据结构。
 * 警告:可能导致意外崩溃。
 */
#define ESP_PANEL_DRIVERS_TOUCH_XPT2046_ENABLE_LOCKING          (0)
#endif // ESP_PANEL_DRIVERS_TOUCH_USE_XPT2046 || ESP_PANEL_DRIVERS_TOUCH_COMPILE_UNUSED_DRIVERS

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////// IO Expander Configurations //////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * @brief IO 扩展器驱动可用性
 *
 * 启用或禁用在工厂类中使用的 IO 扩展器驱动。禁用以减少代码大小。
 * 设置为 `1` 启用,`0` 禁用。
 */
#define ESP_PANEL_DRIVERS_EXPANDER_USE_ALL                      (0)
#if !ESP_PANEL_DRIVERS_EXPANDER_USE_ALL
    #define ESP_PANEL_DRIVERS_EXPANDER_USE_CH422G               (0)
    #define ESP_PANEL_DRIVERS_EXPANDER_USE_HT8574               (0)
    #define ESP_PANEL_DRIVERS_EXPANDER_USE_TCA95XX_8BIT         (0)
    #define ESP_PANEL_DRIVERS_EXPANDER_USE_TCA95XX_16BIT        (0)
#endif // ESP_PANEL_DRIVERS_EXPANDER_USE_ALL

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////// Backlight Configurations ///////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * @brief 背光驱动可用性
 *
 * 启用或禁用在工厂类中使用的背光驱动。禁用以减少代码大小。
 * 设置为 `1` 启用,`0` 禁用。
 */
#define ESP_PANEL_DRIVERS_BACKLIGHT_USE_ALL                     (1)
#if !ESP_PANEL_DRIVERS_BACKLIGHT_USE_ALL
    #define ESP_PANEL_DRIVERS_BACKLIGHT_USE_SWITCH_GPIO         (0)
    #define ESP_PANEL_DRIVERS_BACKLIGHT_USE_SWITCH_EXPANDER     (0)
    #define ESP_PANEL_DRIVERS_BACKLIGHT_USE_PWM_LEDC            (0)
    #define ESP_PANEL_DRIVERS_BACKLIGHT_USE_CUSTOM              (0)
#endif // ESP_PANEL_DRIVERS_BACKLIGHT_USE_ALL

/**
 * @brief 控制未使用的背光驱动是否编译
 *
 * 启用或禁用未使用的背光驱动的编译。
 * 当设置为 `0` 时,未使用的背光驱动代码将被排除以加快编译速度。此时,
 * 用户应确保不使用该背光驱动。
 *
 * 以 PWM_LEDC 为例:
 * (CONF1 = ESP_PANEL_DRIVERS_BACKLIGHT_USE_PWM_LEDC, CONF2 = ESP_PANEL_DRIVERS_BACKLIGHT_COMPILE_UNUSED_DRIVERS)
 *
 * | CONF1 | CONF2 | 驱动可用 ( = CONF1 ^ CONF2) | 工厂支持 ( = CONF1) |
 * |-------|-------|-------------------------------------|----------------------------|
 * |   0   |   0   |                 否                  |              否            |
 * |   1   |   0   |                 是                  |              是            |
 * |   0   |   1   |                 是                  |              否            |
 * |   1   |   1   |                 是                  |              是            |
 */
#define ESP_PANEL_DRIVERS_BACKLIGHT_COMPILE_UNUSED_DRIVERS     (1)

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////// File Version ///////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * 不要更改以下版本号。这些版本号用于检查此配置文件与库之间的兼容性。版本号规则:
 * 1. 主版本号不匹配:配置不兼容,必须使用库版本
 * 2. 次版本号不匹配:可能缺少新配置,建议更新
 * 3. 补丁版本号不匹配:不影响功能
 */
#define ESP_PANEL_DRIVERS_CONF_FILE_VERSION_MAJOR 1
#define ESP_PANEL_DRIVERS_CONF_FILE_VERSION_MINOR 1
#define ESP_PANEL_DRIVERS_CONF_FILE_VERSION_PATCH 0

// *INDENT-ON*
