#ifndef SG90_USER_H
#define SG90_USER_H

#include <stdint.h>
#include <stdbool.h>
#include "driver/ledc.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief SG90舵机控制结构体（面向对象）
 */
typedef struct {
    uint8_t gpio_num;           // GPIO引脚号
    ledc_channel_t channel;     // LEDC通道
    uint16_t current_angle;     // 当前角度 (0-180度)
    uint16_t min_pulse_us;      // 最小脉宽 (默认500us，对应0度)
    uint16_t max_pulse_us;      // 最大脉宽 (默认2500us，对应180度)
} sg90_servo_t;

/**
 * @brief 初始化SG90舵机（内部固定使用定时器0）
 * @param gpio_num GPIO引脚号
 * @param init_angle 初始角度 (0-180度)
 * @param channel LEDC通道 (0-7)
 * @return 舵机控制指针，失败返回NULL
 */
sg90_servo_t* sg90_init(uint8_t gpio_num, uint16_t init_angle, ledc_channel_t channel);

/**
 * @brief 设置舵机角度
 * @param servo 舵机控制指针
 * @param angle 目标角度 (0-180度)
 * @return true成功，false失败
 */
bool sg90_set_angle(sg90_servo_t* servo, uint16_t angle);

/**
 * @brief 获取舵机当前角度
 * @param servo 舵机控制指针
 * @return 当前角度 (0-180度)
 */
uint16_t sg90_get_angle(sg90_servo_t* servo);

/**
 * @brief 平滑移动到目标角度
 * @param servo 舵机控制指针
 * @param target_angle 目标角度 (0-180度)
 * @param step 每次移动的步长 (度)
 * @param delay_ms 每次移动后的延时 (毫秒)
 */
void sg90_smooth_move(sg90_servo_t* servo, uint16_t target_angle, uint16_t step, uint16_t delay_ms);

/**
 * @brief 反初始化舵机，释放资源
 * @param servo 舵机控制指针
 */
void sg90_deinit(sg90_servo_t* servo);

/**
 * @brief 设置脉宽范围（用于校准）
 * @param servo 舵机控制指针
 * @param min_us 最小脉宽 (微秒，对应0度)
 * @param max_us 最大脉宽 (微秒，对应180度)
 */
void sg90_set_pulse_range(sg90_servo_t* servo, uint16_t min_us, uint16_t max_us);

/**
 * @brief 通用PWM初始化函数
 * @param gpio_num GPIO引脚号
 * @param freq_hz PWM频率
 * @param channel LEDC通道 (0-7)
 * @param timer LEDC定时器 (0-3)
 * @return ESP_OK成功，其他失败
 */
esp_err_t pwm_init(uint8_t gpio_num, uint32_t freq_hz, ledc_channel_t channel, ledc_timer_t timer);

/**
 * @brief 设置PWM占空比
 * @param channel LEDC通道
 * @param percent 占空比百分比 (0.0-100.0，单位为0.1%，例如50.5% = 505)
 * @return ESP_OK成功，其他失败
 */
esp_err_t pwm_set_duty(ledc_channel_t channel, uint16_t percent);

/**
 * @brief 停止PWM输出
 * @param channel LEDC通道
 * @return ESP_OK成功，其他失败
 */
esp_err_t pwm_stop(ledc_channel_t channel);

#ifdef __cplusplus
}
#endif

#endif // SG90_USER_H
