/**
 * @file adc_voltage_example.c
 * @brief ADC电压采集器使用示例
 */

#include "ADC_User.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "ADC_EXAMPLE";

/**
 * @brief 示例1: 基本电压读取 (直接读取ADC引脚电压)
 */
void example1_basic_voltage_reading(void)
{
    ESP_LOGI(TAG, "=== 示例1: 基本电压读取 ===");

    // 创建ADC采集器 (GPIO4, 无分压电阻)
    adc_voltage_t *adc = adc_voltage_create(GPIO_NUM_4, 0, 0);

    if (adc == NULL) {
        ESP_LOGE(TAG, "Failed to create ADC object");
        return;
    }

    // 读取电压
    float voltage = 0;
    esp_err_t ret = adc_voltage_read(adc, &voltage);
    if (ret == ESP_OK) {
        ESP_LOGI(TAG, "ADC引脚电压: %.3f V", voltage);
    }

    // 销毁ADC对象
    adc_voltage_destroy(adc);
}

/**
 * @brief 示例2: 使用分压电阻读取更高电压
 *
 * 假设使用100kΩ上拉电阻和22kΩ下拉电阻的分压电路
 * 可测量的最大电压 = 3.3V * (100k + 22k) / 22k ≈ 18.3V
 */
void example2_voltage_with_divider(void)
{
    ESP_LOGI(TAG, "=== 示例2: 使用分压电阻 ===");

    // 创建ADC采集器 (GPIO5, 使用分压电路: 100kΩ上拉 + 22kΩ下拉)
    adc_voltage_t *adc = adc_voltage_create(GPIO_NUM_5, 100000.0f, 22000.0f);

    if (adc == NULL) {
        ESP_LOGE(TAG, "Failed to create ADC object");
        return;
    }

    // 读取实际输入电压 (自动计算分压比)
    float actual_voltage = 0;
    esp_err_t ret = adc_voltage_read_actual(adc, &actual_voltage);
    if (ret == ESP_OK) {
        ESP_LOGI(TAG, "实际输入电压: %.3f V", actual_voltage);
    }

    // 销毁ADC对象
    adc_voltage_destroy(adc);
}

/**
 * @brief 示例3: 多次采样取平均值
 */
void example3_average_reading(void)
{
    ESP_LOGI(TAG, "=== 示例3: 多次采样平均 ===");

    // 创建ADC采集器 (GPIO6, 使用分压电路)
    adc_voltage_t *adc = adc_voltage_create(GPIO_NUM_6, 100000.0f, 22000.0f);

    if (adc == NULL) {
        ESP_LOGE(TAG, "Failed to create ADC object");
        return;
    }

    // 读取10次取平均值
    float avg_voltage = 0;
    esp_err_t ret = adc_voltage_read_actual_average(adc, &avg_voltage, 10);
    if (ret == ESP_OK) {
        ESP_LOGI(TAG, "平均电压 (10次采样): %.3f V", avg_voltage);
    }

    // 销毁ADC对象
    adc_voltage_destroy(adc);
}

/**
 * @brief 示例4: 持续监测电压
 */
void example4_continuous_monitoring(void)
{
    ESP_LOGI(TAG, "=== 示例4: 持续监测 ===");

    // 创建ADC采集器 (GPIO7, 使用分压电路)
    adc_voltage_t *adc = adc_voltage_create(GPIO_NUM_7, 100000.0f, 22000.0f);

    if (adc == NULL) {
        ESP_LOGE(TAG, "Failed to create ADC object");
        return;
    }

    // 持续监测10次
    for (int i = 0; i < 10; i++) {
        float voltage = 0;
        esp_err_t ret = adc_voltage_read_actual(adc, &voltage);
        if (ret == ESP_OK) {
            ESP_LOGI(TAG, "[%d] 电压: %.3f V", i + 1, voltage);
        }
        vTaskDelay(pdMS_TO_TICKS(500));
    }

    // 销毁ADC对象
    adc_voltage_destroy(adc);
}

/**
 * @brief 示例5: 测试无效GPIO (应该报错)
 */
void example5_invalid_gpio_test(void)
{
    ESP_LOGI(TAG, "=== 示例5: 测试无效GPIO ===");

    // 测试GPIO21 (不是ADC引脚)
    adc_voltage_t *adc = adc_voltage_create(GPIO_NUM_21, 0, 0);

    if (adc == NULL) {
        ESP_LOGI(TAG, "正确检测到GPIO21不是有效的ADC引脚");
    } else {
        ESP_LOGE(TAG, "错误: 不应该创建成功");
        adc_voltage_destroy(adc);
    }
}

/**
 * @brief 示例6: 在main.cpp中使用
 */
void example6_main_usage(void)
{
    ESP_LOGI(TAG, "=== 在main.cpp中的使用示例 ===");

    // 全局变量或main函数中
    adc_voltage_t *g_adc_battery = NULL;

    // 初始化: 使用GPIO4, 100kΩ上拉 + 22kΩ下拉 (测电池电压)
    g_adc_battery = adc_voltage_create(GPIO_NUM_4, 100000.0f, 22000.0f);

    if (g_adc_battery != NULL) {
        // 在任务中读取
        float battery_voltage = 0;
        adc_voltage_read_actual_average(g_adc_battery, &battery_voltage, 10);
        ESP_LOGI(TAG, "电池电压: %.2f V", battery_voltage);

        // 销毁
        adc_voltage_destroy(g_adc_battery);
    }
}

/**
 * @brief 主函数 - 运行所有示例
 */
void app_main(void)
{
    ESP_LOGI(TAG, "ADC电压采集器示例程序");
    ESP_LOGI(TAG, "支持的ADC GPIO: GPIO1-10 (ADC1), GPIO11-20 (ADC2)");

    // 运行示例1
    example1_basic_voltage_reading();
    vTaskDelay(pdMS_TO_TICKS(1000));

    // 运行示例2
    example2_voltage_with_divider();
    vTaskDelay(pdMS_TO_TICKS(1000));

    // 运行示例3
    example3_average_reading();
    vTaskDelay(pdMS_TO_TICKS(1000));

    // 运行示例4
    example4_continuous_monitoring();

    vTaskDelay(pdMS_TO_TICKS(1000));

    // 运行示例5
    example5_invalid_gpio_test();

    ESP_LOGI(TAG, "所有示例运行完成");
}
