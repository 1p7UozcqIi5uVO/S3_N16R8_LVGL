/*
 * Copyright 2023 NXP
 * NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
 * accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
 * activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
 * comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
 * terms, then you may not retain, install, activate or otherwise use the software.
 */

/*********************
 *      INCLUDES
 *********************/
#include <stdio.h>

#include "lvgl.h"
#include "custom.h"
#include "scroll_bar.h"

// 根据 TARGET_MCU 宏决定是否包含 WIFI_User.h 和 ST7796_Backlight.h
#if TARGET_MCU
#include "WIFI_User.h"
#include "NOW_User.h"

#include "esp_log.h"
#include "ST7796_Backlight.h"
#endif

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/
#if ENABLE_INFINITE_LOOP
static void infinite_loop_check_timer_cb(lv_timer_t *timer);
#endif
static void create_led_count_modal(lv_ui *ui);
static void ws2812b_screen_load_event_handler(lv_event_t *e);
static void led_count_dec_event_handler(lv_event_t *e);
static void led_count_inc_event_handler(lv_event_t *e);
static void led_count_confirm_event_handler(lv_event_t *e);

/**********************
 *  STATIC VARIABLES
 **********************/
static lv_timer_t *ws2812b_check_timer = NULL; // 定时器，用于检测ws2812b屏幕是否已创建
static bool ws2812b_events_registered = false; // 标记ws2812b屏幕的事件是否已注册
static lv_timer_t *set_check_timer = NULL;     // 定时器，用于检测SET屏幕是否已创建
static bool set_events_registered = false;     // 标记SET屏幕的事件是否已注册
static lv_timer_t *PWM_k_check_timer = NULL;   // 定时器，用于检测PWM_k屏幕是否已创建
static bool PWM_k_events_registered = false;   // 标记PWM_k屏幕的事件是否已注册
static lv_timer_t *mechanical_arm_check_timer = NULL;   // 定时器，用于检测机械臂屏幕是否已创建
static bool mechanical_arm_events_registered = false;   // 标记机械臂屏幕的事件是否已注册
static lv_timer_t *remote_control_car_check_timer = NULL;   // 定时器，用于检测遥控小车屏幕是否已创建
static bool remote_control_car_events_registered = false;   // 标记遥控小车屏幕的事件是否已注册
#if ENABLE_INFINITE_LOOP
static lv_timer_t *infinite_loop_check_timer = NULL;
static bool infinite_loop_initialized = false;
struct scroll_bar_s g_scroll_bar; // 全局滚动条配置
static lv_timer_t *voltage_update_timer = NULL;  // 电压更新定时器
static bool voltage_display_initialized = false;  // 电压显示是否已初始化
#endif

/* WS2812B 全局数据 - MCU直接读取 */
ws2812b_data_t g_ws2812b_data = {0};

/* PWM舵机全局数据 - MCU直接读取 */
pwm_servo_data_t g_pwm_servo_data = {0};

/* 机械臂全局数据 - MCU直接读取 */
mechanical_arm_data_t g_mechanical_arm_data = {0};

/* 遥控小车全局数据 - MCU直接读取 */
remote_control_car_data_t g_remote_control_car_data = {0};

/* 数据变化回调函数指针 */
static ws2812b_data_changed_cb_t s_ws2812b_data_changed_cb = NULL;
static ws2812b_led_init_cb_t s_ws2812b_led_init_cb = NULL;
static pwm_servo_changed_cb_t s_pwm_servo_changed_cb = NULL;

/* 弹窗相关静态变量 */
static lv_obj_t *s_led_count_modal = NULL;
static lv_obj_t *s_led_count_label = NULL;
static lv_obj_t *s_led_count_value = NULL;
static bool s_led_initialized = false;
static int s_temp_led_count = 10;

/* 遥控小车滑动条数值范围定义 */
#define RC_SLIDER_MIN           0       /* 滑动条最小值 */
#define RC_SLIDER_MAX           700     /* 滑动条最大值 */
#define RC_SLIDER_REVERSE_MAX   300     /* 后退区域最大值 */
#define RC_SLIDER_DEAD_MIN      301     /* 死区最小值 */
#define RC_SLIDER_DEAD_MAX      400     /* 死区最大值 */
#define RC_SLIDER_FORWARD_MIN   401     /* 前进区域最小值 */
#define RC_SLIDER_CENTER        350     /* 中心位置（死区中点） */

#if TARGET_MCU
/* 机械臂在线状态 - 默认离线(红色) */
volatile bool g_arm_online_status = false;

/* 机械臂目标MAC地址 */
static const uint8_t s_arm_mac[6] = ARM_MAC_ADDR;

/* LED对象指针 - 用于心跳任务更新LED状态 */
static lv_obj_t *s_mechanical_arm_led = NULL;
#endif

/* 遥控小车输出值范围 */
#define RC_OUTPUT_MIN           (-100)  /* 最大后退速度 */
#define RC_OUTPUT_MAX           100     /* 最大前进速度 */
#define RC_OUTPUT_DEAD          0       /* 死区输出 */

/**
 * Create a demo application
 */

/**
 * WS2812B 数据变化通知函数
 * 调用MCU注册的回调函数
 */
static void ws2812b_notify_data_changed(void)
{
    if (s_ws2812b_data_changed_cb)
    {
        s_ws2812b_data_changed_cb();
    }
}

/**
 * 注册 WS2812B 数据变化回调函数
 * 实机代码调用此函数注册回调，当界面数据变化时会自动调用
 */
void ws2812b_register_data_changed_cb(ws2812b_data_changed_cb_t cb)
{
    s_ws2812b_data_changed_cb = cb;
}

/**
 * 注册 WS2812B LED初始化回调函数
 * 实机代码调用此函数注册回调，当用户确认灯珠数量后会自动调用
 */
void ws2812b_register_led_init_cb(ws2812b_led_init_cb_t cb)
{
    s_ws2812b_led_init_cb = cb;
}

/**
 * 定时器回调函数
 * 每隔100ms检查一次ws2812b屏幕的滑块是否已创建
 * 如果创建成功，则调用custom_ws2812b_init初始化事件和样式
 */
static void ws2812b_check_timer_cb(lv_timer_t *timer)
{
    // printf("[WS2812B] timer_cb: START\n");

    if (timer == NULL)
    {
        // printf("[WS2812B] timer_cb: timer is NULL\n");
        return;
    }

    lv_ui *ui = (lv_ui *)timer->user_data;
    if (ui == NULL)
    {
        // printf("[WS2812B] timer_cb: ui is NULL\n");
        return;
    }

    // printf("[WS2812B] timer_cb: ws2812b_events_registered=%d, slider_R=%p\n",
    //        ws2812b_events_registered, ui->ws2812b_slider_R);

    if (!ws2812b_events_registered && ui->ws2812b_slider_R != NULL)
    {
        // printf("[WS2812B] timer_cb: calling custom_ws2812b_init\n");
        custom_ws2812b_init(ui);          // 初始化ws2812b屏幕的自定义功能
        ws2812b_events_registered = true; // 标记事件已注册
        lv_timer_del(timer);              // 删除定时器（任务完成）
        ws2812b_check_timer = NULL;
        // printf("[WS2812B] timer_cb: custom_ws2812b_init returned\n");
    }
    // printf("[WS2812B] timer_cb: END\n");
}

/**
 * 定时器回调函数
 * 每隔100ms检查一次SET屏幕的menu_1是否已创建
 * 如果创建成功，则调用custom_set_init初始化事件和样式
 */
static void set_check_timer_cb(lv_timer_t *timer)
{
    lv_ui *ui = (lv_ui *)timer->user_data;
    if (!set_events_registered && ui->SET_menu_1_label_1 != NULL)
    {
        custom_set_init(ui);          // 初始化SET屏幕的自定义功能
        set_events_registered = true; // 标记事件已注册
        lv_timer_del(timer);          // 删除定时器（任务完成）
        set_check_timer = NULL;
    }
}

