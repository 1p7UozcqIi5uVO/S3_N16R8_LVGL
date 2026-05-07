#include "ADC_User.h"
#include <string.h>
#include "esp_log.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "ADC_VOLTAGE";

// 固定配置
#define ADC_ATTEN         ADC_ATTEN_DB_12    // 0-3.3V
#define ADC_BITWIDTH      ADC_BITWIDTH_12    // 12位精度
#define ADC_V_REF         3.3f               // 3.3V参考电压

/**
 * @brief GPIO到ADC通道的映射表
 * @note ESP32-S3有两个ADC单元：ADC1(GPIO1-10)和ADC2(GPIO11-20)
 */
typedef struct {
    gpio_num_t gpio;        /* GPIO引脚号 */
    adc_unit_t unit;        /* ADC单元(ADC1或ADC2) */
    adc_channel_t channel;  /* ADC通道号 */
} adc_gpio_map_t;

// ESP32-S3 GPIO到ADC通道映射表
// ADC1: GPIO1-10对应通道0-9
// ADC2: GPIO11-20对应通道0-9
static const adc_gpio_map_t s_adc_gpio_map[] = {
    // ADC1 (GPIO1-10)
    {GPIO_NUM_1,  ADC_UNIT_1, ADC_CHANNEL_0},
    {GPIO_NUM_2,  ADC_UNIT_1, ADC_CHANNEL_1},
    {GPIO_NUM_3,  ADC_UNIT_1, ADC_CHANNEL_2},
    {GPIO_NUM_4,  ADC_UNIT_1, ADC_CHANNEL_3},
    {GPIO_NUM_5,  ADC_UNIT_1, ADC_CHANNEL_4},
    {GPIO_NUM_6,  ADC_UNIT_1, ADC_CHANNEL_5},
    {GPIO_NUM_7,  ADC_UNIT_1, ADC_CHANNEL_6},
    {GPIO_NUM_8,  ADC_UNIT_1, ADC_CHANNEL_7},
    {GPIO_NUM_9,  ADC_UNIT_1, ADC_CHANNEL_8},
    {GPIO_NUM_10, ADC_UNIT_1, ADC_CHANNEL_9},
    // ADC2 (GPIO11-20)
    {GPIO_NUM_11, ADC_UNIT_2, ADC_CHANNEL_0},
    {GPIO_NUM_12, ADC_UNIT_2, ADC_CHANNEL_1},
    {GPIO_NUM_13, ADC_UNIT_2, ADC_CHANNEL_2},
    {GPIO_NUM_14, ADC_UNIT_2, ADC_CHANNEL_3},
    {GPIO_NUM_15, ADC_UNIT_2, ADC_CHANNEL_4},
    {GPIO_NUM_16, ADC_UNIT_2, ADC_CHANNEL_5},
    {GPIO_NUM_17, ADC_UNIT_2, ADC_CHANNEL_6},
    {GPIO_NUM_18, ADC_UNIT_2, ADC_CHANNEL_7},
    {GPIO_NUM_19, ADC_UNIT_2, ADC_CHANNEL_8},
    {GPIO_NUM_20, ADC_UNIT_2, ADC_CHANNEL_9},
};

/**
 * @brief 根据GPIO号查找对应的ADC单元和通道
 *
 * @param gpio_num GPIO引脚号
 * @param unit [out] ADC单元(ADC1或ADC2)
 * @param channel [out] ADC通道号
 * @return true 找到对应的ADC配置
 * @return false 不是有效的ADC GPIO引脚
 */
static bool get_adc_config_from_gpio(gpio_num_t gpio_num, adc_unit_t *unit, adc_channel_t *channel)
{
    // 遍历映射表查找对应的GPIO
    for (size_t i = 0; i < sizeof(s_adc_gpio_map) / sizeof(adc_gpio_map_t); i++) {
        if (s_adc_gpio_map[i].gpio == gpio_num) {
            *unit = s_adc_gpio_map[i].unit;
            *channel = s_adc_gpio_map[i].channel;
            return true;
        }
    }
    return false;
}

