/**
 * @file ST7796_Backlight.h
 * @brief ST7796 背光控制的纯 C 接口
 * 
 * 这个文件提供纯 C 语言的背光控制接口，避免在 C 文件中包含 C++ 头文件
 * 实现在 ST7796_User.cpp 中通过 extern "C" 导出
 */

#ifndef ST7796_BACKLIGHT_H
#define ST7796_BACKLIGHT_H

#include "esp_err.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

/**
 * @brief 打开 ST7796 背光
 * 
 * @return esp_err_t ESP_OK 成功，其他值表示失败
 */
esp_err_t ST7796_BacklightOn(void);

/**
 * @brief 关闭 ST7796 背光
 * 
 * @return esp_err_t ESP_OK 成功，其他值表示失败
 */
esp_err_t ST7796_BacklightOff(void);

/**
 * @brief 设置 ST7796 背光亮度
 * 
 * @param brightness 亮度值，范围 0-100
 * @return esp_err_t ESP_OK 成功，其他值表示失败
 */
esp_err_t ST7796_SetBacklight(uint8_t brightness);

#ifdef __cplusplus
}
#endif

#endif /* ST7796_BACKLIGHT_H */
