/*
 * SPDX-FileCopyrightText: 2024-2025 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */
#pragma once

#include "sdkconfig.h"
#ifdef CONFIG_ARDUINO_RUNNING_CORE
#include <Arduino.h>
#endif
#include "esp_display_panel.hpp"
#include "lvgl.h"

// *INDENT-OFF*

/**
 * LVGL 相关参数，用户可自行调整
 */
#define LVGL_PORT_TICK_PERIOD_MS                (2) // LVGL tick 任务的周期，单位为毫秒

/**
 *
 * LVGL 缓冲区相关参数，用户可自行调整：
 *
 *  (如果启用了防撕裂功能，则这些参数将无效)
 *
 *  - 缓冲区内存类型分配：
 *      - MALLOC_CAP_SPIRAM: 在 PSRAM 中分配 LVGL 缓冲区
 *      - MALLOC_CAP_INTERNAL: 在 SRAM 中分配 LVGL 缓冲区
 *
 *      (SRAM 比 PSRAM 更快，但 PSRAM 容量更大)
 *      (对于 SPI/QSPI LCD，建议在 SRAM 中分配缓冲区，因为目前 SPI DMA 不直接支持 PSRAM)
 *
 *  - 缓冲区大小(以字节为单位)和数量：
 *      - 较大的缓冲区大小可以提高FPS，但它会占用更多内存。最大缓冲区大小为 `width * height`。
 *      - 缓冲区的数量应该是 1 或 2。
 */
#define LVGL_PORT_BUFFER_MALLOC_CAPS            (MALLOC_CAP_INTERNAL | MALLOC_CAP_DMA)  // 在 SRAM 中分配 LVGL 缓冲区，支持 DMA
// #define LVGL_PORT_BUFFER_MALLOC_CAPS            (MALLOC_CAP_SPIRAM)      // 在 PSRAM 中分配 LVGL 缓冲区
#define LVGL_PORT_BUFFER_SIZE_HEIGHT            (40)        // 40 行，约为 480*40*2*2 = 76KB，两个 buffer 共 153KB
#define LVGL_PORT_BUFFER_NUM                    (2)

/**
 * LVGL 定时器处理任务相关参数，用户可自行调整
 */
#define LVGL_PORT_TASK_MAX_DELAY_MS             (500)       // LVGL 定时器任务的最大延迟，单位为毫秒
#define LVGL_PORT_TASK_MIN_DELAY_MS             (2)         // LVGL 定时器任务的最小延迟，单位为毫秒
#define LVGL_PORT_TASK_STACK_SIZE               (8 * 1024)  // LVGL 定时器任务的堆栈大小，单位为字节
#define LVGL_PORT_TASK_PRIORITY                 (10)        // 提高优先级，避免被 WiFi 任务抢占
#ifdef ARDUINO_RUNNING_CORE
#define LVGL_PORT_TASK_CORE                     (ARDUINO_RUNNING_CORE)  // 使用 Arduino 时有效
#else
#define LVGL_PORT_TASK_CORE                     (0)                     // 使用 ESP-IDF 时有效
#endif
                                                            // LVGL 定时器任务的核心，`-1` 表示不指定核心
                                                            // 默认与主核心相同
                                                            // 仅当 SoC 支持双核时才能设置为 `1`
                                                            // 否则应设置为 `-1` 或 `0`

/**
 * 防撕裂相关配置，用户可自行调整。
 *
 *  (目前，此功能仅支持 RGB LCD 且 LVGL 版本必须 >= 8.3.9)
 */
/**
 * 设置防撕裂模式：
 *      - 0: 禁用防撕裂功能
 *      - 1: LCD 双缓冲 & LVGL 全刷新
 *      - 2: LCD 三缓冲 & LVGL 全刷新
 *      - 3: LCD 双缓冲 & LVGL 直接模式 (推荐)
 */
#ifdef CONFIG_LVGL_PORT_AVOID_TEARING_MODE
#define LVGL_PORT_AVOID_TEARING_MODE            (CONFIG_LVGL_PORT_AVOID_TEARING_MODE)
                                                        // 使用 ESP-IDF 时有效
#else
#define LVGL_PORT_AVOID_TEARING_MODE            (0)     // 使用 Arduino 时有效
#endif