adc_voltage_t* adc_voltage_create(gpio_num_t gpio_num,
                                   float r_pull_up,
                                   float r_pull_down)
{
    // 检查GPIO是否支持ADC功能
    adc_unit_t unit;
    adc_channel_t channel;
    if (!get_adc_config_from_gpio(gpio_num, &unit, &channel)) {
        ESP_LOGE(TAG, "GPIO%d 不是有效的ADC引脚", gpio_num);
        ESP_LOGE(TAG, "有效的ADC引脚: GPIO1-10 (ADC1), GPIO11-20 (ADC2)");
        return NULL;
    }

    // 分配内存
    adc_voltage_t *adc = (adc_voltage_t *)malloc(sizeof(adc_voltage_t));
    if (adc == NULL) {
        ESP_LOGE(TAG, "ADC对象内存分配失败");
        return NULL;
    }

    // 清零内存
    memset(adc, 0, sizeof(adc_voltage_t));

    // 保存配置参数
    adc->unit = unit;           /* ADC单元 */
    adc->channel = channel;     /* ADC通道 */
    adc->gpio_num = gpio_num;    /* GPIO引脚号 */
    adc->atten = ADC_ATTEN;      /* 衰减配置 */
    adc->bitwidth = ADC_BITWIDTH;/* 位宽 */
    adc->r_pull_up = r_pull_up;   /* 上拉电阻值 */
    adc->r_pull_down = r_pull_down;/* 下拉电阻值 */

    // 判断是否使用分压电路
    if (r_pull_up > 0 && r_pull_down > 0) {
        adc->use_divider = true; /* 启用分压计算 */
    } else {
        adc->use_divider = false;/* 不使用分压 */
    }

    // 初始化ADC单元
    adc_oneshot_unit_init_cfg_t init_config = {
        .unit_id = unit,
    };
    esp_err_t ret = adc_oneshot_new_unit(&init_config, &adc->oneshot_handle);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "ADC单元创建失败: %s", esp_err_to_name(ret));
        free(adc);
        return NULL;
    }

    // 配置ADC通道
    adc_oneshot_chan_cfg_t config = {
        .bitwidth = ADC_BITWIDTH,
        .atten = ADC_ATTEN,
    };
    ret = adc_oneshot_config_channel(adc->oneshot_handle, channel, &config);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "ADC通道配置失败: %s", esp_err_to_name(ret));
        adc_oneshot_del_unit(adc->oneshot_handle);
        free(adc);
        return NULL;
    }

    // 初始化ADC校准
    adc_cali_curve_fitting_config_t cali_config = {
        .unit_id = unit,
        .atten = ADC_ATTEN,
        .bitwidth = ADC_BITWIDTH,
    };
    ret = adc_cali_create_scheme_curve_fitting(&cali_config, &adc->cali_handle);
    if (ret != ESP_OK) {
        ESP_LOGW(TAG, "ADC校准不支持，将使用原始值: %s", esp_err_to_name(ret));
        adc->cali_handle = NULL;
    }

    adc->initialized = true;
    ESP_LOGI(TAG, "ADC电压读取器创建成功");
    ESP_LOGI(TAG, "  GPIO: %d, 单元: %d, 通道: %d", gpio_num, unit, channel);
    ESP_LOGI(TAG, "  衰减: 12dB(0-3.3V), 位宽: 12bit");
    if (adc->use_divider) {
        ESP_LOGI(TAG, "  上拉电阻: %.2fΩ, 下拉电阻: %.2fΩ", r_pull_up, r_pull_down);
    }

    return adc;
}

/**
 * @brief 销毁ADC电压读取器，释放资源
 */
void adc_voltage_destroy(adc_voltage_t *adc)
{
    if (adc == NULL) {
        return;
    }

    // 删除校准句柄
    if (adc->cali_handle != NULL) {
        adc_cali_delete_scheme_curve_fitting(adc->cali_handle);
    }

    // 删除ADC单元
    adc_oneshot_del_unit(adc->oneshot_handle);
    // 释放内存
    free(adc);

    ESP_LOGI(TAG, "ADC电压读取器已销毁");
}

/**
 * @brief 读取ADC引脚电压值（不计算分压）
 * @param adc ADC对象指针
 * @param voltage [out] 读取到的电压值（伏特）
 * @return ESP_OK 成功，其他错误码表示失败
 */
esp_err_t adc_voltage_read(adc_voltage_t *adc, float *voltage)
{
    if (adc == NULL || !adc->initialized) {
        ESP_LOGE(TAG, "ADC对象未初始化");
        return ESP_ERR_INVALID_STATE;
    }

    if (voltage == NULL) {
        ESP_LOGE(TAG, "无效的电压指针");
        return ESP_ERR_INVALID_ARG;
    }

    // 读取ADC原始值
    int raw_value;
    esp_err_t ret = adc_oneshot_read(adc->oneshot_handle, adc->channel, &raw_value);
    if (ret != ESP_OK) {
        return ret;
    }

    // 使用校准将原始值转换为电压
    if (adc->cali_handle != NULL) {
        // 使用校准曲线转换
        int voltage_mv = 0;
        ret = adc_cali_raw_to_voltage(adc->cali_handle, raw_value, &voltage_mv);
        if (ret != ESP_OK) {
            ESP_LOGE(TAG, "原始值转电压失败: %s", esp_err_to_name(ret));
            return ret;
        }
        *voltage = voltage_mv / 1000.0f;  /* 毫伏转伏特 */
    } else {
        // 无校准，使用线性转换
        int max_raw = (1 << adc->bitwidth) - 1;
        *voltage = ((float)raw_value / max_raw) * ADC_V_REF;
    }

    return ESP_OK;
}

