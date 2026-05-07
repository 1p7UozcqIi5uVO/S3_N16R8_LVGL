/*
 * SPDX-File版权文本: 2022 乐鑫科技（上海）有限公司
 *
 * SPDX-License-Identifier: Apache-2.0
 */
#include "esp_log.h"             // 包含ESP日志库，用于记录调试信息
#include "esp_check.h"           // 包含ESP检查宏，用于参数校验和错误处理
#include "led_strip.h"           // 包含LED灯带的头文件，定义了API接口
#include "led_strip_interface.h" // 包含LED灯带的底层接口实现

static const char *TAG = "led_strip"; // 定义日志标签，用于标识模块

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
esp_err_t led_strip_set_pixel(led_strip_handle_t strip, uint32_t index, uint32_t red, uint32_t green, uint32_t blue)
{
    ESP_RETURN_ON_FALSE(strip, ESP_ERR_INVALID_ARG, TAG, "无效参数"); // 检查句柄是否为空
    return strip->set_pixel(strip, index, red, green, blue);          // 调用底层接口设置像素颜色
}

/**
 * @brief 设置指定像素的HSV颜色
 *
 * @param strip LED灯带句柄
 * @param index 要设置的像素索引
 * @param hue 色调分量值（范围：0 - 360）
 * @param saturation 饱和度分量值（范围：0 - 255）
 * @param value 明度分量值（范围：0 - 255）
 *
 * @return
 *      - ESP_OK: 成功设置像素颜色
 *      - ESP_ERR_INVALID_ARG: 参数无效
 */
esp_err_t led_strip_set_pixel_hsv(led_strip_handle_t strip, uint32_t index, uint16_t hue, uint8_t saturation, uint8_t value)
{
    ESP_RETURN_ON_FALSE(strip, ESP_ERR_INVALID_ARG, TAG, "无效参数"); // 检查句柄是否为空

    uint32_t red = 0;   // 初始化红色分量
    uint32_t green = 0; // 初始化绿色分量
    uint32_t blue = 0;  // 初始化蓝色分量

    uint32_t rgb_max = value;                                 // 计算RGB最大值
    uint32_t rgb_min = rgb_max * (255 - saturation) / 255.0f; // 计算RGB最小值

    uint32_t i = hue / 60;    // 计算色调区间
    uint32_t diff = hue % 60; // 计算色调在区间内的偏移量

    // 根据色调调整RGB值
    uint32_t rgb_adj = (rgb_max - rgb_min) * diff / 60;

    switch (i)
    {
    case 0:
        red = rgb_max;
        green = rgb_min + rgb_adj;
        blue = rgb_min;
        break;
    case 1:
        red = rgb_max - rgb_adj;
        green = rgb_max;
        blue = rgb_min;
        break;
    case 2:
        red = rgb_min;
        green = rgb_max;
        blue = rgb_min + rgb_adj;
        break;
    case 3:
        red = rgb_min;
        green = rgb_max - rgb_adj;
        blue = rgb_max;
        break;
    case 4:
        red = rgb_min + rgb_adj;
        green = rgb_min;
        blue = rgb_max;
        break;
    default:
        red = rgb_max;
        green = rgb_min;
        blue = rgb_max - rgb_adj;
        break;
    }

    return strip->set_pixel(strip, index, red, green, blue); // 调用底层接口设置像素颜色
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
esp_err_t led_strip_set_pixel_rgbw(led_strip_handle_t strip, uint32_t index, uint32_t red, uint32_t green, uint32_t blue, uint32_t white)
{
    ESP_RETURN_ON_FALSE(strip, ESP_ERR_INVALID_ARG, TAG, "无效参数");    // 检查句柄是否为空
    return strip->set_pixel_rgbw(strip, index, red, green, blue, white); // 调用底层接口设置像素颜色
}

/**
 * @brief 刷新内存中的颜色到LED灯带
 *
 * @param strip LED灯带句柄
 *
 * @return
 *      - ESP_OK: 刷新成功
 *      - ESP_ERR_INVALID_ARG: 参数无效
 */
esp_err_t led_strip_refresh(led_strip_handle_t strip)
{
    ESP_RETURN_ON_FALSE(strip, ESP_ERR_INVALID_ARG, TAG, "无效参数"); // 检查句柄是否为空
    return strip->refresh(strip);                                     // 调用底层接口刷新灯带颜色
}

/**
 * @brief 清除LED灯带（关闭所有LED）
 *
 * @param strip LED灯带句柄
 *
 * @return
 *      - ESP_OK: 清除成功
 *      - ESP_ERR_INVALID_ARG: 参数无效
 */
esp_err_t led_strip_clear(led_strip_handle_t strip)
{
    ESP_RETURN_ON_FALSE(strip, ESP_ERR_INVALID_ARG, TAG, "无效参数"); // 检查句柄是否为空
    return strip->clear(strip);                                       // 调用底层接口清除灯带颜色
}

/**
 * @brief 释放LED灯带资源
 *
 * @param strip LED灯带句柄
 *
 * @return
 *      - ESP_OK: 释放成功
 *      - ESP_ERR_INVALID_ARG: 参数无效
 */
esp_err_t led_strip_del(led_strip_handle_t strip)
{
    ESP_RETURN_ON_FALSE(strip, ESP_ERR_INVALID_ARG, TAG, "无效参数"); // 检查句柄是否为空
    return strip->del(strip);                                         // 调用底层接口释放资源
}
