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



void setup_scr_mechanical_arm(lv_ui *ui)
{
    //Write codes mechanical_arm
    ui->mechanical_arm = lv_obj_create(NULL);
    lv_obj_set_size(ui->mechanical_arm, 480, 320);
    lv_obj_set_scrollbar_mode(ui->mechanical_arm, LV_SCROLLBAR_MODE_OFF);

    //Write style for mechanical_arm, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->mechanical_arm, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->mechanical_arm, lv_color_hex(0xb32e2e), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->mechanical_arm, LV_GRAD_DIR_VER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_color(ui->mechanical_arm, lv_color_hex(0x50bb2e), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_main_stop(ui->mechanical_arm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_stop(ui->mechanical_arm, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes mechanical_arm_cont_1
    ui->mechanical_arm_cont_1 = lv_obj_create(ui->mechanical_arm);
    lv_obj_set_pos(ui->mechanical_arm_cont_1, 0, 0);
    lv_obj_set_size(ui->mechanical_arm_cont_1, 480, 320);
    lv_obj_set_scrollbar_mode(ui->mechanical_arm_cont_1, LV_SCROLLBAR_MODE_OFF);

    //Write style for mechanical_arm_cont_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->mechanical_arm_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->mechanical_arm_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->mechanical_arm_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->mechanical_arm_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->mechanical_arm_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->mechanical_arm_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->mechanical_arm_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->mechanical_arm_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes mechanical_arm_slider_1
    ui->mechanical_arm_slider_1 = lv_slider_create(ui->mechanical_arm_cont_1);
    lv_slider_set_range(ui->mechanical_arm_slider_1, 0, 180);
    lv_slider_set_mode(ui->mechanical_arm_slider_1, LV_SLIDER_MODE_NORMAL);
    lv_slider_set_value(ui->mechanical_arm_slider_1, 90, LV_ANIM_OFF);
    lv_obj_set_pos(ui->mechanical_arm_slider_1, 80, 271);
    lv_obj_set_size(ui->mechanical_arm_slider_1, 320, 20);

    //Write style for mechanical_arm_slider_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->mechanical_arm_slider_1, 60, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->mechanical_arm_slider_1, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->mechanical_arm_slider_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->mechanical_arm_slider_1, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui->mechanical_arm_slider_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->mechanical_arm_slider_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for mechanical_arm_slider_1, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->mechanical_arm_slider_1, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->mechanical_arm_slider_1, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->mechanical_arm_slider_1, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->mechanical_arm_slider_1, 8, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for mechanical_arm_slider_1, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->mechanical_arm_slider_1, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->mechanical_arm_slider_1, lv_color_hex(0x2195f6), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->mechanical_arm_slider_1, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->mechanical_arm_slider_1, 8, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes mechanical_arm_label_1
    ui->mechanical_arm_label_1 = lv_label_create(ui->mechanical_arm_cont_1);
    lv_label_set_text(ui->mechanical_arm_label_1, "180");
    lv_label_set_long_mode(ui->mechanical_arm_label_1, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->mechanical_arm_label_1, 22, 273);
    lv_obj_set_size(ui->mechanical_arm_label_1, 52, 15);

    //Write style for mechanical_arm_label_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->mechanical_arm_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->mechanical_arm_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->mechanical_arm_label_1, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->mechanical_arm_label_1, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->mechanical_arm_label_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->mechanical_arm_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->mechanical_arm_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->mechanical_arm_label_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->mechanical_arm_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->mechanical_arm_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->mechanical_arm_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->mechanical_arm_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->mechanical_arm_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->mechanical_arm_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes mechanical_arm_slider_2
    ui->mechanical_arm_slider_2 = lv_slider_create(ui->mechanical_arm_cont_1);
    lv_slider_set_range(ui->mechanical_arm_slider_2, 0, 180);
    lv_slider_set_mode(ui->mechanical_arm_slider_2, LV_SLIDER_MODE_NORMAL);
    lv_slider_set_value(ui->mechanical_arm_slider_2, 90, LV_ANIM_OFF);
    lv_obj_set_pos(ui->mechanical_arm_slider_2, 80, 69);
    lv_obj_set_size(ui->mechanical_arm_slider_2, 320, 20);

    //Write style for mechanical_arm_slider_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->mechanical_arm_slider_2, 60, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->mechanical_arm_slider_2, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->mechanical_arm_slider_2, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->mechanical_arm_slider_2, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui->mechanical_arm_slider_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->mechanical_arm_slider_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for mechanical_arm_slider_2, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->mechanical_arm_slider_2, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->mechanical_arm_slider_2, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->mechanical_arm_slider_2, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->mechanical_arm_slider_2, 8, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for mechanical_arm_slider_2, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->mechanical_arm_slider_2, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->mechanical_arm_slider_2, lv_color_hex(0x2195f6), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->mechanical_arm_slider_2, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->mechanical_arm_slider_2, 8, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes mechanical_arm_label_2
    ui->mechanical_arm_label_2 = lv_label_create(ui->mechanical_arm_cont_1);
    lv_label_set_text(ui->mechanical_arm_label_2, "180");
    lv_label_set_long_mode(ui->mechanical_arm_label_2, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->mechanical_arm_label_2, 215, 42);
    lv_obj_set_size(ui->mechanical_arm_label_2, 52, 15);

    //Write style for mechanical_arm_label_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->mechanical_arm_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->mechanical_arm_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->mechanical_arm_label_2, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->mechanical_arm_label_2, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->mechanical_arm_label_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->mechanical_arm_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->mechanical_arm_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->mechanical_arm_label_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->mechanical_arm_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->mechanical_arm_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->mechanical_arm_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->mechanical_arm_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->mechanical_arm_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->mechanical_arm_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes mechanical_arm_slider_3
    ui->mechanical_arm_slider_3 = lv_slider_create(ui->mechanical_arm_cont_1);
    lv_slider_set_range(ui->mechanical_arm_slider_3, 0, 180);
    lv_slider_set_mode(ui->mechanical_arm_slider_3, LV_SLIDER_MODE_NORMAL);
    lv_slider_set_value(ui->mechanical_arm_slider_3, 90, LV_ANIM_OFF);
    lv_obj_set_pos(ui->mechanical_arm_slider_3, 80, 117);
    lv_obj_set_size(ui->mechanical_arm_slider_3, 20, 140);

    //Write style for mechanical_arm_slider_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->mechanical_arm_slider_3, 60, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->mechanical_arm_slider_3, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->mechanical_arm_slider_3, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->mechanical_arm_slider_3, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui->mechanical_arm_slider_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->mechanical_arm_slider_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for mechanical_arm_slider_3, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->mechanical_arm_slider_3, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->mechanical_arm_slider_3, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->mechanical_arm_slider_3, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->mechanical_arm_slider_3, 8, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for mechanical_arm_slider_3, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->mechanical_arm_slider_3, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->mechanical_arm_slider_3, lv_color_hex(0x2195f6), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->mechanical_arm_slider_3, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->mechanical_arm_slider_3, 8, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes mechanical_arm_label_3
    ui->mechanical_arm_label_3 = lv_label_create(ui->mechanical_arm_cont_1);
    lv_label_set_text(ui->mechanical_arm_label_3, "180");
    lv_label_set_long_mode(ui->mechanical_arm_label_3, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->mechanical_arm_label_3, 16, 177);
    lv_obj_set_size(ui->mechanical_arm_label_3, 52, 15);

    //Write style for mechanical_arm_label_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->mechanical_arm_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->mechanical_arm_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->mechanical_arm_label_3, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->mechanical_arm_label_3, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->mechanical_arm_label_3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->mechanical_arm_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->mechanical_arm_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->mechanical_arm_label_3, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->mechanical_arm_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->mechanical_arm_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->mechanical_arm_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->mechanical_arm_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->mechanical_arm_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->mechanical_arm_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes mechanical_arm_slider_4
    ui->mechanical_arm_slider_4 = lv_slider_create(ui->mechanical_arm_cont_1);
    lv_slider_set_range(ui->mechanical_arm_slider_4, 0, 180);
    lv_slider_set_mode(ui->mechanical_arm_slider_4, LV_SLIDER_MODE_NORMAL);
    lv_slider_set_value(ui->mechanical_arm_slider_4, 90, LV_ANIM_OFF);
    lv_obj_set_pos(ui->mechanical_arm_slider_4, 230, 117);
    lv_obj_set_size(ui->mechanical_arm_slider_4, 20, 140);

    //Write style for mechanical_arm_slider_4, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->mechanical_arm_slider_4, 60, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->mechanical_arm_slider_4, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->mechanical_arm_slider_4, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->mechanical_arm_slider_4, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui->mechanical_arm_slider_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->mechanical_arm_slider_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for mechanical_arm_slider_4, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->mechanical_arm_slider_4, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->mechanical_arm_slider_4, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->mechanical_arm_slider_4, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->mechanical_arm_slider_4, 8, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for mechanical_arm_slider_4, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->mechanical_arm_slider_4, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->mechanical_arm_slider_4, lv_color_hex(0x2195f6), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->mechanical_arm_slider_4, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->mechanical_arm_slider_4, 8, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes mechanical_arm_label_4
    ui->mechanical_arm_label_4 = lv_label_create(ui->mechanical_arm_cont_1);
    lv_label_set_text(ui->mechanical_arm_label_4, "180");
    lv_label_set_long_mode(ui->mechanical_arm_label_4, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->mechanical_arm_label_4, 173, 177);
    lv_obj_set_size(ui->mechanical_arm_label_4, 52, 15);

    //Write style for mechanical_arm_label_4, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->mechanical_arm_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->mechanical_arm_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->mechanical_arm_label_4, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->mechanical_arm_label_4, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->mechanical_arm_label_4, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->mechanical_arm_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->mechanical_arm_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->mechanical_arm_label_4, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->mechanical_arm_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->mechanical_arm_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->mechanical_arm_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->mechanical_arm_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->mechanical_arm_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->mechanical_arm_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes mechanical_arm_slider_5
    ui->mechanical_arm_slider_5 = lv_slider_create(ui->mechanical_arm_cont_1);
    lv_slider_set_range(ui->mechanical_arm_slider_5, 0, 180);
    lv_slider_set_mode(ui->mechanical_arm_slider_5, LV_SLIDER_MODE_NORMAL);
    lv_slider_set_value(ui->mechanical_arm_slider_5, 90, LV_ANIM_OFF);
    lv_obj_set_pos(ui->mechanical_arm_slider_5, 380, 117);
    lv_obj_set_size(ui->mechanical_arm_slider_5, 20, 140);

    //Write style for mechanical_arm_slider_5, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->mechanical_arm_slider_5, 60, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->mechanical_arm_slider_5, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->mechanical_arm_slider_5, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->mechanical_arm_slider_5, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui->mechanical_arm_slider_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->mechanical_arm_slider_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for mechanical_arm_slider_5, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->mechanical_arm_slider_5, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->mechanical_arm_slider_5, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->mechanical_arm_slider_5, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->mechanical_arm_slider_5, 8, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for mechanical_arm_slider_5, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->mechanical_arm_slider_5, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->mechanical_arm_slider_5, lv_color_hex(0x2195f6), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->mechanical_arm_slider_5, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->mechanical_arm_slider_5, 8, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes mechanical_arm_label_5
    ui->mechanical_arm_label_5 = lv_label_create(ui->mechanical_arm_cont_1);
    lv_label_set_text(ui->mechanical_arm_label_5, "180");
    lv_label_set_long_mode(ui->mechanical_arm_label_5, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->mechanical_arm_label_5, 321, 176);
    lv_obj_set_size(ui->mechanical_arm_label_5, 52, 15);

    //Write style for mechanical_arm_label_5, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->mechanical_arm_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->mechanical_arm_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->mechanical_arm_label_5, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->mechanical_arm_label_5, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->mechanical_arm_label_5, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->mechanical_arm_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->mechanical_arm_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->mechanical_arm_label_5, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->mechanical_arm_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->mechanical_arm_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->mechanical_arm_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->mechanical_arm_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->mechanical_arm_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->mechanical_arm_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes mechanical_arm_btn_1
    ui->mechanical_arm_btn_1 = lv_btn_create(ui->mechanical_arm);
    ui->mechanical_arm_btn_1_label = lv_label_create(ui->mechanical_arm_btn_1);
    lv_label_set_text(ui->mechanical_arm_btn_1_label, "返回主页");
    lv_label_set_long_mode(ui->mechanical_arm_btn_1_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->mechanical_arm_btn_1_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->mechanical_arm_btn_1, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->mechanical_arm_btn_1_label, LV_PCT(100));
    lv_obj_set_pos(ui->mechanical_arm_btn_1, 0, 0);
    lv_obj_set_size(ui->mechanical_arm_btn_1, 100, 50);

    //Write style for mechanical_arm_btn_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->mechanical_arm_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->mechanical_arm_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->mechanical_arm_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->mechanical_arm_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->mechanical_arm_btn_1, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->mechanical_arm_btn_1, &lv_font_FangZhengKaiTi_GBK_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->mechanical_arm_btn_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->mechanical_arm_btn_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes mechanical_arm_led_1
    ui->mechanical_arm_led_1 = lv_led_create(ui->mechanical_arm);
    lv_led_set_brightness(ui->mechanical_arm_led_1, 255);
    lv_led_set_color(ui->mechanical_arm_led_1, lv_color_hex(0xff0027));
    lv_obj_set_pos(ui->mechanical_arm_led_1, 403, 16);
    lv_obj_set_size(ui->mechanical_arm_led_1, 44, 24);

    //The custom code of mechanical_arm.


    //Update current screen layout.
    lv_obj_update_layout(ui->mechanical_arm);

    //Init events for screen.
    events_init_mechanical_arm(ui);
}