#if LVGL_PORT_AVOID_TEARING_MODE != 0
/**
 * 启用防撕裂功能后，不支持 LVGL 软件旋转 `lv_disp_set_rotation()`。
 * 但是用户可以在此处设置旋转角度(0/90/180/270)，但这会降低 FPS。
 *
 * 设置旋转角度：
 *      - 0: 0 度
 *      - 90: 90 度
 *      - 180: 180 度
 *      - 270: 270 度
 */
#ifdef CONFIG_LVGL_PORT_ROTATION_DEGREE
#define LVGL_PORT_ROTATION_DEGREE               (CONFIG_LVGL_PORT_ROTATION_DEGREE)
                                                        // 使用 ESP-IDF 时有效
#else
#define LVGL_PORT_ROTATION_DEGREE               (0)     // 使用 Arduino 时有效
#endif

/**
 * 此处将根据不同防撕裂模式和旋转角度设置一些重要配置。
 * 这里不需要修改。
 *
 * 用户应在初始化 LCD 总线之前使用 `lcd_bus->configRgbFrameBufferNumber(LVGL_PORT_DISP_BUFFER_NUM);` 来设置缓冲区数量。如果出现屏幕偏移，请参阅 README 中的故障排除部分。
 */
#define LVGL_PORT_AVOID_TEAR                    (1)
// 根据不同模式设置缓冲区数量和刷新模式
#if LVGL_PORT_AVOID_TEARING_MODE == 1
    #define LVGL_PORT_DISP_BUFFER_NUM           (2)
    #define LVGL_PORT_FULL_REFRESH              (1)
#elif LVGL_PORT_AVOID_TEARING_MODE == 2
    #define LVGL_PORT_DISP_BUFFER_NUM           (3)
    #define LVGL_PORT_FULL_REFRESH              (1)
#elif LVGL_PORT_AVOID_TEARING_MODE == 3
    #define LVGL_PORT_DISP_BUFFER_NUM           (2)
    #define LVGL_PORT_DIRECT_MODE               (1)
#else
    #error "无效的防撕裂模式，请将宏 `LVGL_PORT_AVOID_TEARING_MODE` 设置为 `LVGL_PORT_AVOID_TEARING_MODE_*` 中的一个"
#endif
// 检查旋转
#if (LVGL_PORT_ROTATION_DEGREE != 0) && (LVGL_PORT_ROTATION_DEGREE != 90) && (LVGL_PORT_ROTATION_DEGREE != 180) && \
    (LVGL_PORT_ROTATION_DEGREE != 270)
    #error "无效的旋转角度，请设置为 0、90、180 或 270"
#elif LVGL_PORT_ROTATION_DEGREE != 0
    #ifdef LVGL_PORT_DISP_BUFFER_NUM
        #undef LVGL_PORT_DISP_BUFFER_NUM
        #define LVGL_PORT_DISP_BUFFER_NUM           (3)
    #endif
#endif
#endif /* LVGL_PORT_AVOID_TEARING_MODE */

// *INDENT-ON*

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 移植带有LCD和触摸屏的LVGL。此函数应在LCD和触摸屏初始化后调用。
 *
 * @param lcd LCD面板设备的指针，不能为nullptr
 * @param tp 触摸屏设备的指针，若不使用则设为nullptr
 *
 * @return 成功则返回true，否则返回false
 */
bool lvgl_port_init(esp_panel::drivers::LCD *lcd, esp_panel::drivers::Touch *tp);

/**
 * @brief 反初始化 LVGL 端口。
 *
 * @return 成功则返回true，否则返回false
 */
bool lvgl_port_deinit(void);

/**
 * @brief 锁定LVGL互斥锁。当不在LVGL任务中时，在调用任何LVGL API之前应调用此函数，
 *        之后应调用`lvgl_port_unlock()`函数。
 *
 * @param timeout_ms 互斥锁锁定的超时时间，单位为毫秒。如果超时时间设置为`-1`，将无限期等待。
 *
 * @return 成功则返回true，否则返回false
 */
bool lvgl_port_lock(int timeout_ms);

/**
 * @brief 解锁 LVGL 互斥锁。当不在 LVGL 任务中使用 LVGL API 后，应调用此函数，且之前应调用
 *        `lvgl_port_lock()` 函数。
 *
 * @return 成功则返回true，否则返回false
 */
bool lvgl_port_unlock(void);

#ifdef __cplusplus
}
#endif
