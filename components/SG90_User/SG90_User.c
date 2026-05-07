#include "SG90_User.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdlib.h>

static const char *TAG = "SG90";

// 定时器初始化状态标志（4个定时器：TIMER_0 ~ TIMER_3）
static bool timer_initialized[4] = {false, false, false, false};

// PWM配置表，记录每个通道的定时器
static ledc_timer_t channel_timer_map[8] = {0};

#define SERVO_LEDC_MODE LEDC_LOW_SPEED_MODE
#define SERVO_LEDC_FREQ_HZ 50                    // 50Hz，20ms周期
#define SERVO_LEDC_RESOLUTION LEDC_TIMER_10_BIT // 舵机用10位分辨率，覆盖0-180度足够
#define PWM_LEDC_RESOLUTION LEDC_TIMER_14_BIT    // 通用PWM用14位分辨率（ESP32-S3硬件上限）
#define SERVO_PERIOD_US 20000                    // 20ms周期（微秒）

sg90_servo_t *sg90_init(uint8_t gpio_num, uint16_t init_angle, ledc_channel_t channel)
{
    // 检查参数有效性
    if (gpio_num >= 42)
    {
        ESP_LOGE(TAG, "Invalid GPIO number");
        return NULL;
    }
    if (init_angle > 180)
    {
        ESP_LOGE(TAG, "Init angle must be 0-180");
        return NULL;
    }
    if (channel >= LEDC_CHANNEL_MAX)
    {
        ESP_LOGE(TAG, "Invalid channel");
        return NULL;
    }

    // 固定使用定时器
    ledc_timer_t timer = LEDC_TIMER_3;

    // 定时器初始化（每个定时器只初始化一次）
    if (!timer_initialized[timer])
    {
        ledc_timer_config_t timer_conf = {
            .speed_mode = SERVO_LEDC_MODE,
            .duty_resolution = SERVO_LEDC_RESOLUTION,
            .timer_num = timer,
            .freq_hz = SERVO_LEDC_FREQ_HZ,
            .clk_cfg = LEDC_AUTO_CLK,
        };
        esp_err_t ret = ledc_timer_config(&timer_conf);
        if (ret != ESP_OK)
        {
            ESP_LOGE(TAG, "Failed to config LEDC timer %d: %s", timer, esp_err_to_name(ret));
            return NULL;
        }
        timer_initialized[timer] = true;
        ESP_LOGI(TAG, "LEDC timer %d initialized (50Hz, 10-bit)", timer);
    }

    // 分配结构体内存
    sg90_servo_t *servo = (sg90_servo_t *)malloc(sizeof(sg90_servo_t));
    if (servo == NULL)
    {
        ESP_LOGE(TAG, "Failed to allocate memory for servo");
        return NULL;
    }

    // 初始化结构体
    servo->gpio_num = gpio_num;
    servo->channel = channel;
    servo->current_angle = init_angle;
    servo->min_pulse_us = 500;  // 默认0度对应500us
    servo->max_pulse_us = 2500; // 默认180度对应2500us

    // 记录通道对应的定时器
    channel_timer_map[channel] = timer;

    ESP_LOGI(TAG, "Initializing SG90 on GPIO %d, channel %d, timer %d, initial angle: %d",
             gpio_num, channel, timer, init_angle);

    // 配置LEDC通道
    ledc_channel_config_t ledc_conf = {
        .gpio_num = gpio_num,
        .speed_mode = SERVO_LEDC_MODE,
        .channel = channel,
        .intr_type = LEDC_INTR_DISABLE,
        .timer_sel = timer,
        .duty = 0,
        .hpoint = 0,
    };

    esp_err_t ret = ledc_channel_config(&ledc_conf);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "Failed to config LEDC channel: %s", esp_err_to_name(ret));
        free(servo);
        return NULL;
    }

    // 设置初始角度
    sg90_set_angle(servo, init_angle);

    ESP_LOGI(TAG, "SG90 initialized successfully");
    return servo;
}

bool sg90_set_angle(sg90_servo_t *servo, uint16_t angle)
{
    if (servo == NULL)
    {
        ESP_LOGE(TAG, "Servo pointer is NULL");
        return false;
    }

    // 限制角度范围
    if (angle > 180)
        angle = 180;

    // 计算对应的脉宽：0度->500us，180度->2500us
    // pulse = min + (angle / 180) * (max - min)
    uint32_t pulse_us = servo->min_pulse_us + (angle * (servo->max_pulse_us - servo->min_pulse_us) / 180);

    // 转换为占空比值 (0-1023，对应0-100%)
    // duty = (pulse_us / SERVO_PERIOD_US) * (2^10 - 1)
    uint32_t duty = (pulse_us * 1023) / SERVO_PERIOD_US;

    // 设置占空比
    esp_err_t ret = ledc_set_duty(SERVO_LEDC_MODE, servo->channel, duty);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "Failed to set duty: %s", esp_err_to_name(ret));
        return false;
    }

    ret = ledc_update_duty(SERVO_LEDC_MODE, servo->channel);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "Failed to update duty: %s", esp_err_to_name(ret));
        return false;
    }

    servo->current_angle = angle;
    return true;
}

uint16_t sg90_get_angle(sg90_servo_t *servo)
{
    if (servo == NULL)
    {
        ESP_LOGE(TAG, "Servo pointer is NULL");
        return 0;
    }
    return servo->current_angle;
}