/**
 * 定时器回调函数
 * 每隔100ms检查一次PWM_k屏幕的slider_1是否已创建
 * 如果创建成功，则调用custom_PWM_k_init初始化事件和样式
 */
static void PWM_k_check_timer_cb(lv_timer_t *timer)
{
    lv_ui *ui = (lv_ui *)timer->user_data;
    if (!PWM_k_events_registered && ui->PWM_k_slider_1 != NULL)
    {
        custom_PWM_k_init(ui);       // 初始化PWM_k屏幕的自定义功能
        PWM_k_events_registered = true; // 标记事件已注册
        lv_timer_del(timer);          // 删除定时器（任务完成）
        PWM_k_check_timer = NULL;
    }
}

/**
 * 定时器回调函数
 * 每隔100ms检查一次机械臂屏幕的slider_1是否已创建
 * 如果创建成功，则调用custom_mechanical_arm_init初始化事件和样式
 */
static void mechanical_arm_check_timer_cb(lv_timer_t *timer)
{
    lv_ui *ui = (lv_ui *)timer->user_data;
    if (!mechanical_arm_events_registered && ui->mechanical_arm_slider_1 != NULL)
    {
        custom_mechanical_arm_init(ui);       // 初始化机械臂屏幕的自定义功能
        mechanical_arm_events_registered = true; // 标记事件已注册
        lv_timer_del(timer);                  // 删除定时器（任务完成）
        mechanical_arm_check_timer = NULL;
    }
}

/**
 * 定时器回调函数
 * 每隔100ms检查一次遥控小车屏幕的slider_1是否已创建
 * 如果创建成功，则调用custom_remote_control_car_init初始化事件和样式
 */
static void remote_control_car_check_timer_cb(lv_timer_t *timer)
{
    lv_ui *ui = (lv_ui *)timer->user_data;
    if (!remote_control_car_events_registered && ui->remote_control_car_slider_1 != NULL)
    {
        custom_remote_control_car_init(ui);
        remote_control_car_events_registered = true;
        lv_timer_del(timer);
        remote_control_car_check_timer = NULL;
    }
}

/**
 * 将滑动条原始值(0-700)映射到输出值(-100~100)，包含死区处理
 *
 * 数值范围定义:
 * - 0-300: 后退值，映射到 -100 ~ -1
 * - 301-400: 死区，输出 0
 * - 401-700: 前进值，映射到 1 ~ 100
 *
 * @param raw_value 滑动条原始值 (0-700)
 * @return 输出值 (-100~100)
 */
static int16_t map_rc_slider_to_output(int32_t raw_value)
{
    /* 死区判断 */
    if (raw_value >= RC_SLIDER_DEAD_MIN && raw_value <= RC_SLIDER_DEAD_MAX)
    {
        return RC_OUTPUT_DEAD;  /* 死区，输出0 */
    }

    /* 后退区域 (0-300) */
    if (raw_value <= RC_SLIDER_REVERSE_MAX)
    {
        /* 将 0-300 映射到 -100 ~ -1 */
        /* raw_value=0 -> -100, raw_value=300 -> -1 */
        int32_t mapped = (raw_value * 99) / RC_SLIDER_REVERSE_MAX - 100;
        return (int16_t)mapped;
    }

    /* 前进区域 (401-700) */
    /* 将 401-700 映射到 1 ~ 100 */
    /* raw_value=401 -> 1, raw_value=700 -> 100 */
    int32_t forward_value = raw_value - RC_SLIDER_FORWARD_MIN;
    int32_t forward_range = RC_SLIDER_MAX - RC_SLIDER_FORWARD_MIN + 1;  /* 300 */
    int32_t mapped = (forward_value * 99) / (forward_range - 1) + 1;
    return (int16_t)mapped;
}

/**
 * 更新遥控小车标签显示
 * @param ui UI对象指针
 * @param is_throttle true表示油门，false表示方向
 * @param output_value 输出值 (-100~100)
 */
static void update_rc_label(lv_ui *ui, bool is_throttle, int16_t output_value)
{
    lv_obj_t *label = is_throttle ? ui->remote_control_car_label_2 : ui->remote_control_car_label_1;
    char buf[16];

    if (!label)
        return;

    /* 只显示数值 */
    lv_snprintf(buf, sizeof(buf), "%d", output_value);
    lv_label_set_text(label, buf);
}

/**
 * 遥控小车滑动条事件处理函数
 * 处理值变化和松开触摸事件
 *
 * 支持油门(纵向slider_1)和方向(横向slider_2)两个滑动条
 *
 * 在死区内松开触摸时，滑块回到死区中心；在死区外松开时，滑块停在当前位置
 */
void remote_control_car_slider_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_ui *ui = lv_event_get_user_data(e);
    lv_obj_t *target = lv_event_get_target(e);

    /* 判断是哪个滑动条 */
    bool is_throttle = (target == ui->remote_control_car_slider_1);
    bool is_steering = (target == ui->remote_control_car_slider_2);

    if (code == LV_EVENT_VALUE_CHANGED)
    {
        /* 滑动条值改变 */
        int32_t raw_value = lv_slider_get_value(target);
        int16_t output = map_rc_slider_to_output(raw_value);

        if (is_throttle)
        {
            /* 油门控制 */
            g_remote_control_car_data.throttle = output;
            update_rc_label(ui, true, output);
        }
        else if (is_steering)
        {
            /* 方向控制 */
            g_remote_control_car_data.steering = output;
            update_rc_label(ui, false, output);
        }
    }
    else if (code == LV_EVENT_RELEASED || code == LV_EVENT_PRESS_LOST)
    {
        /* 获取当前滑动条值 */
        int32_t raw_value = lv_slider_get_value(target);

        /* 判断是否在死区内，如果是则回到死区中心，否则保持当前位置 */
        if (raw_value >= RC_SLIDER_DEAD_MIN && raw_value <= RC_SLIDER_DEAD_MAX)
        {
            /* 在死区内，回到死区中心 */
            lv_slider_set_value(target, RC_SLIDER_CENTER, LV_ANIM_ON);

            if (is_throttle)
            {
                g_remote_control_car_data.throttle = 0;
                update_rc_label(ui, true, 0);
            }
            else if (is_steering)
            {
                g_remote_control_car_data.steering = 0;
                update_rc_label(ui, false, 0);
            }
        }
        /* 在死区外，滑块保持当前位置，不回弹 */
    }
}

/**
 * 遥控小车屏幕初始化函数
 * 注册滑动条事件处理，初始化控件
 */
