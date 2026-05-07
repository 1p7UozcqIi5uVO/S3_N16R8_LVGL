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



void setup_scr_PWM_k(lv_ui *ui)
{
    //Write codes PWM_k
    ui->PWM_k = lv_obj_create(NULL);
    lv_obj_set_size(ui->PWM_k, 480, 320);
    lv_obj_set_scrollbar_mode(ui->PWM_k, LV_SCROLLBAR_MODE_OFF);

    //Write style for PWM_k, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->PWM_k, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->PWM_k, lv_color_hex(0x1d2d2d), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->PWM_k, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes PWM_k_label_1
    ui->PWM_k_label_1 = lv_label_create(ui->PWM_k);
    lv_label_set_text(ui->PWM_k_label_1, "频率       Hz");
    lv_label_set_long_mode(ui->PWM_k_label_1, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->PWM_k_label_1, 274, 32);
    lv_obj_set_size(ui->PWM_k_label_1, 157, 29);

    //Write style for PWM_k_label_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->PWM_k_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->PWM_k_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->PWM_k_label_1, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->PWM_k_label_1, &lv_font_FangZhengKaiTi_GBK_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->PWM_k_label_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->PWM_k_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->PWM_k_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->PWM_k_label_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->PWM_k_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->PWM_k_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->PWM_k_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->PWM_k_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->PWM_k_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->PWM_k_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes PWM_k_label_2
    ui->PWM_k_label_2 = lv_label_create(ui->PWM_k);
    lv_label_set_text(ui->PWM_k_label_2, "占空比        %");
    lv_label_set_long_mode(ui->PWM_k_label_2, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->PWM_k_label_2, 255, 70);
    lv_obj_set_size(ui->PWM_k_label_2, 197, 33);

    //Write style for PWM_k_label_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->PWM_k_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->PWM_k_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->PWM_k_label_2, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->PWM_k_label_2, &lv_font_FangZhengKaiTi_GBK_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->PWM_k_label_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->PWM_k_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->PWM_k_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->PWM_k_label_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->PWM_k_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->PWM_k_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->PWM_k_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->PWM_k_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->PWM_k_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->PWM_k_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes PWM_k_label_3
    ui->PWM_k_label_3 = lv_label_create(ui->PWM_k);
    lv_label_set_text(ui->PWM_k_label_3, "IO15");
    lv_label_set_long_mode(ui->PWM_k_label_3, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->PWM_k_label_3, 64, 83);
    lv_obj_set_size(ui->PWM_k_label_3, 100, 32);

    //Write style for PWM_k_label_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->PWM_k_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->PWM_k_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->PWM_k_label_3, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->PWM_k_label_3, &lv_font_montserratMedium_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->PWM_k_label_3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->PWM_k_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->PWM_k_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->PWM_k_label_3, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->PWM_k_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->PWM_k_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->PWM_k_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->PWM_k_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->PWM_k_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->PWM_k_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes PWM_k_label_4
    ui->PWM_k_label_4 = lv_label_create(ui->PWM_k);
    lv_label_set_text(ui->PWM_k_label_4, "角度");
    lv_label_set_long_mode(ui->PWM_k_label_4, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->PWM_k_label_4, 170, 190);
    lv_obj_set_size(ui->PWM_k_label_4, 100, 32);

    //Write style for PWM_k_label_4, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->PWM_k_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->PWM_k_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->PWM_k_label_4, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->PWM_k_label_4, &lv_font_FangZhengKaiTi_GBK_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->PWM_k_label_4, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->PWM_k_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->PWM_k_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->PWM_k_label_4, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->PWM_k_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->PWM_k_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->PWM_k_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->PWM_k_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->PWM_k_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->PWM_k_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes PWM_k_label_5
    ui->PWM_k_label_5 = lv_label_create(ui->PWM_k);
    lv_label_set_text(ui->PWM_k_label_5, "IO38");
    lv_label_set_long_mode(ui->PWM_k_label_5, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->PWM_k_label_5, 32, 218);
    lv_obj_set_size(ui->PWM_k_label_5, 100, 32);

    //Write style for PWM_k_label_5, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->PWM_k_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->PWM_k_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->PWM_k_label_5, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->PWM_k_label_5, &lv_font_montserratMedium_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->PWM_k_label_5, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->PWM_k_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->PWM_k_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->PWM_k_label_5, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->PWM_k_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->PWM_k_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->PWM_k_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->PWM_k_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->PWM_k_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->PWM_k_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes PWM_k_slider_1
    ui->PWM_k_slider_1 = lv_slider_create(ui->PWM_k);
    lv_slider_set_range(ui->PWM_k_slider_1, 0, 180);
    lv_slider_set_mode(ui->PWM_k_slider_1, LV_SLIDER_MODE_NORMAL);
    lv_slider_set_value(ui->PWM_k_slider_1, 0, LV_ANIM_OFF);
    lv_obj_set_pos(ui->PWM_k_slider_1, 190, 244);
    lv_obj_set_size(ui->PWM_k_slider_1, 209, 36);

    //Write style for PWM_k_slider_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->PWM_k_slider_1, 60, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->PWM_k_slider_1, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->PWM_k_slider_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->PWM_k_slider_1, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui->PWM_k_slider_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->PWM_k_slider_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for PWM_k_slider_1, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->PWM_k_slider_1, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->PWM_k_slider_1, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->PWM_k_slider_1, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->PWM_k_slider_1, 8, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for PWM_k_slider_1, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->PWM_k_slider_1, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->PWM_k_slider_1, lv_color_hex(0x2195f6), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->PWM_k_slider_1, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->PWM_k_slider_1, 8, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes PWM_k_slider_2
    ui->PWM_k_slider_2 = lv_slider_create(ui->PWM_k);
    lv_slider_set_range(ui->PWM_k_slider_2, 0, 100);
    lv_slider_set_mode(ui->PWM_k_slider_2, LV_SLIDER_MODE_NORMAL);
    lv_slider_set_value(ui->PWM_k_slider_2, 50, LV_ANIM_OFF);
    lv_obj_set_pos(ui->PWM_k_slider_2, 285, 123);
    lv_obj_set_size(ui->PWM_k_slider_2, 160, 12);

    //Write style for PWM_k_slider_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->PWM_k_slider_2, 60, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->PWM_k_slider_2, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->PWM_k_slider_2, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->PWM_k_slider_2, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui->PWM_k_slider_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->PWM_k_slider_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for PWM_k_slider_2, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->PWM_k_slider_2, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->PWM_k_slider_2, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->PWM_k_slider_2, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->PWM_k_slider_2, 8, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for PWM_k_slider_2, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->PWM_k_slider_2, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->PWM_k_slider_2, lv_color_hex(0x2195f6), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->PWM_k_slider_2, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->PWM_k_slider_2, 8, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes PWM_k_btn_1
    ui->PWM_k_btn_1 = lv_btn_create(ui->PWM_k);
    ui->PWM_k_btn_1_label = lv_label_create(ui->PWM_k_btn_1);
    lv_label_set_text(ui->PWM_k_btn_1_label, "返回主页");
    lv_label_set_long_mode(ui->PWM_k_btn_1_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->PWM_k_btn_1_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->PWM_k_btn_1, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->PWM_k_btn_1_label, LV_PCT(100));
    lv_obj_set_pos(ui->PWM_k_btn_1, 0, 0);
    lv_obj_set_size(ui->PWM_k_btn_1, 100, 50);

    //Write style for PWM_k_btn_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->PWM_k_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->PWM_k_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->PWM_k_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->PWM_k_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->PWM_k_btn_1, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->PWM_k_btn_1, &lv_font_FangZhengKaiTi_GBK_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->PWM_k_btn_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->PWM_k_btn_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes PWM_k_label_6
    ui->PWM_k_label_6 = lv_label_create(ui->PWM_k);
    lv_label_set_text(ui->PWM_k_label_6, "0");
    lv_label_set_long_mode(ui->PWM_k_label_6, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->PWM_k_label_6, 267, 190);
    lv_obj_set_size(ui->PWM_k_label_6, 100, 32);

    //Write style for PWM_k_label_6, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->PWM_k_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->PWM_k_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->PWM_k_label_6, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->PWM_k_label_6, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->PWM_k_label_6, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->PWM_k_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->PWM_k_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->PWM_k_label_6, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->PWM_k_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->PWM_k_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->PWM_k_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->PWM_k_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->PWM_k_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->PWM_k_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of PWM_k.


    //Update current screen layout.
    lv_obj_update_layout(ui->PWM_k);

    //Init events for screen.
    events_init_PWM_k(ui);
}
