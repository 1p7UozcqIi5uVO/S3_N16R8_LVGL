#include <stdio.h>
#include <string.h>
#include "app_logic.h"
#include "WS2812B.h"
#include "esp_log.h"

static const char *TAG = "app_logic";

// 保存当前 RGB 值的静态变量
static uint8_t g_ws2812b_red = 0;
static uint8_t g_ws2812b_green = 0;
static uint8_t g_ws2812b_blue = 0;

void ws2812_init_app(uint8_t num)
{
    // ws2812b_strip_t *p48 = ws2812b_init(GPIO_NUM_48, num);
}

/**
 * @brief 设置 WS2812B LED 颜色
 */
void app_logic_set_ws2812b_color(uint8_t red, uint8_t green, uint8_t blue)
{
    g_ws2812b_red = red;
    g_ws2812b_green = green;
    g_ws2812b_blue = blue;

    // ws2812b_strip_t *p48 = ws2812b_init(GPIO_NUM_48, 1);
    // // 调用 WS2812B 驱动设置颜色
    // ws2812b_set_pixel(p48, 0, red, green, blue);
    // ws2812b_refresh(p48);
    WS2812B_set_pixel_color(0, red, green, blue);
    WS2812B_update();

    // ESP_LOGI(TAG, "Set WS2812B color: R=%d, G=%d, B=%d", red, green, blue);
}

/**
 * @brief 获取当前 WS2812B LED 颜色
 */
void app_logic_get_ws2812b_color(uint8_t *red, uint8_t *green, uint8_t *blue)
{
    if (red)
        *red = g_ws2812b_red;
    if (green)
        *green = g_ws2812b_green;
    if (blue)
        *blue = g_ws2812b_blue;
}

/**
 * @brief 关闭 WS2812B LED
 */
void app_logic_ws2812b_off(void)
{
    g_ws2812b_red = 0;
    g_ws2812b_green = 0;
    g_ws2812b_blue = 0;

    WS2812B_set_pixel_color(0, 0, 0, 0);
    WS2812B_update();

    ESP_LOGI(TAG, "WS2812B turned off");
}
