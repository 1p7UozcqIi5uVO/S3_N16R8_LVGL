#ifndef ADC_USER_H
#define ADC_USER_H

#include <stdint.h>
#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_adc/adc_cali_scheme.h"
#include "soc/adc_channel.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief ADC电压采集器对象结构体
 */
typedef struct {
    adc_unit_t unit;                  // ADC单元 (ADC_UNIT_1 或 ADC_UNIT_2)
    adc_channel_t channel;            // ADC通道
    gpio_num_t gpio_num;              // GPIO号
    adc_atten_t atten;                // 衰减系数 (固定为ADC_ATTEN_DB_12, 0-3.3V)
    adc_bitwidth_t bitwidth;          // 采样精度 (固定为12位)
    adc_oneshot_unit_handle_t oneshot_handle;  // ADC oneshot句柄
    adc_cali_handle_t cali_handle;    // ADC校准句柄
    bool initialized;                 // 是否已初始化

    // 分压电阻配置
    float r_pull_up;                  // 上拉电阻值 (欧姆)
    float r_pull_down;                // 下拉电阻值 (欧姆)
    bool use_divider;                 // 是否使用分压电路
} adc_voltage_t;

/**
 * @brief 创建并初始化ADC电压采集器
 *
 * @param gpio_num GPIO号 (ESP32-S3: GPIO1-10为ADC1, GPIO11-20为ADC2)
 * @param r_pull_up 上拉电阻值 (欧姆), 0表示不使用上拉电阻
 * @param r_pull_down 下拉电阻值 (欧姆), 0表示不使用下拉电阻
 * @return adc_voltage_t* ADC采集器对象指针, 失败返回NULL
 *
 * @note 支持的GPIO:
 *       ADC1: GPIO1, GPIO2, GPIO3, GPIO4, GPIO5, GPIO6, GPIO7, GPIO8, GPIO9, GPIO10
 *       ADC2: GPIO11, GPIO12, GPIO13, GPIO14, GPIO15, GPIO16, GPIO17, GPIO18, GPIO19, GPIO20
 */
adc_voltage_t* adc_voltage_create(gpio_num_t gpio_num,
                                   float r_pull_up,
                                   float r_pull_down);

/**
 * @brief 销毁ADC电压采集器
 *
 * @param adc ADC采集器对象指针
 */
void adc_voltage_destroy(adc_voltage_t *adc);

/**
 * @brief 获取ADC引脚电压 (单位:V)
 *
 * @param adc ADC采集器对象指针
 * @param[out] voltage 电压值指针 (V)
 * @return esp_err_t ESP_OK成功, 其他失败
 */
esp_err_t adc_voltage_read(adc_voltage_t *adc, float *voltage);

/**
 * @brief 获取实际输入电压 (考虑分压电阻后的电压, 单位:V)
 *
 * @param adc ADC采集器对象指针
 * @param[out] voltage 实际电压值指针 (V)
 * @return esp_err_t ESP_OK成功, 其他失败
 */
esp_err_t adc_voltage_read_actual(adc_voltage_t *adc, float *voltage);

/**
 * @brief 多次采样取平均值, 提高精度
 *
 * @param adc ADC采集器对象指针
 * @param[out] voltage 平均电压值指针 (V)
 * @param samples 采样次数
 * @return esp_err_t ESP_OK成功, 其他失败
 */
esp_err_t adc_voltage_read_average(adc_voltage_t *adc,
                                   float *voltage,
                                   uint32_t samples);

/**
 * @brief 获取实际输入电压的平均值 (考虑分压电阻)
 *
 * @param adc ADC采集器对象指针
 * @param[out] voltage 平均实际电压值指针 (V)
 * @param samples 采样次数
 * @return esp_err_t ESP_OK成功, 其他失败
 */
esp_err_t adc_voltage_read_actual_average(adc_voltage_t *adc,
                                         float *voltage,
                                         uint32_t samples);

#ifdef __cplusplus
}
#endif

#endif // ADC_USER_H