void custom_remote_control_car_init(lv_ui *ui)
{
    if (!ui->remote_control_car)
        return;

    /* 初始化油门滑动条 (纵向 slider_1) */
    if (ui->remote_control_car_slider_1)
    {
        /* 确保范围是 0-700 */
        lv_slider_set_range(ui->remote_control_car_slider_1, RC_SLIDER_MIN, RC_SLIDER_MAX);
        /* 设置初始值在死区中心 (350) */
        lv_slider_set_value(ui->remote_control_car_slider_1, RC_SLIDER_CENTER, LV_ANIM_OFF);

        /* 注册事件处理 */
        lv_obj_add_event_cb(ui->remote_control_car_slider_1,
                           remote_control_car_slider_event_handler,
                           LV_EVENT_VALUE_CHANGED, ui);
        lv_obj_add_event_cb(ui->remote_control_car_slider_1,
                           remote_control_car_slider_event_handler,
                           LV_EVENT_RELEASED, ui);
        lv_obj_add_event_cb(ui->remote_control_car_slider_1,
                           remote_control_car_slider_event_handler,
                           LV_EVENT_PRESS_LOST, ui);

        /* 初始化全局数据 */
        g_remote_control_car_data.throttle = 0;
        update_rc_label(ui, true, 0);
    }

    /* 初始化方向滑动条 (横向 slider_2) */
    if (ui->remote_control_car_slider_2)
    {
        lv_slider_set_range(ui->remote_control_car_slider_2, RC_SLIDER_MIN, RC_SLIDER_MAX);
        lv_slider_set_value(ui->remote_control_car_slider_2, RC_SLIDER_CENTER, LV_ANIM_OFF);

        lv_obj_add_event_cb(ui->remote_control_car_slider_2,
                           remote_control_car_slider_event_handler,
                           LV_EVENT_VALUE_CHANGED, ui);
        lv_obj_add_event_cb(ui->remote_control_car_slider_2,
                           remote_control_car_slider_event_handler,
                           LV_EVENT_RELEASED, ui);
        lv_obj_add_event_cb(ui->remote_control_car_slider_2,
                           remote_control_car_slider_event_handler,
                           LV_EVENT_PRESS_LOST, ui);

        g_remote_control_car_data.steering = 0;
        update_rc_label(ui, false, 0);
    }

    /* 初始化开关状态 */
    if (ui->remote_control_car_sw_1)
    {
        g_remote_control_car_data.remote_enabled =
            lv_obj_has_state(ui->remote_control_car_sw_1, LV_STATE_CHECKED);
    }
}

/**
 * 更新LED颜色和标签显示
 * 获取三个滑块的RGB值，更新LED颜色和对应的数值标签
 */
static void update_led_color(lv_ui *ui)
{
    // 获取三个滑块的当前值
    int32_t r = lv_slider_get_value(ui->ws2812b_slider_R);
    int32_t g = lv_slider_get_value(ui->ws2812b_slider_G);
    int32_t b = lv_slider_get_value(ui->ws2812b_slider_B);

    // 将数值转换为字符串
    char buf_r[8], buf_g[8], buf_b[8];
    lv_snprintf(buf_r, sizeof(buf_r), "%d", (int)r);
    lv_snprintf(buf_g, sizeof(buf_g), "%d", (int)g);
    lv_snprintf(buf_b, sizeof(buf_b), "%d", (int)b);

    // 更新标签显示的数值
    lv_label_set_text(ui->ws2812b_label_R, buf_r);
    lv_label_set_text(ui->ws2812b_label_G, buf_g);
    lv_label_set_text(ui->ws2812b_label_B, buf_b);

    // 更新LED的颜色
    lv_color_t color = lv_color_make(r, g, b);
    lv_led_set_color(ui->ws2812b_ws2812_led, color);
    lv_obj_invalidate(ui->ws2812b_ws2812_led); // 刷新LED显示
}

/**
 * 滑块事件处理函数
 * 当滑块值改变时触发，调用update_led_color更新LED和标签
 */
void ws2812b_slider_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_VALUE_CHANGED)
    {
        lv_ui *ui = lv_event_get_user_data(e);
        update_led_color(ui); // 更新LED颜色和数值显示

        // 更新全局数据并通知
        g_ws2812b_data.single.r = lv_slider_get_value(ui->ws2812b_slider_R);
        g_ws2812b_data.single.g = lv_slider_get_value(ui->ws2812b_slider_G);
        g_ws2812b_data.single.b = lv_slider_get_value(ui->ws2812b_slider_B);
        ws2812b_notify_data_changed();
    }
}

/**
 * 时间和数量滑块事件处理函数
 * 当滑块值改变时触发，更新time_ms和number标签显示
 */
void ws2812b_slider_time_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_VALUE_CHANGED)
    {
        lv_ui *ui = lv_event_get_user_data(e);
        int32_t value = lv_slider_get_value(ui->ws2812b_slider_time);
        char buf[8];
        lv_snprintf(buf, sizeof(buf), "%d", (int)value);
        lv_label_set_text(ui->ws2812b_time_ms, buf);

        // 更新数量标签
        value = lv_slider_get_value(ui->ws2812b_slider_Num);
        lv_snprintf(buf, sizeof(buf), "%d", (int)value);
        lv_label_set_text(ui->ws2812b_label_number, buf);

        // 更新全局数据并通知
        g_ws2812b_data.effect.time_ms = lv_slider_get_value(ui->ws2812b_slider_time);
        g_ws2812b_data.effect.count = lv_slider_get_value(ui->ws2812b_slider_Num);
        ws2812b_notify_data_changed();
    }
}

/**
 * 下拉列表事件处理函数
 * 当选择光效时更新配置
 */
void ws2812b_ddlist_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_VALUE_CHANGED)
    {
        lv_ui *ui = lv_event_get_user_data(e);
        g_ws2812b_data.effect.effect_id = lv_dropdown_get_selected(ui->ws2812b_ddlist_1);
        ws2812b_notify_data_changed();
    }
}

/**
 * 光效开关事件处理函数
 * 当开关状态改变时更新effect_enable字段
 */
void ws2812b_sw_1_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_VALUE_CHANGED)
    {
        lv_ui *ui = lv_event_get_user_data(e);
        if (ui->ws2812b_sw_1)
        {
            bool state = lv_obj_has_state(ui->ws2812b_sw_1, LV_STATE_CHECKED);
            g_ws2812b_data.effect.effect_enable = state;
            ws2812b_notify_data_changed();
        }
    }
}

/**
 * PWM舵机slider_1事件处理函数
 * 当滑块值改变时更新label_6显示舵机角度
 */
void PWM_k_slider_1_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_VALUE_CHANGED)
    {
        lv_ui *ui = lv_event_get_user_data(e);
        int32_t angle = lv_slider_get_value(ui->PWM_k_slider_1);
        char buf[8];
        lv_snprintf(buf, sizeof(buf), "%d", (int)angle);
        lv_label_set_text(ui->PWM_k_label_6, buf);

        // 更新全局数据并通知
        g_pwm_servo_data.angle = (uint16_t)angle;
        if (s_pwm_servo_changed_cb)
        {
            s_pwm_servo_changed_cb();
        }
    }
}

/**
 * PWM舵机数据变化通知函数
 * 调用MCU注册的回调函数
 */
static void PWM_k_notify_data_changed(void)
{
    if (s_pwm_servo_changed_cb)
    {
        s_pwm_servo_changed_cb();
    }
}

/**
 * 注册 PWM舵机 数据变化回调函数
 * 实机代码调用此函数注册回调，当界面数据变化时会自动调用
 */
void pwm_register_servo_changed_cb(pwm_servo_changed_cb_t cb)
{
    s_pwm_servo_changed_cb = cb;
}

/**
 * WS2812B屏幕加载事件处理器
 * 当WS2812B屏幕加载时触发，检查是否需要显示弹窗
 */
static void ws2812b_screen_load_event_handler(lv_event_t *e)
{
    // printf("[WS2812B] screen_load_event: START\n");

    if (e == NULL)
    {
        // printf("[WS2812B] screen_load_event: e is NULL\n");
        return;
    }

    lv_ui *ui = lv_event_get_user_data(e);
    if (ui == NULL)
    {
        // printf("[WS2812B] screen_load_event: ui is NULL\n");
        return;
    }

    if (ui->ws2812b == NULL)
    {
        // printf("[WS2812B] screen_load_event: ui->ws2812b is NULL\n");
        return;
    }

    // printf("[WS2812B] screen_load_event: s_led_initialized=%d\n", s_led_initialized);

    // 如果尚未初始化LED数量，显示弹窗
    if (!s_led_initialized)
    {
        // printf("[WS2812B] screen_load_event: calling create_led_count_modal\n");
        create_led_count_modal(ui);
        // printf("[WS2812B] screen_load_event: create_led_count_modal returned\n");
    }
    // printf("[WS2812B] screen_load_event: END\n");
}

