/*
* Copyright 2026 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#ifndef GUI_GUIDER_H
#define GUI_GUIDER_H
#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"

typedef struct
{
  
	lv_obj_t *Infinite_loop;
	bool Infinite_loop_del;
	lv_obj_t *Infinite_loop_cont_loop;
	lv_obj_t *Infinite_loop_page_5;
	lv_obj_t *Infinite_loop_imgbtn_5;
	lv_obj_t *Infinite_loop_imgbtn_5_label;
	lv_obj_t *Infinite_loop_page_4;
	lv_obj_t *Infinite_loop_imgbtn_4;
	lv_obj_t *Infinite_loop_imgbtn_4_label;
	lv_obj_t *Infinite_loop_page_3;
	lv_obj_t *Infinite_loop_imgbtn_3;
	lv_obj_t *Infinite_loop_imgbtn_3_label;
	lv_obj_t *Infinite_loop_page_2;
	lv_obj_t *Infinite_loop_imgbtn_2;
	lv_obj_t *Infinite_loop_imgbtn_2_label;
	lv_obj_t *Infinite_loop_page_1;
	lv_obj_t *Infinite_loop_imgbtn_1;
	lv_obj_t *Infinite_loop_imgbtn_1_label;
	lv_obj_t *Infinite_loop_digital_clock_1;
	lv_obj_t *Infinite_loop_label_1;
	lv_obj_t *Infinite_loop_label_2;
	lv_obj_t *ws2812b;
	bool ws2812b_del;
	lv_obj_t *ws2812b_label_1;
	lv_obj_t *ws2812b_tabview_1;
	lv_obj_t *ws2812b_tabview_1_tab_1;
	lv_obj_t *ws2812b_tabview_1_tab_2;
	lv_obj_t *ws2812b_label_B;
	lv_obj_t *ws2812b_label_G;
	lv_obj_t *ws2812b_slider_R;
	lv_obj_t *ws2812b_slider_G;
	lv_obj_t *ws2812b_slider_B;
	lv_obj_t *ws2812b_ws2812_led;
	lv_obj_t *ws2812b_label_R;
	lv_obj_t *ws2812b_label_4;
	lv_obj_t *ws2812b_label_5;
	lv_obj_t *ws2812b_ddlist_1;
	lv_obj_t *ws2812b_slider_Num;
	lv_obj_t *ws2812b_slider_time;
	lv_obj_t *ws2812b_label_2;
	lv_obj_t *ws2812b_label_3;
	lv_obj_t *ws2812b_time_ms;
	lv_obj_t *ws2812b_label_number;
	lv_obj_t *ws2812b_sw_1;
	lv_obj_t *ws2812b_btn_1;
	lv_obj_t *ws2812b_btn_1_label;
	lv_obj_t *SET;
	bool SET_del;
	lv_obj_t *SET_menu_1;
	lv_obj_t *SET_menu_1_sidebar_page;
	lv_obj_t *SET_menu_1_subpage_1;
	lv_obj_t *SET_menu_1_cont_1;
	lv_obj_t *SET_menu_1_label_1;
	lv_obj_t *SET_menu_1_subpage_2;
	lv_obj_t *SET_menu_1_cont_2;
	lv_obj_t *SET_menu_1_label_2;
	lv_obj_t *SET_menu_1_subpage_3;
	lv_obj_t *SET_menu_1_cont_3;
	lv_obj_t *SET_menu_1_label_3;
	lv_obj_t *SET_menu_1_subpage_4;
	lv_obj_t *SET_menu_1_cont_4;
	lv_obj_t *SET_menu_1_label_4;
	lv_obj_t *SET_menu_1_subpage_5;
	lv_obj_t *SET_menu_1_cont_5;
	lv_obj_t *SET_menu_1_label_5;
	lv_obj_t *SET_menu_1_subpage_6;
	lv_obj_t *SET_menu_1_cont_6;
	lv_obj_t *SET_menu_1_label_6;
	lv_obj_t *SET_menu_1_subpage_7;
	lv_obj_t *SET_menu_1_cont_7;
	lv_obj_t *SET_menu_1_label_7;
	lv_obj_t *SET_cont_1;
	lv_obj_t *SET_label_2;
	lv_obj_t *SET_slider_1;
	lv_obj_t *SET_label_1;
	lv_obj_t *SET_buzzer;
	lv_obj_t *SET_vibration;
	lv_obj_t *SET_label_6;
	lv_obj_t *SET_label_7;
	lv_obj_t *SET_cont_2;
	lv_obj_t *SET_label_4;
	lv_obj_t *SET_cont_3;
	lv_obj_t *SET_btn_2;
	lv_obj_t *SET_btn_2_label;
	lv_obj_t *SET_digital_clock_1;
	lv_obj_t *SET_btn_3;
	lv_obj_t *SET_btn_3_label;
	lv_obj_t *SET_roller_1;
	lv_obj_t *SET_roller_2;
	lv_obj_t *SET_back;
	lv_obj_t *SET_back_label;
	lv_obj_t *SET_txt;
	lv_obj_t *mechanical_arm;
	bool mechanical_arm_del;
	lv_obj_t *mechanical_arm_cont_1;
	lv_obj_t *mechanical_arm_slider_1;
	lv_obj_t *mechanical_arm_label_1;
	lv_obj_t *mechanical_arm_slider_2;
	lv_obj_t *mechanical_arm_label_2;
	lv_obj_t *mechanical_arm_slider_3;
	lv_obj_t *mechanical_arm_label_3;
	lv_obj_t *mechanical_arm_slider_4;
	lv_obj_t *mechanical_arm_label_4;
	lv_obj_t *mechanical_arm_slider_5;
	lv_obj_t *mechanical_arm_label_5;
	lv_obj_t *mechanical_arm_btn_1;
	lv_obj_t *mechanical_arm_btn_1_label;
	lv_obj_t *mechanical_arm_led_1;
	lv_obj_t *PWM_k;
	bool PWM_k_del;
	lv_obj_t *PWM_k_label_1;
	lv_obj_t *PWM_k_label_2;
	lv_obj_t *PWM_k_label_3;
	lv_obj_t *PWM_k_label_4;
	lv_obj_t *PWM_k_label_5;
	lv_obj_t *PWM_k_slider_1;
	lv_obj_t *PWM_k_slider_2;
	lv_obj_t *PWM_k_btn_1;
	lv_obj_t *PWM_k_btn_1_label;
	lv_obj_t *PWM_k_label_6;
	lv_obj_t *remote_control_car;
	bool remote_control_car_del;
	lv_obj_t *remote_control_car_slider_1;
	lv_obj_t *remote_control_car_sw_1;
	lv_obj_t *remote_control_car_btn_1;
	lv_obj_t *remote_control_car_btn_1_label;
	lv_obj_t *remote_control_car_slider_2;
	lv_obj_t *remote_control_car_label_1;
	lv_obj_t *remote_control_car_label_2;
}lv_ui;

typedef void (*ui_setup_scr_t)(lv_ui * ui);

void ui_init_style(lv_style_t * style);

void ui_load_scr_animation(lv_ui *ui, lv_obj_t ** new_scr, bool new_scr_del, bool * old_scr_del, ui_setup_scr_t setup_scr,
                           lv_scr_load_anim_t anim_type, uint32_t time, uint32_t delay, bool is_clean, bool auto_del);

void ui_animation(void * var, int32_t duration, int32_t delay, int32_t start_value, int32_t end_value, lv_anim_path_cb_t path_cb,
                       uint16_t repeat_cnt, uint32_t repeat_delay, uint32_t playback_time, uint32_t playback_delay,
                       lv_anim_exec_xcb_t exec_cb, lv_anim_start_cb_t start_cb, lv_anim_ready_cb_t ready_cb, lv_anim_deleted_cb_t deleted_cb);


void init_scr_del_flag(lv_ui *ui);

void setup_ui(lv_ui *ui);

void init_keyboard(lv_ui *ui);

extern lv_ui guider_ui;


void setup_scr_Infinite_loop(lv_ui *ui);
void setup_scr_ws2812b(lv_ui *ui);
void setup_scr_SET(lv_ui *ui);
void setup_scr_mechanical_arm(lv_ui *ui);
void setup_scr_PWM_k(lv_ui *ui);
void setup_scr_remote_control_car(lv_ui *ui);
LV_IMG_DECLARE(_22_alpha_150x150);
LV_IMG_DECLARE(_2812_alpha_150x150);
LV_IMG_DECLARE(_2812b_alpha_150x150);
LV_IMG_DECLARE(_set_alpha_150x150);
LV_IMG_DECLARE(_pwm_alpha_150x150);
LV_IMG_DECLARE(_g_alpha_150x150);

LV_FONT_DECLARE(lv_font_montserratMedium_12)
LV_FONT_DECLARE(lv_font_montserratMedium_20)
LV_FONT_DECLARE(lv_font_FangZhengKaiTi_GBK_18)
LV_FONT_DECLARE(lv_font_montserratMedium_18)
LV_FONT_DECLARE(lv_font_FangZhengKaiTi_GBK_20)
LV_FONT_DECLARE(lv_font_montserratMedium_16)
LV_FONT_DECLARE(lv_font_FangZhengKaiTi_GBK_30)
LV_FONT_DECLARE(lv_font_montserratMedium_30)


#ifdef __cplusplus
}
#endif
#endif
