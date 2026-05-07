#ifndef LED_DRIVER_H
#define LED_DRIVER_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"
#include "NOW_User.h"

#ifdef __cplusplus
extern "C" {
#endif

// ==================== LED命令定义 ====================
typedef enum {
    LED_CMD_POWER      = 0x01,  // 开关
    LED_CMD_BRIGHTNESS = 0x02,  // 亮度
    LED_CMD_COLOR      = 0x03,  // 颜色 (RGB)
    LED_CMD_EFFECT     = 0x04,  // 光效
    LED_CMD_SPEED      = 0x05,  // 光效速度
    LED_CMD_QUERY      = 0x10,  // 查询状态
} led_cmd_t;

// ==================== 光效类型定义 ====================
typedef enum {
    LED_EFFECT_OFF        = 0x00,  // 关闭
    LED_EFFECT_STATIC     = 0x01,  // 静态
    LED_EFFECT_BREATH     = 0x02,  // 呼吸
    LED_EFFECT_RAINBOW    = 0x03,  // 彩虹
    LED_EFFECT_MARQUEE    = 0x04,  // 跑马灯
    LED_EFFECT_FLASH      = 0x05,  // 闪烁
} led_effect_t;

// ==================== LED状态 ====================
typedef struct {
    bool power_on;               // 电源状态
    uint8_t brightness;          // 亮度 (0-100)
    uint8_t r;                   // 红色 (0-255)
    uint8_t g;                   // 绿色 (0-255)
    uint8_t b;                   // 蓝色 (0-255)
    led_effect_t effect;         // 当前光效
    uint16_t speed_ms;           // 光效速度 (ms)
} led_state_t;

// ==================== Master端API ====================

/**
 * @brief 初始化LED Master端
 * @param[in] target_mac 目标从设备MAC地址
 * @return ESP_OK 成功
 */
esp_err_t led_master_init(const uint8_t *target_mac);

/**
 * @brief 设置目标MAC地址
 * @param[in] mac 目标MAC地址
 */
void led_set_target_mac(const uint8_t *mac);

/**
 * @brief 开关LED
 * @param[in] on true=开, false=关
 * @return ESP_OK 成功
 */
esp_err_t led_power(bool on);

/**
 * @brief 设置亮度
 * @param[in] brightness 亮度 (0-100)
 * @return ESP_OK 成功
 */
esp_err_t led_set_brightness(uint8_t brightness);

/**
 * @brief 设置颜色
 * @param[in] r 红色 (0-255)
 * @param[in] g 绿色 (0-255)
 * @param[in] b 蓝色 (0-255)
 * @return ESP_OK 成功
 */
esp_err_t led_set_color(uint8_t r, uint8_t g, uint8_t b);

/**
 * @brief 设置光效
 * @param[in] effect 光效类型
 * @return ESP_OK 成功
 */
esp_err_t led_set_effect(led_effect_t effect);

/**
 * @brief 设置光效速度
 * @param[in] speed_ms 速度 (ms)
 * @return ESP_OK 成功
 */
esp_err_t led_set_speed(uint16_t speed_ms);

/**
 * @brief 查询LED状态
 * @param[out] state 输出状态
 * @return ESP_OK 成功
 */
esp_err_t led_query_state(led_state_t *state);

// ==================== Slave端API ====================

/**
 * @brief 初始化LED Slave端
 * @return ESP_OK 成功
 */
esp_err_t led_slave_init(void);

/**
 * @brief 设置电源状态回调
 * @param[in] callback 回调函数
 */
void led_set_power_callback(void (*callback)(bool on));

/**
 * @brief 设置亮度回调
 * @param[in] callback 回调函数
 */
void led_set_brightness_callback(void (*callback)(uint8_t brightness));

/**
 * @brief 设置颜色回调
 * @param[in] callback 回调函数
 */
void led_set_color_callback(void (*callback)(uint8_t r, uint8_t g, uint8_t b));

/**
 * @brief 设置光效回调
 * @param[in] callback 回调函数
 */
void led_set_effect_callback(void (*callback)(led_effect_t effect, uint16_t speed_ms));

/**
 * @brief 获取当前LED状态
 * @return 状态结构体指针
 */
led_state_t* led_get_state(void);

#ifdef __cplusplus
}
#endif

#endif // LED_DRIVER_H