/**
 * 灯珠数量弹窗 - 减按钮事件
 */
static void led_count_dec_event_handler(lv_event_t *e)
{
    // printf("[WS2812B] dec button clicked, current count=%d\n", s_temp_led_count);
    if (s_temp_led_count > 1)
    {
        s_temp_led_count--;
        char buf[8];
        lv_snprintf(buf, sizeof(buf), "%d", s_temp_led_count);
        lv_label_set_text(s_led_count_value, buf);
        // printf("[WS2812B] dec button: new count=%d\n", s_temp_led_count);
    }
}

/**
 * 灯珠数量弹窗 - 加按钮事件
 */
static void led_count_inc_event_handler(lv_event_t *e)
{
    // printf("[WS2812B] inc button clicked, current count=%d\n", s_temp_led_count);
    if (s_temp_led_count < 999)
    {
        s_temp_led_count++;
        char buf[8];
        lv_snprintf(buf, sizeof(buf), "%d", s_temp_led_count);
        lv_label_set_text(s_led_count_value, buf);
        // printf("[WS2812B] inc button: new count=%d\n", s_temp_led_count);
    }
}

/**
 * 灯珠数量弹窗 - 确认按钮事件
 */
static void led_count_confirm_event_handler(lv_event_t *e)
{
    lv_ui *ui = lv_event_get_user_data(e);

    // 更新全局数据
    g_ws2812b_data.led_count = (uint16_t)s_temp_led_count;
    s_led_initialized = true;

    // 更新label_5显示
    char buf[8];
    lv_snprintf(buf, sizeof(buf), "%d", s_temp_led_count);
    lv_label_set_text(ui->ws2812b_label_5, buf);

    // 调用MCU初始化回调
    if (s_ws2812b_led_init_cb)
    {
        s_ws2812b_led_init_cb(s_temp_led_count);
    }

    // 删除弹窗
    lv_obj_del(s_led_count_modal);
    s_led_count_modal = NULL;

    // 通知数据变化
    ws2812b_notify_data_changed();
}

/**
 * 创建灯珠数量设置弹窗
 */
static void create_led_count_modal(lv_ui *ui)
{
    // printf("[WS2812B] create_modal: START\n");

    if (ui == NULL)
    {
        // printf("[WS2812B] create_modal: ui is NULL\n");
        return;
    }

    if (ui->ws2812b == NULL)
    {
        // printf("[WS2812B] create_modal: ui->ws2812b is NULL\n");
        return;
    }

    // printf("[WS2812B] create_modal: getting screen\n");
    lv_obj_t *screen = lv_obj_get_screen(ui->ws2812b);
    // printf("[WS2812B] create_modal: screen=%p\n", (void*)screen);

    if (screen == NULL)
    {
        // printf("[WS2812B] create_modal: screen is NULL\n");
        return;
    }

    // printf("[WS2812B] create_modal: creating modal background\n");
    // 1. 创建全屏50%透明模态背景
    s_led_count_modal = lv_obj_create(screen);
    lv_obj_set_size(s_led_count_modal, LV_PCT(100), LV_PCT(100));
    lv_obj_set_pos(s_led_count_modal, 0, 0);
    lv_obj_set_style_bg_opa(s_led_count_modal, LV_OPA_50, 0);
    lv_obj_set_style_bg_color(s_led_count_modal, lv_color_black(), 0);
    lv_obj_set_style_border_width(s_led_count_modal, 0, 0);
    lv_obj_add_flag(s_led_count_modal, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_move_background(s_led_count_modal);

    // 2. 创建弹窗容器
    lv_obj_t *popup = lv_obj_create(s_led_count_modal);
    lv_obj_set_size(popup, 300, 280);
    lv_obj_center(popup);
    lv_obj_set_style_bg_color(popup, lv_color_hex(0x404040), 0);
    lv_obj_set_style_bg_opa(popup, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(popup, 15, 0);
    lv_obj_set_style_border_width(popup, 0, 0);
    lv_obj_set_style_pad_all(popup, 15, 0);

    // printf("[WS2812B] create_modal: popup created, creating title\n");
    // 3. 标题标签 - 居中 (x=135是270px宽度的中心)
    lv_obj_t *title = lv_label_create(popup);
    lv_label_set_text(title, "设置灯珠数量");
    lv_obj_set_style_text_color(title, lv_color_white(), 0);
    lv_obj_set_style_text_font(title, &lv_font_FangZhengKaiTi_GBK_20, 0);
    lv_obj_set_align(title, LV_ALIGN_TOP_MID);
    lv_obj_set_y(title, 10);

    // printf("[WS2812B] create_modal: creating value label\n");
    // 4. 数值显示标签 - 居中
    s_led_count_value = lv_label_create(popup);
    char buf[8];
    lv_snprintf(buf, sizeof(buf), "%d", s_temp_led_count);
    lv_label_set_text(s_led_count_value, buf);
    lv_obj_set_style_text_color(s_led_count_value, lv_color_white(), 0);
    lv_obj_set_style_text_font(s_led_count_value, &lv_font_montserratMedium_30, 0);
    lv_obj_set_align(s_led_count_value, LV_ALIGN_TOP_MID);
    lv_obj_set_y(s_led_count_value, 50);

    // printf("[WS2812B] create_modal: creating dec button\n");
    // 5. 减按钮 - 居中位置左侧
    lv_obj_t *btn_dec = lv_btn_create(popup);
    lv_obj_set_size(btn_dec, 60, 45);
    lv_obj_set_pos(btn_dec, 30, 100);
    lv_obj_set_style_bg_color(btn_dec, lv_color_hex(0x0078d7), 0);
    lv_obj_set_style_radius(btn_dec, 10, 0);
    lv_obj_add_event_cb(btn_dec, led_count_dec_event_handler, LV_EVENT_CLICKED, NULL);

    lv_obj_t *label_dec = lv_label_create(btn_dec);
    lv_label_set_text(label_dec, "-");
    lv_obj_set_style_text_color(label_dec, lv_color_white(), 0);
    lv_obj_set_style_text_font(label_dec, &lv_font_montserratMedium_30, 0);
    lv_obj_center(label_dec);

    // printf("[WS2812B] create_modal: creating inc button\n");
    // 6. 加按钮 - 居中位置右侧
    lv_obj_t *btn_inc = lv_btn_create(popup);
    lv_obj_set_size(btn_inc, 60, 45);
    lv_obj_set_pos(btn_inc, 180, 100);
    lv_obj_set_style_bg_color(btn_inc, lv_color_hex(0x0078d7), 0);
    lv_obj_set_style_radius(btn_inc, 10, 0);
    lv_obj_add_event_cb(btn_inc, led_count_inc_event_handler, LV_EVENT_CLICKED, NULL);

    lv_obj_t *label_inc = lv_label_create(btn_inc);
    lv_label_set_text(label_inc, "+");
    lv_obj_set_style_text_color(label_inc, lv_color_white(), 0);
    lv_obj_set_style_text_font(label_inc, &lv_font_montserratMedium_30, 0);
    lv_obj_center(label_inc);

    // printf("[WS2812B] create_modal: creating confirm button\n");
    // 7. 确认按钮 - 居中
    lv_obj_t *btn_confirm = lv_btn_create(popup);
    lv_obj_set_size(btn_confirm, 120, 45);
    lv_obj_set_align(btn_confirm, LV_ALIGN_TOP_MID);
    lv_obj_set_y(btn_confirm, 160);
    lv_obj_set_style_bg_color(btn_confirm, lv_color_hex(0x107c10), 0);
    lv_obj_set_style_radius(btn_confirm, 10, 0);
    lv_obj_add_event_cb(btn_confirm, led_count_confirm_event_handler, LV_EVENT_CLICKED, ui);

    lv_obj_t *label_confirm = lv_label_create(btn_confirm);
    lv_label_set_text(label_confirm, "确认");
    lv_obj_set_style_text_color(label_confirm, lv_color_white(), 0);
    lv_obj_set_style_text_font(label_confirm, &lv_font_FangZhengKaiTi_GBK_20, 0);
    lv_obj_center(label_confirm);

    // printf("[WS2812B] create_modal: moving modal to foreground\n");
    // 将模态背景和弹窗移到最顶层
    lv_obj_move_foreground(s_led_count_modal);
    lv_obj_move_foreground(popup);

    // printf("[WS2812B] create_modal: moving btn_1 to foreground\n");
    // 将返回按钮移到最上层（不被模态背景拦截）
    if (ui->ws2812b_btn_1 != NULL)
    {
        lv_obj_move_foreground(ui->ws2812b_btn_1);
        // printf("[WS2812B] create_modal: btn_1 moved successfully\n");
    }
    else
    {
        // printf("[WS2812B] create_modal: btn_1 is NULL, skipping\n");
    }
    // printf("[WS2812B] create_modal: END\n");
}

/**
 * 选项卡切换事件处理函数
 * 当切换选项卡时更新 active_tab
 */
void ws2812b_tabview_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_VALUE_CHANGED)
    {
        lv_ui *ui = lv_event_get_user_data(e);
        g_ws2812b_data.active_tab = lv_tabview_get_tab_act(ui->ws2812b_tabview_1);
        ws2812b_notify_data_changed();
    }
}

