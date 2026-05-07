/*
 * Copyright 2023 NXP
 * NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
 * accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
 * activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
 * comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
 * terms, then you may not retain, install, activate or otherwise use the software.
 */

#ifndef __CUSTOM_H_
#define __CUSTOM_H_
#ifdef __cplusplus
extern "C"
{
#endif

#include "gui_guider.h"

/* 编译环境控制宏 */
/* 定义 TARGET_MCU 为 1 表示单片机环境（启用硬件相关功能） */
/* 定义 TARGET_MCU 为 0 表示模拟器环境（禁用硬件相关功能） */
#ifndef TARGET_MCU
#define TARGET_MCU 1 // 默认单片机环境
#endif

/* 无限循环功能开关 - 设为1启用，设为0关闭 */
#define ENABLE_INFINITE_LOOP 1

    /* WS2812B 数据类型定义 */
    typedef struct
    {
        uint8_t r, g, b; /* RGB值 0-255 */
    } ws2812b_single_t;

    typedef struct
    {
        uint8_t effect_id;  /* 光效ID: 0=呼吸灯, 1=幻彩流转, 2=脉冲 */
        uint16_t time_ms;   /* 时间间隔 0-999ms */
        uint8_t count;      /* 循环次数 0-100 */
        bool effect_enable; /* 光效使能状态: true=开启, false=关闭 */
    } ws2812b_effect_t;

    typedef struct
    {
        ws2812b_single_t single;
        ws2812b_effect_t effect;
        uint8_t active_tab; /* 当前激活的选项卡: 0=单色调光, 1=光效选择 */
        uint16_t led_count; /* 灯珠数量 1-999 */
    } ws2812b_data_t;

    /* PWM舵机数据类型定义 */
    typedef struct
    {
        uint16_t angle;     /* 舵机角度 0-180度 */
        uint8_t duty_cycle; /* 占空比 0-100% */
    } pwm_servo_data_t;

    /* 机械臂数据类型定义 */
    typedef struct
    {
        uint16_t joint1; /* 关节1角度 0-180度 */
        uint16_t joint2; /* 关节2角度 0-180度 */
        uint16_t joint3; /* 关节3角度 0-180度 */
        uint16_t joint4; /* 关节4角度 0-180度 */
        uint16_t joint5; /* 关节5角度 0-180度 */
    } mechanical_arm_data_t;

    /* 遥控小车数据类型定义 */
    typedef struct
    {
        int16_t throttle;    /* 油门值: -100~100, 死区为0 */
        int16_t steering;    /* 方向值: -100~100, 死区为0 */
        bool remote_enabled; /* 遥控使能状态 */
    } remote_control_car_data_t;

    /* 回调函数类型 - 数据变化时调用，MCU从全局变量读取 */
    typedef void (*ws2812b_data_changed_cb_t)(void);

    /* 回调函数类型 - LED初始化时调用，MCU接收灯珠数量 */
    typedef void (*ws2812b_led_init_cb_t)(uint16_t led_count);

    /* PWM舵机数据变化回调函数类型 */
    typedef void (*pwm_servo_changed_cb_t)(void);

    /* 全局变量，MCU直接读取 */
    extern ws2812b_data_t g_ws2812b_data;
    extern pwm_servo_data_t g_pwm_servo_data;
    extern mechanical_arm_data_t g_mechanical_arm_data;
    extern remote_control_car_data_t g_remote_control_car_data;
    extern float g_battery_voltage; // 电池电压全局变量

    /* 注册回调函数 */
    void ws2812b_register_data_changed_cb(ws2812b_data_changed_cb_t cb);
    void ws2812b_register_led_init_cb(ws2812b_led_init_cb_t cb);
    void pwm_register_servo_changed_cb(pwm_servo_changed_cb_t cb);

    void custom_init(lv_ui *ui);

    void custom_ws2812b_init(lv_ui *ui);
    void custom_set_init(lv_ui *ui);
    void custom_PWM_k_init(lv_ui *ui);
    void custom_mechanical_arm_init(lv_ui *ui);
    void custom_remote_control_car_init(lv_ui *ui);
    void ws2812b_slider_event_handler(lv_event_t *e);
    void ws2812b_slider_time_event_handler(lv_event_t *e);
    void ws2812b_ddlist_event_handler(lv_event_t *e);
    void ws2812b_sw_1_event_handler(lv_event_t *e);
    void ws2812b_tabview_event_handler(lv_event_t *e);
    void PWM_k_slider_1_event_handler(lv_event_t *e);
    void mechanical_arm_slider_event_handler(lv_event_t *e);
    void remote_control_car_slider_event_handler(lv_event_t *e);
    void set_slider_event_handler(lv_event_t *e);
    void set_time_confirm_event_handler(lv_event_t *e);
    void set_time_network_handler(lv_event_t *e);
#if ENABLE_INFINITE_LOOP
    void custom_infinite_loop_init(lv_ui *ui);
#endif
    void voltage_display_init(void);
    void voltage_display_update(float voltage);

    /* 机械臂在线状态 - 供外部任务访问 */
    extern volatile bool g_arm_online_status;

    /* 设置机械臂LED状态 (在线=绿色, 离线=红色) */
    void mechanical_arm_set_led_state(bool online);

#ifdef __cplusplus
}
#endif
#endif /* EVENT_CB_H_ */
