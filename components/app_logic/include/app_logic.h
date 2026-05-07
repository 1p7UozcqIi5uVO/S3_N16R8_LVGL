#ifndef __APP_LOGIC_H_
#define __APP_LOGIC_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/**
 * @brief 设置 WS2812B LED 颜色
 * @param red 红色分量 (0-255)
 * @param green 绿色分量 (0-255)
 * @param blue 蓝色分量 (0-255)
 */
void app_logic_set_ws2812b_color(uint8_t red, uint8_t green, uint8_t blue);

/**
 * @brief 获取当前 WS2812B LED 颜色
 * @param red 红色分量指针
 * @param green 绿色分量指针
 * @param blue 蓝色分量指针
 */
void app_logic_get_ws2812b_color(uint8_t *red, uint8_t *green, uint8_t *blue);

/**
 * @brief 关闭 WS2812B LED
 */
void app_logic_ws2812b_off(void);

#ifdef __cplusplus
}
#endif

#endif /* __APP_LOGIC_H_ */