/**
 * SET屏幕亮度滑块事件处理函数
 * 当滑块值改变时触发，更新SET_label_1显示亮度百分比并设置背光
 */
void set_slider_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_VALUE_CHANGED)
    {
        lv_ui *ui = lv_event_get_user_data(e);
        int32_t value = lv_slider_get_value(ui->SET_slider_1);
        char buf[8];
        lv_snprintf(buf, sizeof(buf), "%d", (int)value);
        lv_label_set_text(ui->SET_label_1, buf);

#if TARGET_MCU
        // 设置背光亮度 (0-100)
        ST7796_SetBacklight((uint8_t)value);
#endif
    }
}

/**
 * 时间校准确认按钮事件处理函数
 * 读取 roller_1(小时) 和 roller_2(分钟) 的值，设置到时钟
 */
void set_time_confirm_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_CLICKED)
    {
        lv_ui *ui = lv_event_get_user_data(e);

        // 获取 roller 的选中索引
        uint16_t hour_index = lv_roller_get_selected(ui->SET_roller_1);
        uint16_t min_index = lv_roller_get_selected(ui->SET_roller_2);

        // 转换为实际时间值
        int new_hour = hour_index + 1; // roller_1: 1-23,0 (索引+1)
        int new_min = min_index * 2;   // roller_2: 0,2,4...58 (索引*2)
        int new_sec = 0;               // 秒数重置为0

        // 设置 SET 页面的时钟变量
        extern int SET_digital_clock_1_hour_value;
        extern int SET_digital_clock_1_min_value;
        extern int SET_digital_clock_1_sec_value;

        SET_digital_clock_1_hour_value = new_hour;
        SET_digital_clock_1_min_value = new_min;
        SET_digital_clock_1_sec_value = new_sec;

        // 更新 SET 页面的时钟显示
        if (lv_obj_is_valid(ui->SET_digital_clock_1))
        {
            lv_dclock_set_text_fmt(ui->SET_digital_clock_1, "%02d:%02d:%02d",
                                   new_hour, new_min, new_sec);
        }

        // 同时更新循环页面的时钟（保持两个页面时间同步）
        extern int Infinite_loop_digital_clock_1_hour_value;
        extern int Infinite_loop_digital_clock_1_min_value;
        extern int Infinite_loop_digital_clock_1_sec_value;
        extern lv_ui guider_ui;

        Infinite_loop_digital_clock_1_hour_value = new_hour;
        Infinite_loop_digital_clock_1_min_value = new_min;
        Infinite_loop_digital_clock_1_sec_value = new_sec;

        // 更新循环页面的时钟显示（如果有效）
        if (lv_obj_is_valid(guider_ui.Infinite_loop_digital_clock_1))
        {
            lv_dclock_set_text_fmt(guider_ui.Infinite_loop_digital_clock_1, "%02d:%02d:%02d",
                                   new_hour, new_min, new_sec);
        }
    }
}

/**
 * 网络校时按钮事件处理函数
 * 调用WIFI_User组件的get_network_time获取网络时间并设置到时钟
 */
void set_time_network_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_CLICKED)
    {
#if TARGET_MCU
        lv_ui *ui = lv_event_get_user_data(e);

        int new_hour = 0, new_min = 0, new_sec = 0;

        // 调用WIFI_User组件的网络校时接口
        if (get_network_time(&new_hour, &new_min, &new_sec))
        {
            // 设置 SET 页面的时钟变量
            extern int SET_digital_clock_1_hour_value;
            extern int SET_digital_clock_1_min_value;
            extern int SET_digital_clock_1_sec_value;

            SET_digital_clock_1_hour_value = new_hour;
            SET_digital_clock_1_min_value = new_min;
            SET_digital_clock_1_sec_value = new_sec;

            // 更新 SET 页面的时钟显示
            if (lv_obj_is_valid(ui->SET_digital_clock_1))
            {
                lv_dclock_set_text_fmt(ui->SET_digital_clock_1, "%02d:%02d:%02d",
                                       new_hour, new_min, new_sec);
            }

            // 同时更新循环页面的时钟
            extern int Infinite_loop_digital_clock_1_hour_value;
            extern int Infinite_loop_digital_clock_1_min_value;
            extern int Infinite_loop_digital_clock_1_sec_value;
            extern lv_ui guider_ui;

            Infinite_loop_digital_clock_1_hour_value = new_hour;
            Infinite_loop_digital_clock_1_min_value = new_min;
            Infinite_loop_digital_clock_1_sec_value = new_sec;

            // 更新循环页面的时钟显示
            if (lv_obj_is_valid(guider_ui.Infinite_loop_digital_clock_1))
            {
                lv_dclock_set_text_fmt(guider_ui.Infinite_loop_digital_clock_1, "%02d:%02d:%02d",
                                       new_hour, new_min, new_sec);
            }
        }
#else
        // ESP_LOGI("SET_TIME", "模拟器环境：跳过 WiFi 时间同步");
#endif
    }
}

/**
 * ws2812b屏幕初始化函数
 * 设置滑块的样式（旋钮颜色、指示器颜色）并注册事件处理
 */
