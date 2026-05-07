/*
* Copyright 2026 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#include "lvgl.h"
#include <stdio.h>
#include "gui_guider.h"
#include "events_init.h"
#include "widgets_init.h"
#include "custom.h"



void setup_scr_remote_control_car(lv_ui *ui)
{
    //Write codes remote_control_car
    ui->remote_control_car = lv_obj_create(NULL);
    lv_obj_set_size(ui->remote_control_car, 480, 320);
    lv_obj_set_scrollbar_mode(ui->remote_control_car, LV_SCROLLBAR_MODE_OFF);

    //Write style for remote_control_car, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->remote_control_car, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->remote_control_car, lv_color_hex(0x453434), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->remote_control_car, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes remote_control_car_slider_1
    ui->remote_control_car_slider_1 = lv_slider_create(ui->remote_control_car);
    lv_slider_set_range(ui->remote_control_car_slider_1, 0, 700);
    lv_slider_set_mode(ui->remote_control_car_slider_1, LV_SLIDER_MODE_NORMAL);
    lv_slider_set_value(ui->remote_control_car_slider_1, 350, LV_ANIM_OFF);
    lv_obj_set_pos(ui->remote_control_car_slider_1, 80, 46);
    lv_obj_set_size(ui->remote_control_car_slider_1, 28, 245);

    //Write style for remote_control_car_slider_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->remote_control_car_slider_1, 60, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->remote_control_car_slider_1, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->remote_control_car_slider_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->remote_control_car_slider_1, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui->remote_control_car_slider_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->remote_control_car_slider_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for remote_control_car_slider_1, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->remote_control_car_slider_1, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->remote_control_car_slider_1, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->remote_control_car_slider_1, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->remote_control_car_slider_1, 8, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for remote_control_car_slider_1, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->remote_control_car_slider_1, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->remote_control_car_slider_1, lv_color_hex(0x2195f6), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->remote_control_car_slider_1, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->remote_control_car_slider_1, 8, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes remote_control_car_sw_1
    ui->remote_control_car_sw_1 = lv_switch_create(ui->remote_control_car);
    lv_obj_set_pos(ui->remote_control_car_sw_1, 131, 36);
    lv_obj_set_size(ui->remote_control_car_sw_1, 40, 20);

    //Write style for remote_control_car_sw_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->remote_control_car_sw_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->remote_control_car_sw_1, lv_color_hex(0xe6e2e6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->remote_control_car_sw_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->remote_control_car_sw_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->remote_control_car_sw_1, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->remote_control_car_sw_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for remote_control_car_sw_1, Part: LV_PART_INDICATOR, State: LV_STATE_CHECKED.
    lv_obj_set_style_bg_opa(ui->remote_control_car_sw_1, 255, LV_PART_INDICATOR|LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui->remote_control_car_sw_1, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_CHECKED);
    lv_obj_set_style_bg_grad_dir(ui->remote_control_car_sw_1, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_CHECKED);
    lv_obj_set_style_border_width(ui->remote_control_car_sw_1, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);

    //Write style for remote_control_car_sw_1, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->remote_control_car_sw_1, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->remote_control_car_sw_1, lv_color_hex(0xffffff), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->remote_control_car_sw_1, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->remote_control_car_sw_1, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->remote_control_car_sw_1, 10, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes remote_control_car_btn_1
    ui->remote_control_car_btn_1 = lv_btn_create(ui->remote_control_car);
    ui->remote_control_car_btn_1_label = lv_label_create(ui->remote_control_car_btn_1);
    lv_label_set_text(ui->remote_control_car_btn_1_label, "返回主页");
    lv_label_set_long_mode(ui->remote_control_car_btn_1_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->remote_control_car_btn_1_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->remote_control_car_btn_1, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->remote_control_car_btn_1_label, LV_PCT(100));
    lv_obj_set_pos(ui->remote_control_car_btn_1, 0, 0);
    lv_obj_set_size(ui->remote_control_car_btn_1, 100, 50);

    //Write style for remote_control_car_btn_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->remote_control_car_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->remote_control_car_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->remote_control_car_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->remote_control_car_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->remote_control_car_btn_1, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->remote_control_car_btn_1, &lv_font_FangZhengKaiTi_GBK_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->remote_control_car_btn_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->remote_control_car_btn_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes remote_control_car_slider_2
    ui->remote_control_car_slider_2 = lv_slider_create(ui->remote_control_car);
    lv_slider_set_range(ui->remote_control_car_slider_2, 0, 700);
    lv_slider_set_mode(ui->remote_control_car_slider_2, LV_SLIDER_MODE_NORMAL);
    lv_slider_set_value(ui->remote_control_car_slider_2, 350, LV_ANIM_OFF);
    lv_obj_set_pos(ui->remote_control_car_slider_2, 153, 152);
    lv_obj_set_size(ui->remote_control_car_slider_2, 262, 25);

    //Write style for remote_control_car_slider_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->remote_control_car_slider_2, 60, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->remote_control_car_slider_2, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->remote_control_car_slider_2, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->remote_control_car_slider_2, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui->remote_control_car_slider_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->remote_control_car_slider_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for remote_control_car_slider_2, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->remote_control_car_slider_2, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->remote_control_car_slider_2, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->remote_control_car_slider_2, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->remote_control_car_slider_2, 8, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for remote_control_car_slider_2, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->remote_control_car_slider_2, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->remote_control_car_slider_2, lv_color_hex(0x2195f6), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->remote_control_car_slider_2, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->remote_control_car_slider_2, 8, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes remote_control_car_label_1
    ui->remote_control_car_label_1 = lv_label_create(ui->remote_control_car);
    lv_label_set_text(ui->remote_control_car_label_1, "0");
    lv_label_set_long_mode(ui->remote_control_car_label_1, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->remote_control_car_label_1, 293, 61);
    lv_obj_set_size(ui->remote_control_car_label_1, 100, 32);

    //Write style for remote_control_car_label_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->remote_control_car_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->remote_control_car_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->remote_control_car_label_1, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->remote_control_car_label_1, &lv_font_FangZhengKaiTi_GBK_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->remote_control_car_label_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->remote_control_car_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->remote_control_car_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->remote_control_car_label_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->remote_control_car_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->remote_control_car_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->remote_control_car_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->remote_control_car_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->remote_control_car_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->remote_control_car_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes remote_control_car_label_2
    ui->remote_control_car_label_2 = lv_label_create(ui->remote_control_car);
    lv_label_set_text(ui->remote_control_car_label_2, "0");
    lv_label_set_long_mode(ui->remote_control_car_label_2, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->remote_control_car_label_2, 131, 205);
    lv_obj_set_size(ui->remote_control_car_label_2, 100, 32);

    //Write style for remote_control_car_label_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->remote_control_car_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->remote_control_car_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->remote_control_car_label_2, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->remote_control_car_label_2, &lv_font_FangZhengKaiTi_GBK_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->remote_control_car_label_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->remote_control_car_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->remote_control_car_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->remote_control_car_label_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->remote_control_car_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->remote_control_car_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->remote_control_car_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->remote_control_car_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->remote_control_car_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->remote_control_car_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of remote_control_car.


    //Update current screen layout.
    lv_obj_update_layout(ui->remote_control_car);

    //Init events for screen.
    events_init_remote_control_car(ui);
}
