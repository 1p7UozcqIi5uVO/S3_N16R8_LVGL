#include <stdio.h>
#include <string.h>
#include "Led_Driver.h"
#include "NOW_User.h"
#include "esp_log.h"
#include "esp_mac.h"

#define TAG "Led_Driver"

// ==================== Master端全局变量 ====================
static uint8_t s_target_mac[6] = {0};
static bool s_master_initialized = false;

// ==================== Slave端全局变量 ====================
static bool s_slave_initialized = false;
static led_state_t s_led_state = {0};
static void (*s_power_cb)(bool on) = NULL;
static void (*s_brightness_cb)(uint8_t brightness) = NULL;
static void (*s_color_cb)(uint8_t r, uint8_t g, uint8_t b) = NULL;
static void (*s_effect_cb)(led_effect_t effect, uint16_t speed_ms) = NULL;

// ==================== Master端实现 ====================

esp_err_t led_master_init(const uint8_t *target_mac)
{
    if (target_mac == NULL)
    {
        ESP_LOGE(TAG, "目标MAC地址为空");
        return ESP_ERR_INVALID_ARG;
    }

    memcpy(s_target_mac, target_mac, 6);
    s_master_initialized = true;

    ESP_LOGI(TAG, "LED Master初始化完成, 目标MAC: " MACSTR, MAC2STR(s_target_mac));
    return ESP_OK;
}

void led_set_target_mac(const uint8_t *mac)
{
    if (mac != NULL)
    {
        memcpy(s_target_mac, mac, 6);
    }
}

static esp_err_t led_send_cmd(uint8_t cmd, int16_t param1, int16_t param2, uint8_t param3)
{
    if (!s_master_initialized)
    {
        ESP_LOGE(TAG, "LED Master未初始化");
        return ESP_ERR_INVALID_STATE;
    }

    // 构造协议帧
    now_protocol_frame_t frame;
    uint8_t data[5];

    // 打包参数到数据域
    data[0] = (uint8_t)(param1 >> 8);
    data[1] = (uint8_t)(param1 & 0xFF);
    data[2] = (uint8_t)(param2 >> 8);
    data[3] = (uint8_t)(param2 & 0xFF);
    data[4] = param3;

    esp_err_t ret = now_protocol_build_frame(&frame, NOW_DEV_TYPE_LED, cmd,
                                              NOW_DIR_REQ, false, data, 5);
    if (ret != ESP_OK)
    {
        return ret;
    }

    return now_send_frame(s_target_mac, &frame);
}

esp_err_t led_power(bool on)
{
    ESP_LOGI(TAG, "LED电源: %s", on ? "开" : "关");
    return led_send_cmd(LED_CMD_POWER, on ? 1 : 0, 0, 0);
}

esp_err_t led_set_brightness(uint8_t brightness)
{
    if (brightness > 100)
    {
        brightness = 100;
    }
    ESP_LOGI(TAG, "LED亮度: %d%%", brightness);
    return led_send_cmd(LED_CMD_BRIGHTNESS, brightness, 0, 0);
}

esp_err_t led_set_color(uint8_t r, uint8_t g, uint8_t b)
{
    ESP_LOGI(TAG, "LED颜色: R=%d, G=%d, B=%d", r, g, b);

    // 打包RGB到param1和param2
    // param1: 高8位=R, 低8位=G
    // param2: 高8位=B, 低8位=0
    int16_t param1 = (int16_t)((r << 8) | g);
    int16_t param2 = (int16_t)(b << 8);

    return led_send_cmd(LED_CMD_COLOR, param1, param2, 0);
}

esp_err_t led_set_effect(led_effect_t effect)
{
    const char *effect_name = "Unknown";
    switch (effect)
    {
    case LED_EFFECT_OFF:
        effect_name = "OFF";
        break;
    case LED_EFFECT_STATIC:
        effect_name = "STATIC";
        break;
    case LED_EFFECT_BREATH:
        effect_name = "BREATH";
        break;
    case LED_EFFECT_RAINBOW:
        effect_name = "RAINBOW";
        break;
    case LED_EFFECT_MARQUEE:
        effect_name = "MARQUEE";
        break;
    case LED_EFFECT_FLASH:
        effect_name = "FLASH";
        break;
    }

    ESP_LOGI(TAG, "LED光效: %s", effect_name);
    return led_send_cmd(LED_CMD_EFFECT, effect, 0, 0);
}

esp_err_t led_set_speed(uint16_t speed_ms)
{
    ESP_LOGI(TAG, "LED光效速度: %d ms", speed_ms);

    // 速度超过65535时截断
    int16_t param1 = (speed_ms > 65535) ? 65535 : (int16_t)speed_ms;
    return led_send_cmd(LED_CMD_SPEED, param1, 0, 0);
}

esp_err_t led_query_state(led_state_t *state)
{
    ESP_LOGI(TAG, "查询LED状态");
    return led_send_cmd(LED_CMD_QUERY, 0, 0, 0);
}

// ==================== Slave端实现 ====================

/**
 * @brief LED数据接收处理函数
 */