/**
 * @brief 读取实际输入电压值（考虑分压电阻）
 * @param adc ADC对象指针
 * @param voltage [out] 计算后的实际电压值（伏特）
 * @return ESP_OK 成功，其他错误码表示失败
 * @note 如果配置了分压电阻，会根据分压公式计算实际输入电压
 */
esp_err_t adc_voltage_read_actual(adc_voltage_t *adc, float *voltage)
{
    if (adc == NULL || !adc->initialized) {
        ESP_LOGE(TAG, "ADC对象未初始化");
        return ESP_ERR_INVALID_STATE;
    }

    if (voltage == NULL) {
        ESP_LOGE(TAG, "无效的电压指针");
        return ESP_ERR_INVALID_ARG;
    }

    // 先读取ADC引脚电压
    float adc_voltage = 0;
    esp_err_t ret = adc_voltage_read(adc, &adc_voltage);
    if (ret != ESP_OK) {
        return ret;
    }

    // 如果配置了分压电阻，计算实际输入电压
    if (adc->use_divider) {
        // 分压公式: V_actual = V_adc * (R_pull_up + R_pull_down) / R_pull_down
        // 其中: R_pull_up为上拉电阻(输入端)，R_pull_down为下拉电阻(ADC端)
        *voltage = adc_voltage * (adc->r_pull_up + adc->r_pull_down) / adc->r_pull_down;
    } else {
        // 无分压，直接返回ADC引脚电压
        *voltage = adc_voltage;
    }

    return ESP_OK;
}

/**
 * @brief 读取ADC引脚电压的平均值（不计算分压）
 * @param adc ADC对象指针
 * @param voltage [out] 平均电压值（伏特）
 * @param samples 采样次数
 * @return ESP_OK 成功，其他错误码表示失败
 */
esp_err_t adc_voltage_read_average(adc_voltage_t *adc, float *voltage, uint32_t samples)
{
    if (adc == NULL || !adc->initialized) {
        ESP_LOGE(TAG, "ADC对象未初始化");
        return ESP_ERR_INVALID_STATE;
    }

    if (voltage == NULL || samples == 0) {
        ESP_LOGE(TAG, "无效的参数");
        return ESP_ERR_INVALID_ARG;
    }

    float sum = 0;
    uint32_t valid_samples = 0;

    // 多次采样求平均值，减少噪声影响
    for (uint32_t i = 0; i < samples; i++) {
        float v = 0;
        esp_err_t ret = adc_voltage_read(adc, &v);
        if (ret == ESP_OK) {
            sum += v;
            valid_samples++;
        }
        vTaskDelay(pdMS_TO_TICKS(1)); /* 采样间隔1ms */
    }

    if (valid_samples == 0) {
        return ESP_FAIL;
    }

    *voltage = sum / valid_samples;
    return ESP_OK;
}

/**
 * @brief 读取实际输入电压的平均值（考虑分压电阻）
 * @param adc ADC对象指针
 * @param voltage [out] 平均电压值（伏特）
 * @param samples 采样次数
 * @return ESP_OK 成功，其他错误码表示失败
 */
esp_err_t adc_voltage_read_actual_average(adc_voltage_t *adc, float *voltage, uint32_t samples)
{
    if (adc == NULL || !adc->initialized) {
        ESP_LOGE(TAG, "ADC对象未初始化");
        return ESP_ERR_INVALID_STATE;
    }

    if (voltage == NULL || samples == 0) {
        ESP_LOGE(TAG, "无效的参数");
        return ESP_ERR_INVALID_ARG;
    }

    float sum = 0;
    uint32_t valid_samples = 0;

    // 多次采样求平均值，减少噪声影响
    for (uint32_t i = 0; i < samples; i++) {
        float v = 0;
        esp_err_t ret = adc_voltage_read_actual(adc, &v);
        if (ret == ESP_OK) {
            sum += v;
            valid_samples++;
        }
        vTaskDelay(pdMS_TO_TICKS(1)); /* 采样间隔1ms */
    }

    if (valid_samples == 0) {
        return ESP_FAIL;
    }

    *voltage = sum / valid_samples;
    return ESP_OK;
}
