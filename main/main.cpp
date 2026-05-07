#include <stdio.h>
#include "esp_system.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_task_wdt.h"
#include "esp_mac.h"
//////////////////////////////////////////
#include "WS2812B.h"
#include "ST7796_User.h"
#include "WIFI_User.h"
#include "SG90_User.h"
#include "NOW_User.h"
#include "PCF8575_User.h"
#include "ADC_User.h"

////////////////////////////////

#include "esp_display_panel.hpp"
#include "lvgl_v8_port.h"
#include "lvgl.h"

#include "gui_guider.h"  // 新增：包含 GUI Guider 头文件
#include "events_init.h" // 新增：包含事件初始化头文件
#include "custom.h"      // 新增

lv_ui guider_ui;

// 电池电压全局变量，供 GUI 读取（extern "C" 使其能被C代码访问）
extern "C" float g_battery_voltage = 0.0f;

// lvgl任务同时初始化lcd
void LCD_GUI()
{
    const char *TAG = "LVGL_TASK";
    // 1. 使用默认配置初始化 ST7796
    ESP_LOGI(TAG, "1. 初始化 ST7796...");
    esp_err_t ret = ST7796_Init(NULL);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "ST7796 初始化失败: %s", esp_err_to_name(ret));
        return;
    }
    ST7796_SetMirror(true, false); // 设置镜像

    // 2. 获取屏幕尺寸
    int width = ST7796_GetWidth();
    int height = ST7796_GetHeight();
    ESP_LOGI(TAG, "2. 屏幕尺寸: %d x %d", width, height);

    // // 3. 测试清屏功能
    // ESP_LOGI(TAG, "3. 测试清屏功能...");
    // ST7796_Clear(ST7796_COLOR_RED);
    // vTaskDelay(pdMS_TO_TICKS(100));
    // ST7796_Clear(ST7796_COLOR_GREEN);
    // vTaskDelay(pdMS_TO_TICKS(100));
    // ST7796_Clear(ST7796_COLOR_BLUE);
    // vTaskDelay(pdMS_TO_TICKS(100));
    // 黑屏
    ST7796_Clear(ST7796_COLOR_BLACK);
    ///////////////////////////////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////////
    ESP_LOGI(TAG, "正在初始化 LVGL...");

    esp_panel::drivers::LCD *lcd = ST7796_GetLCD();
    esp_panel::drivers::Touch *touch = ST7796_GetTouch();
    bool lvgl_ret = lvgl_port_init(lcd, touch);
    if (!lvgl_ret)
    {
        ESP_LOGE(TAG, "LVGL 初始化失败");
        return;
    }
    ESP_LOGI(TAG, "LVGL 初始化成功");
    ESP_LOGI(TAG, "创建 UI...");
    lvgl_port_lock(-1);

    lv_disp_set_rotation(NULL, LV_DISP_ROT_270); // 旋转 90 度

    // 初始化 UI 结构体
    setup_ui(&guider_ui);
    // 初始化事件
    events_init(&guider_ui);
    // 初始化自定义功能
    custom_init(&guider_ui);
    // 解锁 LVGL
    lvgl_port_unlock();

    // 强制刷新显示
    lv_refr_now(NULL);

    ESP_LOGI(TAG, "GUI 创建成功！");
}

// 定义任务栈大小（以字为单位）
#define WS2812_TASK_STACK_SIZE (1024 * 5)
#define SERVO_TASK_STACK_SIZE (1024 * 4)