static void led_recv_handler(const uint8_t *src_mac, const now_protocol_frame_t *frame)
{
    ESP_LOGI(TAG, "收到LED命令: cmd=0x%02X", frame->command);

    // 解包参数
    int16_t param1 = (int16_t)((frame->data[0] << 8) | frame->data[1]);
    int16_t param2 = (int16_t)((frame->data[2] << 8) | frame->data[3]);
    uint8_t param3 = frame->data[4];

    switch (frame->command)
    {
    case LED_CMD_POWER:
    {
        // 电源控制: param1=1(开) / 0(关)
        bool on = (param1 != 0);
        s_led_state.power_on = on;
        ESP_LOGI(TAG, "LED电源: %s", on ? "开" : "关");

        if (s_power_cb != NULL)
        {
            s_power_cb(on);
        }
        break;
    }

    case LED_CMD_BRIGHTNESS:
    {
        // 亮度设置: param1=亮度(0-100)
        uint8_t brightness = (uint8_t)param1;
        if (brightness > 100)
        {
            brightness = 100;
        }
        s_led_state.brightness = brightness;
        ESP_LOGI(TAG, "LED亮度: %d%%", brightness);

        if (s_brightness_cb != NULL)
        {
            s_brightness_cb(brightness);
        }
        break;
    }

    case LED_CMD_COLOR:
    {
        // 颜色设置: param1=(R<<8)|G, param2=(B<<8)|0
        uint8_t r = (uint8_t)(param1 >> 8);
        uint8_t g = (uint8_t)(param1 & 0xFF);
        uint8_t b = (uint8_t)(param2 >> 8);

        s_led_state.r = r;
        s_led_state.g = g;
        s_led_state.b = b;
        ESP_LOGI(TAG, "LED颜色: R=%d, G=%d, B=%d", r, g, b);

        if (s_color_cb != NULL)
        {
            s_color_cb(r, g, b);
        }
        break;
    }

    case LED_CMD_EFFECT:
    {
        // 光效设置: param1=光效类型
        led_effect_t effect = (led_effect_t)param1;
        s_led_state.effect = effect;

        const char *effect_name = "Unknown";
        switch (effect)
        {
        case LED_EFFECT_OFF:
            effect_name = "OFF";
            break;
        case LED_EFFECT_STATIC:
            effect_name = "STATIC";
            break;
        case LED_EFFECT_BREATH:
            effect_name = "BREATH";
            break;
        case LED_EFFECT_RAINBOW:
            effect_name = "RAINBOW";
            break;
        case LED_EFFECT_MARQUEE:
            effect_name = "MARQUEE";
            break;
        case LED_EFFECT_FLASH:
            effect_name = "FLASH";
            break;
        }
        ESP_LOGI(TAG, "LED光效: %s", effect_name);

        if (s_effect_cb != NULL)
        {
            s_effect_cb(effect, s_led_state.speed_ms);
        }
        break;
    }

    case LED_CMD_SPEED:
    {
        // 光效速度: param1=速度(ms)
        uint16_t speed_ms = (uint16_t)param1;
        s_led_state.speed_ms = speed_ms;
        ESP_LOGI(TAG, "LED光效速度: %d ms", speed_ms);

        // 速度变化时，重新调用光效回调
        if (s_effect_cb != NULL)
        {
            s_effect_cb(s_led_state.effect, speed_ms);
        }
        break;
    }

    case LED_CMD_QUERY:
    {
        // 查询状态
        ESP_LOGI(TAG, "查询LED状态: power=%s, brightness=%d%%, RGB=(%d,%d,%d), effect=%d, speed=%dms",
                 s_led_state.power_on ? "on" : "off",
                 s_led_state.brightness,
                 s_led_state.r, s_led_state.g, s_led_state.b,
                 s_led_state.effect,
                 s_led_state.speed_ms);
        break;
    }

    default:
        ESP_LOGW(TAG, "未知命令: 0x%02X", frame->command);
        break;
    }
}

esp_err_t led_slave_init(void)
{
    if (s_slave_initialized)
    {
        ESP_LOGW(TAG, "LED Slave已初始化");
        return ESP_OK;
    }

    // 初始化状态
    memset(&s_led_state, 0, sizeof(led_state_t));
    s_led_state.brightness = 100; // 默认亮度100%
    s_led_state.r = 255;          // 默认白色
    s_led_state.g = 255;
    s_led_state.b = 255;
    s_led_state.effect = LED_EFFECT_STATIC;
    s_led_state.speed_ms = 20; // 默认速度20ms

    // 注册接收处理器
    esp_err_t ret = now_register_frame_handler(NOW_DEV_TYPE_LED, led_recv_handler);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "注册LED处理器失败: %s", esp_err_to_name(ret));
        return ret;
    }

    s_slave_initialized = true;
    ESP_LOGI(TAG, "LED Slave初始化完成");
    return ESP_OK;
}

void led_set_power_callback(void (*callback)(bool on))
{
    s_power_cb = callback;
}

void led_set_brightness_callback(void (*callback)(uint8_t brightness))
{
    s_brightness_cb = callback;
}

void led_set_color_callback(void (*callback)(uint8_t r, uint8_t g, uint8_t b))
{
    s_color_cb = callback;
}

void led_set_effect_callback(void (*callback)(led_effect_t effect, uint16_t speed_ms))
{
    s_effect_cb = callback;
}

led_state_t *led_get_state(void)
{
    return &s_led_state;
}
