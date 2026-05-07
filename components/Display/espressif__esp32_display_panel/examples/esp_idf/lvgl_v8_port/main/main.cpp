/*
 * SPDX-FileCopyrightText: 2025 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include "esp_check.h"
#include "esp_display_panel.hpp"
#include "esp_lib_utils.h"
#include "lvgl.h"
#include "lvgl_v8_port.h"
#include "lv_demos.h"

// 是否使用外部LCD初始化命令 (0: 使用默认配置, 1: 使用自定义初始化命令)
#define EXAMPLE_LCD_USE_EXTERNAL_INIT_CMD   (0)

// 使用显示面板驱动命名空间
using namespace esp_panel::drivers;
// 使用开发板驱动命名空间
using namespace esp_panel::board;

// 日志标签,用于标识输出的日志信息
static const char *TAG = "example";

#if EXAMPLE_LCD_USE_EXTERNAL_INIT_CMD
// 外部LCD初始化命令数组 (仅在 EXAMPLE_LCD_USE_EXTERNAL_INIT_CMD 为 1 时生效)
// 格式: {命令字, {数据数组}, 数据大小, 延迟时间(毫秒)}
static const esp_panel_lcd_vendor_init_cmd_t external_init_cmd[] = {
//  {cmd, { data }, data_size, delay_ms}
    // {0xFF, (uint8_t []){0x77, 0x01, 0x00, 0x00, 0x13}, 5, 0},  // 示例命令: 进入特定模式
    // {0xEF, (uint8_t []){0x08}, 1, 0},                          // 示例命令: 设置参数
    // {0xFF, (uint8_t []){0x77, 0x01, 0x00, 0x00, 0x10}, 5, 0},  // 示例命令: 退出特定模式
    // ...
};
#endif // EXAMPLE_LCD_USE_EXTERNAL_INIT_CMD

extern "C" void app_main()
{
    Board *board = new Board();
    assert(board);

    ESP_LOGI(TAG, "Initializing board");
    ESP_UTILS_CHECK_FALSE_EXIT(board->init(), "Board init failed");

#if LVGL_PORT_AVOID_TEARING_MODE
    {
        auto lcd = board->getLCD();
        // When avoid tearing function is enabled, the frame buffer number should be set in the board driver
        lcd->configFrameBufferNumber(LVGL_PORT_DISP_BUFFER_NUM);
#   if ESP_PANEL_DRIVERS_BUS_ENABLE_RGB && CONFIG_IDF_TARGET_ESP32S3
        auto lcd_bus = lcd->getBus();
        /**
         * As the anti-tearing feature typically consumes more PSRAM bandwidth, for the ESP32-S3, we need to utilize the
         * "bounce buffer" functionality to enhance the RGB data bandwidth.
         * This feature will consume `bounce_buffer_size * bytes_per_pixel * 2` of SRAM memory.
         */
        if (lcd_bus->getBasicAttributes().type == ESP_PANEL_BUS_TYPE_RGB) {
            static_cast<BusRGB *>(lcd_bus)->configRGB_BounceBufferSize(lcd->getFrameWidth() * 10);
        }
#   endif
    }
#endif // LVGL_PORT_AVOID_TEARING_MODE

#if EXAMPLE_LCD_USE_EXTERNAL_INIT_CMD
    // 如果使用外部LCD初始化命令
    ESP_LOGI(TAG, "Using external LCD init command");
    {
        // 获取LCD对象指针
        auto lcd = board->getLCD();
        // 配置并执行外部初始化命令
        // 参数: 命令数组, 命令数量
        // 如果初始化失败,程序会退出并打印错误信息
        ESP_UTILS_CHECK_FALSE_EXIT(
            lcd->configVendorCommands(external_init_cmd, sizeof(external_init_cmd) / sizeof(external_init_cmd[0])),
            "LCD init failed"
        );
    }
    /**
     * 此外,你也可以获取其他设备(如触摸屏)的句柄,并使用 `config*()` 函数来
     * 配置或替换默认参数,但必须在调用 `board->begin()` 之前完成。
     * 注意: board->begin() 会启动所有硬件设备,所以在此之前应该完成所有配置。
     */
#endif // EXAMPLE_LCD_USE_EXTERNAL_INIT_CMD

    // 启动开发板上的所有硬件设备 (LCD、触摸屏等)
    // 如果启动失败,程序会退出并打印错误信息
    ESP_UTILS_CHECK_FALSE_EXIT(board->begin(), "Board begin failed");

    // 打印日志信息: 开始初始化LVGL图形库
    ESP_LOGI(TAG, "Initializing LVGL");
    // 初始化LVGL端口,将LCD和触摸屏与LVGL连接
    // 参数: LCD设备指针, 触摸屏设备指针
    ESP_UTILS_CHECK_FALSE_EXIT(lvgl_port_init(board->getLCD(), board->getTouch()), "LVGL init failed");

    // 打印日志信息: 开始创建用户界面
    ESP_LOGI(TAG, "Creating UI");
    /* 加锁互斥量,因为LVGL的API不是线程安全的,需要保证操作原子性 */
    lvgl_port_lock(-1);

    // 以下为LVGL提供的演示程序,取消注释即可运行不同的演示:
    // lv_demo_widgets();    // 演示1: 基础组件演示 (按钮、滑块、开关等)
    // lv_demo_benchmark();  // 演示2: 性能测试演示 (测试LVGL的渲染性能)
    lv_demo_music();        // 演示3: 音乐播放器界面演示 (显示UI效果)
    // lv_demo_stress();     // 演示4: 压力测试演示 (大量对象测试)

    /* 释放互斥量 */
    lvgl_port_unlock();
}