void custom_ws2812b_init(lv_ui *ui)
{
    // printf("[WS2812B] custom_init: START\n");

    if (ui == NULL)
    {
        // printf("[WS2812B] custom_init: ui is NULL\n");
        return;
    }

    // 如果尚未初始化LED数量，直接显示弹窗
    if (!s_led_initialized)
    {
        // printf("[WS2812B] custom_init: calling create_led_count_modal\n");
        create_led_count_modal(ui);
        // printf("[WS2812B] custom_init: create_led_count_modal returned\n");
    }

    // 设置tabview标签按钮的字体为方正楷体GBK 20(支持中文)
    if (ui->ws2812b_tabview_1)
    {
        lv_obj_t *tab_btns = lv_tabview_get_tab_btns(ui->ws2812b_tabview_1);
        if (tab_btns)
        {
            // 需要在LV_PART_ITEMS上设置字体,覆盖生成代码中的样式
            // 针对DEFAULT和CHECKED状态都设置
            lv_obj_set_style_text_font(tab_btns, &lv_font_FangZhengKaiTi_GBK_20, LV_PART_ITEMS | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(tab_btns, &lv_font_FangZhengKaiTi_GBK_20, LV_PART_ITEMS | LV_STATE_CHECKED);
            lv_obj_set_style_text_font(tab_btns, &lv_font_FangZhengKaiTi_GBK_20, LV_PART_ITEMS | LV_STATE_PRESSED);
        }
        // 注册选项卡切换事件
        lv_obj_add_event_cb(ui->ws2812b_tabview_1, ws2812b_tabview_event_handler, LV_EVENT_VALUE_CHANGED, ui);
    }

    // 设置ddlist_1下拉列表的字体为宋体CJK 16(支持中文)
    if (ui->ws2812b_ddlist_1)
    {
        lv_obj_t *ddlist = lv_dropdown_get_list(ui->ws2812b_ddlist_1);
        if (ddlist)
        {
            // 设置列表的字体
            lv_obj_set_style_text_font(ddlist, &lv_font_FangZhengKaiTi_GBK_20, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(ddlist, &lv_font_FangZhengKaiTi_GBK_20, LV_PART_SELECTED | LV_STATE_CHECKED);
        }
        // 注册下拉列表事件
        lv_obj_add_event_cb(ui->ws2812b_ddlist_1, ws2812b_ddlist_event_handler, LV_EVENT_VALUE_CHANGED, ui);
    }

    // 注册光效开关事件
    if (ui->ws2812b_sw_1)
    {
        lv_obj_add_event_cb(ui->ws2812b_sw_1, ws2812b_sw_1_event_handler, LV_EVENT_VALUE_CHANGED, ui);
        // 初始化开关状态到全局变量
        g_ws2812b_data.effect.effect_enable = lv_obj_has_state(ui->ws2812b_sw_1, LV_STATE_CHECKED);
    }

    // 初始化R滑块：设置旋钮为黄色，指示器为粉红色
    if (ui->ws2812b_slider_R)
    {
        lv_obj_set_style_bg_color(ui->ws2812b_slider_R, lv_color_hex(0xffff00), LV_PART_KNOB | LV_STATE_DEFAULT);
        lv_obj_set_style_bg_color(ui->ws2812b_slider_R, lv_color_hex(0xff0080), LV_PART_INDICATOR | LV_STATE_DEFAULT);
        lv_obj_add_event_cb(ui->ws2812b_slider_R, ws2812b_slider_event_handler, LV_EVENT_VALUE_CHANGED, ui);
    }

    // 初始化G滑块：设置旋钮为黄色，指示器为青绿色
    if (ui->ws2812b_slider_G)
    {
        lv_obj_set_style_bg_color(ui->ws2812b_slider_G, lv_color_hex(0xffff00), LV_PART_KNOB | LV_STATE_DEFAULT);
        lv_obj_set_style_bg_color(ui->ws2812b_slider_G, lv_color_hex(0x00ff80), LV_PART_INDICATOR | LV_STATE_DEFAULT);
        lv_obj_add_event_cb(ui->ws2812b_slider_G, ws2812b_slider_event_handler, LV_EVENT_VALUE_CHANGED, ui);
    }

    // 初始化B滑块：设置旋钮为黄色，指示器为紫色
    if (ui->ws2812b_slider_B)
    {
        lv_obj_set_style_bg_color(ui->ws2812b_slider_B, lv_color_hex(0xffff00), LV_PART_KNOB | LV_STATE_DEFAULT);
        lv_obj_set_style_bg_color(ui->ws2812b_slider_B, lv_color_hex(0x8000ff), LV_PART_INDICATOR | LV_STATE_DEFAULT);
        lv_obj_add_event_cb(ui->ws2812b_slider_B, ws2812b_slider_event_handler, LV_EVENT_VALUE_CHANGED, ui);
    }

    // 初始化时间滑块：注册事件处理
    if (ui->ws2812b_slider_time)
    {
        lv_obj_add_event_cb(ui->ws2812b_slider_time, ws2812b_slider_time_event_handler, LV_EVENT_VALUE_CHANGED, ui);
    }

    // 初始化数量滑块：注册事件处理
    if (ui->ws2812b_slider_Num)
    {
        lv_obj_add_event_cb(ui->ws2812b_slider_Num, ws2812b_slider_time_event_handler, LV_EVENT_VALUE_CHANGED, ui);
    }
}

/**
 * SET屏幕初始化函数
 * 设置menu_1选项卡的字体为方正楷体GBK 20(支持中文)
 */
void custom_set_init(lv_ui *ui)
{
    if (!ui->SET_menu_1)
        return;

    // ========== 1. 隐藏 menu 的默认标题 ==========
    lv_menu_set_mode_header(ui->SET_menu_1, LV_MENU_HEADER_TOP_FIXED);

    // ========== 2. 调整 menu 整体大小，顶部留出 40 像素 ==========
    lv_obj_set_pos(ui->SET_menu_1, 0, 40);     // 从 y=40 开始
    lv_obj_set_size(ui->SET_menu_1, 480, 280); // 宽度 480，高度 280（320-40）

    // ========== 3. 设置侧边栏宽度为 120 像素，关闭滚动条，设置背景透明 ==========
    lv_menu_t *menu = (lv_menu_t *)ui->SET_menu_1;
    if (menu && menu->sidebar)
    {
        lv_obj_set_width(menu->sidebar, 120);
        // 关闭侧边栏滚动条
        lv_obj_set_scrollbar_mode(menu->sidebar, LV_SCROLLBAR_MODE_OFF);
        // 设置背景透明
        lv_obj_set_style_bg_opa(menu->sidebar, LV_OPA_TRANSP, LV_PART_MAIN);

        // ========== 4. 隐藏 sidebar 标题栏 ==========
        lv_obj_t *sidebar_header = lv_menu_get_sidebar_header(ui->SET_menu_1);
        if (sidebar_header)
        {
            lv_obj_add_flag(sidebar_header, LV_OBJ_FLAG_HIDDEN); // 隐藏标题栏
        }
    }

    // ========== 5. 设置选项卡字体颜色为白色 ==========
    lv_obj_t *labels[] = {ui->SET_menu_1_label_1, ui->SET_menu_1_label_2,
                          ui->SET_menu_1_label_3, ui->SET_menu_1_label_4,
                          ui->SET_menu_1_label_5, ui->SET_menu_1_label_6,
                          ui->SET_menu_1_label_7};
    for (int i = 0; i < 7; i++)
    {
        if (labels[i])
        {
            lv_obj_set_style_text_font(labels[i], &lv_font_FangZhengKaiTi_GBK_20, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(labels[i], &lv_font_FangZhengKaiTi_GBK_20, LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_text_color(labels[i], lv_color_white(), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(labels[i], lv_color_white(), LV_PART_MAIN | LV_STATE_PRESSED);
        }
    }

    // ========== 6. 调整 sidebar_page 内边距并设置背景透明 ==========
    lv_obj_t *sidebar_page = NULL;
    if (menu && menu->sidebar_page)
    {
        sidebar_page = menu->sidebar_page;
    }

    if (sidebar_page)
    {
        // pad_top: 内容区顶部距离容器顶部的内边距（像素）
        // 用于控制第一个菜单项距离侧边栏顶部的间距
        lv_obj_set_style_pad_top(sidebar_page, 10, LV_PART_MAIN);

        // pad_bottom: 内容区底部距离容器底部的内边距（像素）
        // 用于控制最后一个菜单项距离侧边栏底部的间距
        lv_obj_set_style_pad_bottom(sidebar_page, 10, LV_PART_MAIN);

        // pad_left: 内容区左侧距离容器左侧的内边距（像素）
        // 用于控制菜单项文字距离侧边栏左边缘的间距
        lv_obj_set_style_pad_left(sidebar_page, 8, LV_PART_MAIN);

        // pad_right: 内容区右侧距离容器右侧的内边距（像素）
        // 用于控制菜单项文字距离侧边栏右边缘的间距
        lv_obj_set_style_pad_right(sidebar_page, 8, LV_PART_MAIN);

        // pad_row: 子元素之间（垂直方向）的间距（像素）
        // 用于控制相邻两个菜单项之间的垂直间距
        lv_obj_set_style_pad_row(sidebar_page, 10, LV_PART_MAIN);

        // 设置 sidebar_page 背景透明
        lv_obj_set_style_bg_opa(sidebar_page, LV_OPA_TRANSP, LV_PART_MAIN);
        // 关闭 sidebar_page 滚动条
        lv_obj_set_scrollbar_mode(sidebar_page, LV_SCROLLBAR_MODE_OFF);
    }

    // ========== 7. 注册屏幕亮度滑块事件处理 ==========
    if (ui->SET_slider_1)
    {
        lv_obj_add_event_cb(ui->SET_slider_1, set_slider_event_handler, LV_EVENT_VALUE_CHANGED, ui);
    }

    // ========== 8. 注册时间校准确认按钮事件处理 ==========
    if (ui->SET_btn_2)
    {
        lv_obj_add_event_cb(ui->SET_btn_2, set_time_confirm_event_handler, LV_EVENT_CLICKED, ui);
    }

    // ========== 9. 注册网络校时按钮事件处理 ==========
    if (ui->SET_btn_3)
    {
        lv_obj_add_event_cb(ui->SET_btn_3, set_time_network_handler, LV_EVENT_CLICKED, ui);
    }
}

/**
 * PWM_k屏幕初始化函数
 * 注册slider_1滑块事件处理，将角度值映射到label_6
 */
void custom_PWM_k_init(lv_ui *ui)
{
    if (!ui->PWM_k)
        return;

    // 注册slider_1滑块事件处理（舵机角度控制）
    if (ui->PWM_k_slider_1)
    {
        lv_obj_add_event_cb(ui->PWM_k_slider_1, PWM_k_slider_1_event_handler, LV_EVENT_VALUE_CHANGED, ui);
        // 初始化角度值到全局变量
        g_pwm_servo_data.angle = lv_slider_get_value(ui->PWM_k_slider_1);
    }
}

/**
 * 机械臂滑动条事件处理函数
 * 当滑块值改变时触发，更新对应标签显示关节角度
 */
void mechanical_arm_slider_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_VALUE_CHANGED)
    {
        lv_ui *ui = lv_event_get_user_data(e);
        lv_obj_t *target = lv_event_get_target(e);

        char buf[8];

        // 判断是哪个滑块触发的事件，更新对应的标签和全局变量
        if (target == ui->mechanical_arm_slider_1)
        {
            int32_t value = lv_slider_get_value(ui->mechanical_arm_slider_1);
            lv_snprintf(buf, sizeof(buf), "%d", (int)value);
            lv_label_set_text(ui->mechanical_arm_label_1, buf);
            g_mechanical_arm_data.joint1 = (uint16_t)value;
        }
        else if (target == ui->mechanical_arm_slider_2)
        {
            int32_t value = lv_slider_get_value(ui->mechanical_arm_slider_2);
            lv_snprintf(buf, sizeof(buf), "%d", (int)value);
            lv_label_set_text(ui->mechanical_arm_label_2, buf);
            g_mechanical_arm_data.joint2 = (uint16_t)value;
        }
        else if (target == ui->mechanical_arm_slider_3)
        {
            int32_t value = lv_slider_get_value(ui->mechanical_arm_slider_3);
            lv_snprintf(buf, sizeof(buf), "%d", (int)value);
            lv_label_set_text(ui->mechanical_arm_label_3, buf);
            g_mechanical_arm_data.joint3 = (uint16_t)value;
        }
        else if (target == ui->mechanical_arm_slider_4)
        {
            int32_t value = lv_slider_get_value(ui->mechanical_arm_slider_4);
            lv_snprintf(buf, sizeof(buf), "%d", (int)value);
            lv_label_set_text(ui->mechanical_arm_label_4, buf);
            g_mechanical_arm_data.joint4 = (uint16_t)value;
        }
        else if (target == ui->mechanical_arm_slider_5)
        {
            int32_t value = lv_slider_get_value(ui->mechanical_arm_slider_5);
            lv_snprintf(buf, sizeof(buf), "%d", (int)value);
            lv_label_set_text(ui->mechanical_arm_label_5, buf);
            g_mechanical_arm_data.joint5 = (uint16_t)value;
        }

        // ====== 通过ESP-NOW发送关节角度到子设备 ======
#if TARGET_MCU
        // 发送每个舵机的单独角度命令
        uint16_t angles[5] = {
            g_mechanical_arm_data.joint1,
            g_mechanical_arm_data.joint2,
            g_mechanical_arm_data.joint3,
            g_mechanical_arm_data.joint4,
            g_mechanical_arm_data.joint5
        };

        // 构造命令数据: servo_id(1字节) + angle_proto(2字节)
        uint8_t cmd_data[3];

        for (int i = 0; i < 5; i++)
        {
            cmd_data[0] = i + 1;  // servo_id: 1-5
            cmd_data[1] = (angles[i] >> 8) & 0xFF;
            cmd_data[2] = angles[i] & 0xFF;

            // 构造协议帧
            now_protocol_frame_t frame;
            esp_err_t ret = now_protocol_build_frame(&frame,
                                                     NOW_DEV_TYPE_ARM,
                                                     ARM_CMD_MOVE_JOINT,
                                                     NOW_DIR_REQ,
                                                     false,
                                                     cmd_data,
                                                     3);
            if (ret == ESP_OK)
            {
                now_send_frame(s_arm_mac, &frame);
            }
        }
#endif
        // ====== ESP-NOW发送完成 ======
    }
}

/**
 * 机械臂屏幕初始化函数
 * 注册5个滑块事件处理，将角度值映射到对应标签
 */
void custom_mechanical_arm_init(lv_ui *ui)
{
    if (!ui->mechanical_arm)
        return;

#if TARGET_MCU
    // 保存LED对象指针，供心跳任务使用
    s_mechanical_arm_led = ui->mechanical_arm_led_1;

    // 初始化LED为红色 (离线状态)
    if (s_mechanical_arm_led != NULL)
    {
        lv_led_set_color(s_mechanical_arm_led, lv_color_hex(0xFF0000));
    }
#endif

    // 注册5个滑块事件处理（关节角度控制）
    if (ui->mechanical_arm_slider_1)
    {
        lv_obj_add_event_cb(ui->mechanical_arm_slider_1, mechanical_arm_slider_event_handler, LV_EVENT_VALUE_CHANGED, ui);
        // 初始化角度值到标签和全局变量
        int32_t value = lv_slider_get_value(ui->mechanical_arm_slider_1);
        char buf[8];
        lv_snprintf(buf, sizeof(buf), "%d", (int)value);
        lv_label_set_text(ui->mechanical_arm_label_1, buf);
        g_mechanical_arm_data.joint1 = (uint16_t)value;
    }

    if (ui->mechanical_arm_slider_2)
    {
        lv_obj_add_event_cb(ui->mechanical_arm_slider_2, mechanical_arm_slider_event_handler, LV_EVENT_VALUE_CHANGED, ui);
        int32_t value = lv_slider_get_value(ui->mechanical_arm_slider_2);
        char buf[8];
        lv_snprintf(buf, sizeof(buf), "%d", (int)value);
        lv_label_set_text(ui->mechanical_arm_label_2, buf);
        g_mechanical_arm_data.joint2 = (uint16_t)value;
    }

    if (ui->mechanical_arm_slider_3)
    {
        lv_obj_add_event_cb(ui->mechanical_arm_slider_3, mechanical_arm_slider_event_handler, LV_EVENT_VALUE_CHANGED, ui);
        int32_t value = lv_slider_get_value(ui->mechanical_arm_slider_3);
        char buf[8];
        lv_snprintf(buf, sizeof(buf), "%d", (int)value);
        lv_label_set_text(ui->mechanical_arm_label_3, buf);
        g_mechanical_arm_data.joint3 = (uint16_t)value;
    }

    if (ui->mechanical_arm_slider_4)
    {
        lv_obj_add_event_cb(ui->mechanical_arm_slider_4, mechanical_arm_slider_event_handler, LV_EVENT_VALUE_CHANGED, ui);
        int32_t value = lv_slider_get_value(ui->mechanical_arm_slider_4);
        char buf[8];
        lv_snprintf(buf, sizeof(buf), "%d", (int)value);
        lv_label_set_text(ui->mechanical_arm_label_4, buf);
        g_mechanical_arm_data.joint4 = (uint16_t)value;
    }

    if (ui->mechanical_arm_slider_5)
    {
        lv_obj_add_event_cb(ui->mechanical_arm_slider_5, mechanical_arm_slider_event_handler, LV_EVENT_VALUE_CHANGED, ui);
        int32_t value = lv_slider_get_value(ui->mechanical_arm_slider_5);
        char buf[8];
        lv_snprintf(buf, sizeof(buf), "%d", (int)value);
        lv_label_set_text(ui->mechanical_arm_label_5, buf);
        g_mechanical_arm_data.joint5 = (uint16_t)value;
    }
}

/**
 * 设置机械臂LED状态
 * @param online true=在线(绿色), false=离线(红色)
 */
void mechanical_arm_set_led_state(bool online)
{
#if TARGET_MCU
    g_arm_online_status = online;

    if (s_mechanical_arm_led != NULL && lv_obj_is_valid(s_mechanical_arm_led))
    {
        if (online)
        {
            // 在线 - 绿色
            lv_led_set_color(s_mechanical_arm_led, lv_color_hex(0x00FF00));
        }
        else
        {
            // 离线 - 红色
            lv_led_set_color(s_mechanical_arm_led, lv_color_hex(0xFF0000));
        }
    }
#endif
}

/**
 * 自定义初始化函数
 * 在GUI初始化时调用，创建定时器来检测ws2812b屏幕何时创建
 */
void custom_init(lv_ui *ui)
{
    // printf("[CUSTOM] custom_init: START\n");

    /* 创建定时器，每100ms检查一次ws2812b屏幕是否已创建 */
    ws2812b_check_timer = lv_timer_create(ws2812b_check_timer_cb, 100, ui);

    /* 创建定时器，每100ms检查一次SET屏幕是否已创建 */
    set_check_timer = lv_timer_create(set_check_timer_cb, 100, ui);

    /* 创建定时器，每100ms检查一次PWM_k屏幕是否已创建 */
    PWM_k_check_timer = lv_timer_create(PWM_k_check_timer_cb, 100, ui);

    /* 创建定时器，每100ms检查一次机械臂屏幕是否已创建 */
    mechanical_arm_check_timer = lv_timer_create(mechanical_arm_check_timer_cb, 100, ui);

    /* 创建定时器，每100ms检查一次遥控小车屏幕是否已创建 */
    remote_control_car_check_timer = lv_timer_create(remote_control_car_check_timer_cb, 100, ui);

#if ENABLE_INFINITE_LOOP
    /* 创建定时器，检查Infinite_loop页面是否已创建 */
    infinite_loop_check_timer = lv_timer_create(infinite_loop_check_timer_cb, 100, ui);
#endif
    // 电压显示会在Infinite_loop页面初始化时启动，不在此处调用
    // printf("[CUSTOM] custom_init: END\n");
}

#if ENABLE_INFINITE_LOOP
/**
 * Infinite_loop页面初始化函数
 * 使用lv_scroll_bar组件实现真正的无限循环滚动
 */
void custom_infinite_loop_init(lv_ui *ui)
{
    if (!ui->Infinite_loop_cont_loop)
        return;

    // 初始化电压显示（在Infinite_loop页面创建后）
    if (!voltage_display_initialized)
    {
        voltage_display_init();
        voltage_display_initialized = true;
    }

    // 准备页面数组
    lv_obj_t *pages[5] = {
        ui->Infinite_loop_page_1,
        ui->Infinite_loop_page_2,
        ui->Infinite_loop_page_3,
        ui->Infinite_loop_page_4,
        ui->Infinite_loop_page_5};

    // 配置滚动条参数
    g_scroll_bar.child_nums = 5;
    g_scroll_bar.spacing = 200;                // 页面间距(中心到中心的距离)
    g_scroll_bar.selected = 2;                 // 默认选中中间(第3个)
    g_scroll_bar.direction = 0;                // 水平滚动
    g_scroll_bar.onesnap = 0;                  // 关闭单步滚动,更流畅
    g_scroll_bar.optimized = 0;                // 关闭优化模式
    g_scroll_bar.opacity_enable = 1;           // 启用透明度效果
    g_scroll_bar.opacity_selected = 255;       // 选中项 100% 不透明
    g_scroll_bar.opacity_unselected = 128;     // 未选中项 50% 透明
    g_scroll_bar.scale_min = 1.0f;             // 禁用缩放,保持100%大小
    g_scroll_bar.scale_max = 1.0f;             // 禁用缩放,保持100%大小
    g_scroll_bar.item_size.width = 200;        // 页面宽度
    g_scroll_bar.item_size.height = 320;       // 页面高度
    g_scroll_bar.item_childs_create_cb = NULL; // 不使用创建回调
    g_scroll_bar.item_childs_scale_cb = NULL;  // 不使用缩放回调

    // 使用已有页面创建滚动条
    scroll_bar_create_from_existing(
        ui->Infinite_loop_cont_loop,
        &g_scroll_bar,
        pages,
        5);

    infinite_loop_initialized = true;
}

/**
 * 定时器回调函数 - 检测Infinite_loop页面是否已创建
 */
static void infinite_loop_check_timer_cb(lv_timer_t *timer)
{
    lv_ui *ui = (lv_ui *)timer->user_data;
    if (!infinite_loop_initialized && ui->Infinite_loop_cont_loop != NULL)
    {
        custom_infinite_loop_init(ui);
    lv_timer_del(timer);
    infinite_loop_check_timer = NULL;
    }
}

/**
 * 更新电压显示标签
 * @param voltage 电压值 (V)
 */
void voltage_display_update(float voltage)
{
    extern lv_ui guider_ui;

    // 格式化电压值为字符串，保留2位小数
    char buf[32];
    snprintf(buf, sizeof(buf), "%.2f", voltage);

    // ESP_LOGI("VOLTAGE", "Updating display: %.2fV, buf: %s", voltage, buf);

    // 更新 label_2 的文本
    if (lv_obj_is_valid(guider_ui.Infinite_loop_label_2))
    {
        lv_label_set_text(guider_ui.Infinite_loop_label_2, buf);
    }
}

/**
 * 电压更新定时器回调函数
 * 每3秒执行一次，读取电压并更新显示
 */
static void voltage_update_timer_cb(lv_timer_t *timer)
{
    // ESP_LOGI("VOLTAGE", "Timer triggered, g_battery_voltage = %.4f", g_battery_voltage);

    // 只有电压值有效时才更新显示（大于0）
    if (g_battery_voltage > 0.01f)
    {
        voltage_display_update(g_battery_voltage);
    }
}

/**
 * 初始化电压显示更新
 * 创建定时器，每3秒更新一次电压显示
 */
void voltage_display_init(void)
{
    voltage_update_timer = lv_timer_create(voltage_update_timer_cb, 3000, NULL);
}
#endif