void sg90_smooth_move(sg90_servo_t *servo, uint16_t target_angle, uint16_t step, uint16_t delay_ms)
{
    if (servo == NULL)
    {
        ESP_LOGE(TAG, "Servo pointer is NULL");
        return;
    }

    // 限制目标角度范围
    if (target_angle > 180)
        target_angle = 180;

    uint16_t start_angle = servo->current_angle;
    int16_t direction = (target_angle > start_angle) ? 1 : -1;

    // 逐步移动到目标角度
    for (int16_t angle = (int16_t)start_angle;
         direction > 0 ? angle <= (int16_t)target_angle : angle >= (int16_t)target_angle;
         angle += step * direction)
    {

        if ((direction > 0 && angle > (int16_t)target_angle) || (direction < 0 && angle < (int16_t)target_angle))
        {
            angle = (int16_t)target_angle;
        }

        sg90_set_angle(servo, (uint16_t)angle);
        vTaskDelay(pdMS_TO_TICKS(delay_ms));
    }
}

void sg90_deinit(sg90_servo_t *servo)
{
    if (servo == NULL)
    {
        return;
    }

    ESP_LOGI(TAG, "Deinitializing SG90 on GPIO %d", servo->gpio_num);

    // 停止PWM输出
    ledc_stop(SERVO_LEDC_MODE, servo->channel, 0);

    // 释放内存
    free(servo);

    ESP_LOGI(TAG, "SG90 deinitialized");
}

void sg90_set_pulse_range(sg90_servo_t *servo, uint16_t min_us, uint16_t max_us)
{
    if (servo == NULL)
    {
        ESP_LOGE(TAG, "Servo pointer is NULL");
        return;
    }

    if (min_us >= max_us)
    {
        ESP_LOGE(TAG, "Invalid pulse range");
        return;
    }

    servo->min_pulse_us = min_us;
    servo->max_pulse_us = max_us;

    ESP_LOGI(TAG, "Pulse range updated: %d-%d us", min_us, max_us);
}

// ==================== 通用PWM函数 ====================

esp_err_t pwm_init(uint8_t gpio_num, uint32_t freq_hz, ledc_channel_t channel, ledc_timer_t timer)
{
    // 检查参数有效性
    if (gpio_num > 39)
    {
        ESP_LOGE(TAG, "Invalid GPIO number");
        return ESP_ERR_INVALID_ARG;
    }
    if (channel >= LEDC_CHANNEL_MAX)
    {
        ESP_LOGE(TAG, "Invalid channel");
        return ESP_ERR_INVALID_ARG;
    }
    if (timer >= LEDC_TIMER_MAX)
    {
        ESP_LOGE(TAG, "Invalid timer");
        return ESP_ERR_INVALID_ARG;
    }

    // 定时器初始化（每个定时器只初始化一次）
    if (!timer_initialized[timer])
    {
        ledc_timer_config_t timer_conf = {
            .speed_mode = SERVO_LEDC_MODE,
            .duty_resolution = PWM_LEDC_RESOLUTION,
            .timer_num = timer,
            .freq_hz = freq_hz,
            .clk_cfg = LEDC_AUTO_CLK,
        };
        esp_err_t ret = ledc_timer_config(&timer_conf);
        if (ret != ESP_OK)
        {
            ESP_LOGE(TAG, "Failed to config LEDC timer %d: %s", timer, esp_err_to_name(ret));
            return ret;
        }
        timer_initialized[timer] = true;
        ESP_LOGI(TAG, "PWM timer %d initialized (%ldHz, 16-bit)", timer, freq_hz);
    }

    // 记录通道对应的定时器
    channel_timer_map[channel] = timer;

    // 配置LEDC通道
    ledc_channel_config_t ledc_conf = {
        .gpio_num = gpio_num,
        .speed_mode = SERVO_LEDC_MODE,
        .channel = channel,
        .intr_type = LEDC_INTR_DISABLE,
        .timer_sel = timer,
        .duty = 0,
        .hpoint = 0,
    };

    esp_err_t ret = ledc_channel_config(&ledc_conf);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "Failed to config LEDC channel: %s", esp_err_to_name(ret));
        return ret;
    }

    ESP_LOGI(TAG, "PWM initialized on GPIO %d, channel %d, timer %d, freq %ldHz",
             gpio_num, channel, timer, freq_hz);

    return ESP_OK;
}

esp_err_t pwm_set_duty(ledc_channel_t channel, uint16_t percent)
{
    if (channel >= LEDC_CHANNEL_MAX)
    {
        ESP_LOGE(TAG, "Invalid channel");
        return ESP_ERR_INVALID_ARG;
    }
    if (percent > 1000)
    {
        ESP_LOGE(TAG, "Percent must be 0-1000 (0.0%%-100.0%%)");
        return ESP_ERR_INVALID_ARG;
    }

    // 将百分比转换为占空比值 (0-16383，对应0-100%)
    // percent的单位是0.1%，所以1000 = 100.0%
    uint32_t duty = (percent * 16383UL) / 1000;

    esp_err_t ret = ledc_set_duty(SERVO_LEDC_MODE, channel, duty);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "Failed to set duty: %s", esp_err_to_name(ret));
        return ret;
    }

    ret = ledc_update_duty(SERVO_LEDC_MODE, channel);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "Failed to update duty: %s", esp_err_to_name(ret));
        return ret;
    }

    return ESP_OK;
}

esp_err_t pwm_stop(ledc_channel_t channel)
{
    if (channel >= LEDC_CHANNEL_MAX)
    {
        ESP_LOGE(TAG, "Invalid channel");
        return ESP_ERR_INVALID_ARG;
    }

    esp_err_t ret = ledc_stop(SERVO_LEDC_MODE, channel, 0);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "Failed to stop PWM: %s", esp_err_to_name(ret));
        return ret;
    }

    return ESP_OK;
}