// 舵机任务
void servo_task(void *pvParameters)
{
    const char *TAG = "SERVO_TASK";

    // 等待用户界面初始化完成
    vTaskDelay(pdMS_TO_TICKS(500));

    // 初始化舵机
    // 注意：通道0可能被背光使用，选择通道1-7
    sg90_servo_t *g_servo = sg90_init(GPIO_NUM_38, 90, LEDC_CHANNEL_5);
    if (g_servo == NULL)
    {
        ESP_LOGE(TAG, "Servo init failed");
        vTaskDelete(NULL);
        return;
    }

    ESP_LOGI(TAG, "Servo initialized, waiting for angle changes...");

    uint16_t last_angle = 0; // 记录上次角度，避免重复设置

    while (1)
    {
        // 从GUI全局变量读取目标角度
        uint16_t target_angle = g_pwm_servo_data.angle;

        // 只有角度变化时才更新舵机
        if (target_angle != last_angle)
        {
            sg90_set_angle(g_servo, target_angle);
            // ESP_LOGI(TAG, "Angle changed: %d -> %d", last_angle, target_angle);
            last_angle = target_angle;
        }

        // 20ms轮询一次，平衡响应速度和CPU占用
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

void ws2812_task(void *pvParameters)
{
    const char *TAG = "WS2812B_TASK";

    // ========== 第一步：等待用户设置灯珠数量 ==========
    // 用户需要在启动界面的弹窗中输入灯珠数量
    // g_ws2812b_data.led_count 由 UI 回调函数更新
    while (g_ws2812b_data.led_count == 0)
    {
        vTaskDelay(pdMS_TO_TICKS(100));
    }

    uint16_t led_count = g_ws2812b_data.led_count;
    ESP_LOGI(TAG, "LED count set: %d", led_count);

    // ========== 第二步：初始化灯带 ==========
    ws2812b_strip_t *P48 = ws2812b_init(GPIO_NUM_48, led_count);
    if (P48 == NULL)
    {
        ESP_LOGE(TAG, "WS2812B init failed");
        vTaskDelete(NULL);
        return;
    }

    ESP_LOGI(TAG, "WS2812B initialized");

    // ========== 第三步：初始化状态变量 ==========
    // 用于记录上一次的颜色值，避免重复刷新灯带（节省性能）
    uint8_t last_r = 0, last_g = 0, last_b = 0;
    // 用于记录上一次的光效ID，检测光效切换
    uint8_t last_effect_id = 255;
    // 用于记录上一次的选项卡，检测模式切换
    uint8_t last_active_tab = 255;

    // ========== 非阻塞式光效状态 ==========
    // 【重要】这个变量必须在任务中持久化（不能是局部变量）
    // 每次调用帧函数时传入，用于保存光效的中间状态
    // 例如：呼吸灯需要记住当前亮度，彩虹需要记住当前色调
    ws2812b_effect_state_t effect_state = {0};
    effect_state.direction = 1; // 呼吸灯初始方向：变亮

    // ========== 第四步：主循环 - 每20ms执行一次 ==========
    while (1)
    {
        // 读取当前UI状态（用户可能在其他地方修改了这些值）
        uint8_t current_tab = g_ws2812b_data.active_tab;
        uint8_t effect_id = g_ws2812b_data.effect.effect_id;

        // ========== 选项卡0：单色调光模式 ==========
        // 用户在这个选项卡中选择颜色，灯带会以恒定亮度显示
        if (current_tab == 0)
        {
            // 【模式切换处理】如果从光效模式切换过来
            if (last_active_tab == 1)
            {
                ws2812b_off(P48);                               // 关闭灯带，清除光效残留
                last_effect_id = 255;                           // 标记光效ID已失效
                memset(&effect_state, 0, sizeof(effect_state)); // 重置光效状态
            }

            // 读取用户选择的RGB颜色
            uint8_t r = g_ws2812b_data.single.r;
            uint8_t g = g_ws2812b_data.single.g;
            uint8_t b = g_ws2812b_data.single.b;

            // 【优化】只有颜色变化时才更新灯带，避免不必要的刷新
            if (r != last_r || g != last_g || b != last_b)
            {
                ws2812b_fill(P48, r, g, b);
                last_r = r;
                last_g = g;
                last_b = b;
            }
        }

        // ========== 选项卡1：光效选择模式 ==========
        // 用户在这个选项卡选择光效类型，并有开关控制光效的启停
        else if (current_tab == 1)
        {
            // 读取光效开关状态（UI中的toggle按钮）
            bool effect_enable = g_ws2812b_data.effect.effect_enable;

            // ========== 状态重置逻辑 ==========
            // 当光效ID变化或开关关闭时，需要重置状态
            if (effect_id != last_effect_id || !effect_enable)
            {
                // 【开关关闭处理】
                if (!effect_enable)
                {
                    // 立即熄灭灯带（响应开关）
                    ws2812b_off(P48);
                    last_effect_id = 255;                           // 标记上次光效已失效
                    memset(&effect_state, 0, sizeof(effect_state)); // 重置光效状态
                    vTaskDelay(pdMS_TO_TICKS(20));                  // 短暂延时，降低CPU占用
                    continue;                                       // 跳过后续光效处理
                }

                // 【光效切换处理】
                if (effect_id != last_effect_id)
                {
                    ESP_LOGI(TAG, "Effect changed: %d", effect_id);

                    // 清空灯带，为新光效做准备
                    ws2812b_clear(P48);
                    vTaskDelay(pdMS_TO_TICKS(20));

                    // 重置光效状态到初始值
                    memset(&effect_state, 0, sizeof(effect_state));
                    effect_state.direction = 1; // 呼吸灯初始方向：变亮

                    // 【特殊处理】光剑效果需要设置起始位置
                    switch (effect_id)
                    {
                    case 3: // 光剑伸出 - 从第一个灯珠开始
                        effect_state.saber_pos = 0;
                        break;
                    case 4: // 光剑收回 - 从最后一个灯珠开始
                        effect_state.saber_pos = P48->led_count - 1;
                        break;
                    }

                    last_effect_id = effect_id;
                }
            }

            // ========== 执行光效的一帧 ==========
            // 获取用户设置的速度（UI中的滑块），默认20ms
            uint32_t speed_ms = g_ws2812b_data.effect.time_ms > 0 ? g_ws2812b_data.effect.time_ms : 20;

            // 根据光效ID执行对应的帧函数
            switch (effect_id)
            {
            case 0: // 呼吸灯 - 循环动画，无限循环
                ws2812b_effect_breath_frame(P48, &effect_state, speed_ms,
                                            g_ws2812b_data.single.r, g_ws2812b_data.single.g, g_ws2812b_data.single.b);
                break;

            case 1: // 幻彩流转 (彩虹) - 循环动画，无限循环
                ws2812b_effect_rainbow_frame(P48, &effect_state, speed_ms);
                break;

            case 2: // 跑马灯 - 循环动画，无限循环
                ws2812b_effect_marquee_frame(P48, &effect_state,
                                             g_ws2812b_data.single.r, g_ws2812b_data.single.g, g_ws2812b_data.single.b, speed_ms);
                break;

            case 3: // 光剑伸出 - 一次性动画（完成后保持点亮）
                // 返回值：true=继续动画, false=动画完成
                if (!ws2812b_effect_saber_extend_frame(P48, &effect_state,
                                                       g_ws2812b_data.single.r, g_ws2812b_data.single.g, g_ws2812b_data.single.b, speed_ms))
                {
                    // 光剑伸出完成，保持点亮状态
                    // 这里可以添加其他处理，比如完成后自动切换到其他效果
                }
                break;

            case 4: // 光剑收回 - 一次性动画（完成后保持熄灭）
                if (!ws2812b_effect_saber_retract_frame(P48, &effect_state, speed_ms))
                {
                    // 光剑收回完成，保持熄灭状态
                }
                break;

            default:
                break;
            }
        }

        // 更新上一次的选项卡状态
        last_active_tab = current_tab;

        // ========== 帧率控制 ==========
        // 【为什么是20ms？】
        // - 20ms = 50fps（每秒50帧），视觉上足够流畅
        // - 开关响应延迟最多20ms，用户几乎感觉不到
        // - 如果需要更快的响应，可以降到10ms（100fps），但会增加CPU占用
        // - 如果需要降低CPU占用，可以提高到30-50ms（20-33fps），但会有明显的延迟感
        //
        // 【阻塞式 vs 非阻塞式对比】
        // 阻塞式：vTaskDelay(50) + 光效内部延时，实际循环时间不可控
        // 非阻塞式：固定20ms循环，保证稳定的帧率和响应速度
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}

// ==================== PCF8575 中断检测示例 ====================

static pcf8575_dev_t g_pcf8575_isr;
static QueueHandle_t g_pcf8575_queue;

// 中断回调函数
static void IRAM_ATTR pcf8575_isr_callback(void)
{
    // 发送队列通知（使用 dummy 值）
    uint32_t dummy = 1;
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    xQueueSendFromISR(g_pcf8575_queue, &dummy, &xHigherPriorityTaskWoken);

    if (xHigherPriorityTaskWoken == pdTRUE)
    {
        portYIELD_FROM_ISR();
    }
}

void pcf8575_isr_task(void *pvParameters)
{
    const char *TAG = "PCF8575_ISR";
    ESP_LOGI(TAG, "中断检测任务启动");

    uint32_t dummy;
    while (1)
    {
        if (xQueueReceive(g_pcf8575_queue, &dummy, portMAX_DELAY))
        {
            // 保存上一次状态（用于边沿检测）
            uint16_t prev_value = g_pcf8575_isr.last_input_state;

            // 中断触发后立刻读取当前电平状态
            uint16_t changed_pins, current_value;
            esp_err_t ret = pcf8575_get_interrupt_pins(&g_pcf8575_isr, &changed_pins, &current_value);

            if (ret != ESP_OK || changed_pins == 0)
            {
                continue;
            }

            // 只检测下降沿（按键按下）
            uint8_t pin;
            while (pcf8575_get_first_edge_pin(&changed_pins, prev_value, current_value,
                                              PCF8575_EDGE_FALLING, &pin) == ESP_OK)
            {
                const char *pin_name = pcf8575_pin_to_name(pin);
                ESP_LOGI(TAG, "P%s 已按下", pin_name);

                // P1~P6 按下时响一下蜂鸣器 (P12)
                if (pin >= 1 && pin <= 6)
                {
                    pcf8575_set_pin_by_name(&g_pcf8575_isr, "12", 0); // 蜂鸣器开
                    vTaskDelay(pdMS_TO_TICKS(50));                    // 响50ms
                    pcf8575_set_pin_by_name(&g_pcf8575_isr, "12", 1); // 蜂鸣器关
                }
                // P7 按下时震动一下 (P11)
                else if (pin == 7)
                {
                    pcf8575_set_pin_by_name(&g_pcf8575_isr, "11", 0); // 震动开
                    vTaskDelay(pdMS_TO_TICKS(500));                   // 震动100ms
                    pcf8575_set_pin_by_name(&g_pcf8575_isr, "11", 1); // 震动关
                }
            }
        }
    }
}

void pcf8575_isr_init(void)
{
    ESP_LOGI("PCF8575_ISR", "初始化中断检测...");

    // 创建队列（每个元素 4 字节，深度 10）
    g_pcf8575_queue = xQueueCreate(10, sizeof(uint32_t));
    if (g_pcf8575_queue == NULL)
    {
        ESP_LOGE("PCF8575_ISR", "队列创建失败");
        return;
    }

    // 初始化 PCF8575（带中断）
    esp_err_t ret = pcf8575_init_with_isr(&g_pcf8575_isr, pcf8575_isr_callback);
    if (ret != ESP_OK)
    {
        ESP_LOGE("PCF8575_ISR", "PCF8575 初始化失败: %s", esp_err_to_name(ret));
        vQueueDelete(g_pcf8575_queue);
        return;
    }
    pcf8575_config_dir(&g_pcf8575_isr, 0x7F00);

    // 初始化输出引脚为低电平
    pcf8575_set_output(&g_pcf8575_isr, 0x0600);

    ESP_LOGI("PCF8575_ISR", "初始化完成，等待按键按下...");

    // 创建中断处理任务
    xTaskCreate(pcf8575_isr_task, "pcf8575_isr", 4096, NULL, 10, NULL);
}

void ADC_tset(void *pvParameters)
{
    adc_voltage_t *p7;
    p7 = adc_voltage_create(GPIO_NUM_7, 10000, 10000);

    float bat_voltage;
    while (1)
    {
        adc_voltage_read_actual(p7, &bat_voltage);
        g_battery_voltage = bat_voltage; // 更新全局变量
        // ESP_LOGI("ADC", "BAT: %.4fV, g_battery_voltage: %.4f", bat_voltage, g_battery_voltage);
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}

// 心跳检测任务 - 每5秒检测一次子设备在线状态
void arm_heartbeat_task(void *pvParameters)
{
    const char *TAG = "ARM_HEARTBEAT";
    uint8_t arm_mac[6] = ARM_MAC_ADDR;
    int8_t rssi = 0;

    ESP_LOGI(TAG, "心跳检测任务启动");

    while (1)
    {
        // 等待ESP-NOW初始化完成
        vTaskDelay(pdMS_TO_TICKS(2000));

        // 发送心跳请求
        esp_err_t ret = now_send_heartbeat(arm_mac, 1000, &rssi);

        if (ret == ESP_OK)
        {
            // 在线 - 设置LED为绿色
            ESP_LOGI(TAG, "机械臂在线, RSSI=%ddBm", rssi);
            mechanical_arm_set_led_state(true);
        }
        else
        {
            // 离线 - 设置LED为红色
            ESP_LOGW(TAG, "机械臂离线");
            mechanical_arm_set_led_state(false);
        }

        // 5秒检测间隔
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}

void esp_now_task(void *pvParameters)
{
    uint8_t g_local_mac[6];
    const char *TAG = "ESP_NOW";
    // 初始化NOW（Master模式）
    esp_err_t ret = now_init(NOW_MODE_MASTER);
    if (ret == ESP_OK)
    {
        ESP_LOGI(TAG, "NOW初始化成功");

        now_get_local_mac(g_local_mac);
        ESP_LOGI(TAG, "本机MAC: " MACSTR, MAC2STR(g_local_mac));
    }
    else
    {
        ESP_LOGE(TAG, "NOW初始化失败");
    }

    while (1)
    {
        // ESP_LOGI(TAG, "本机MAC: " MACSTR, MAC2STR(g_local_mac));
        vTaskDelay(pdMS_TO_TICKS(1000));
        /* code */
    }
}

extern "C" void app_main(void)
{
    ESP_LOGI("MAIN", "开始初始化...");

    // const char *TAG = "MAIN";

    // 创建任务
    TaskHandle_t ws2812_task_handle = NULL;
    pcf8575_isr_init();
    LCD_GUI();
    // 创建任务并获取句柄
    // 优先级有25级，0-24，数字越大优先级越高
    xTaskCreate(ws2812_task, "ws2812_task", WS2812_TASK_STACK_SIZE, NULL, 5, &ws2812_task_handle);
    // 创建ADC任务
    xTaskCreate(ADC_tset, "ADC_tset", WS2812_TASK_STACK_SIZE, NULL, 3, &ws2812_task_handle);
    // 创建舵机任务
    // xTaskCreate(servo_task, "servo_task", SERVO_TASK_STACK_SIZE, NULL, 5, NULL);
    // 延迟初始化 WiFi，避免与其他组件初始化冲突
    vTaskDelay(pdMS_TO_TICKS(1000));
    // wifi_sntp_init(); // 如果需要WiFi连接网络，取消此行注释
    // 初始化 ESP-NOW（NOW_User组件会自动检测WiFi状态）
    vTaskDelay(pdMS_TO_TICKS(500));
    // xTaskCreate(esp_now_task, "esp_now_task", 1024 * 8, NULL, 5, NULL);
    // 创建机械臂心跳检测任务
    vTaskDelay(pdMS_TO_TICKS(1000));
    // xTaskCreate(arm_heartbeat_task, "arm_heartbeat", 4096, NULL, 3, NULL);

    // 主循环
    while (1)
    {
        // 延迟 1 秒
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
