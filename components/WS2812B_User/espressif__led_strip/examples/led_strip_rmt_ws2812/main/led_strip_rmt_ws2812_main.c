/*
 * SPDX-FileCopyrightText: 2023-2024 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Unlicense OR CC0-1.0
 */
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "led_strip.h"
#include "esp_log.h"
#include "esp_err.h"

// GPIO引脚分配
#define LED_STRIP_GPIO_PIN 2

// LED灯带中的LED数量
#define LED_STRIP_LED_COUNT 24

// RMT计数器时钟频率，10MHz分辨率，1个tick等于0.1微秒（LED灯带需要高分辨率）
#define LED_STRIP_RMT_RES_HZ (10 * 1000 * 1000)
static const char *TAG = "example";

/**
 * 配置并初始化LED灯带
 *
 * 该函数通过设置一般参数和后端（RMT）参数来配置LED灯带，
 * 然后使用这些配置创建一个新的LED灯带对象。
 *
 * @return led_strip_handle_t 返回LED灯带对象的句柄，用于后续操作。
 */
led_strip_handle_t configure_led(void)
{
    // LED灯带的一般初始化，根据你的LED板设计
    led_strip_config_t strip_config = {
        .strip_gpio_num = LED_STRIP_GPIO_PIN,                        // 连接到LED灯带数据线的GPIO引脚
        .max_leds = LED_STRIP_LED_COUNT,                             // 灯带中的LED数量
        .led_model = LED_MODEL_WS2812,                               // LED灯带型号
        .color_component_format = LED_STRIP_COLOR_COMPONENT_FMT_GRB, // 灯带的颜色顺序：GRB
        .flags = {
            .invert_out = false, // 不反转输出信号
        }};

    // LED灯带后端配置：RMT
    led_strip_rmt_config_t rmt_config = {
        .clk_src = RMT_CLK_SRC_DEFAULT,        // 不同的时钟源可能导致不同的功耗
        .resolution_hz = LED_STRIP_RMT_RES_HZ, // RMT计数器时钟频率
        .mem_block_symbols = 64,               // 每个RMT通道的内存大小，以字为单位（4字节）
        .flags = {
            .with_dma = false, // DMA功能在ESP32-S3/P4等芯片上可用
        }};

    // LED灯带对象句柄
    led_strip_handle_t led_strip;
    // 使用配置的参数创建一个新的LED灯带对象
    ESP_ERROR_CHECK(led_strip_new_rmt_device(&strip_config, &rmt_config, &led_strip));
    // 记录LED灯带对象的创建
    ESP_LOGI(TAG, "Created LED strip object with RMT backend");
    // 返回LED灯带对象的句柄
    return led_strip;
}

/**
 * @brief 主应用程序入口函数，用于初始化LED灯带并实现LED灯的闪烁功能。
 *
 * 该函数首先调用 `configure_led` 函数初始化LED灯带，然后进入一个无限循环，
 * 在循环中交替点亮和关闭LED灯带，并通过日志输出当前状态。
 *
 * @note 该函数没有参数，也没有返回值。
 */
void app_main(void)
{
    led_strip_handle_t led_strip = configure_led(); // 初始化LED灯带
    bool led_on_off = false;                        // 用于控制LED灯的开关状态

    ESP_LOGI(TAG, "Start blinking LED strip"); // 日志记录：开始LED灯带闪烁

    while (1)
    {
        if (led_on_off)
        {
            /*
             * 设置LED灯带的每个像素点为指定的RGB值（5, 5, 5），表示低亮度的白色。
             * 遍历所有LED像素点并逐一设置颜色。
             */
            for (int i = 0; i < LED_STRIP_LED_COUNT; i++)
            {
                ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, i, 5, 5, 5));
            }

            /*
             * 刷新LED灯带以发送更新后的数据，使设置的颜色生效。
             */
            ESP_ERROR_CHECK(led_strip_refresh(led_strip));

            ESP_LOGI(TAG, "LED ON!"); // 日志记录：LED灯已打开
        }
        else
        {
            /*
             * 清除LED灯带的所有像素点，关闭所有LED灯。
             */
            ESP_ERROR_CHECK(led_strip_clear(led_strip));

            ESP_LOGI(TAG, "LED OFF!"); // 日志记录：LED灯已关闭
        }

        led_on_off = !led_on_off; // 切换LED灯的状态（开/关）

        /*
         * 延迟500毫秒，控制LED灯的闪烁频率。
         */
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
