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



void setup_scr_ws2812b(lv_ui *ui)
{
    //Write codes ws2812b
    ui->ws2812b = lv_obj_create(NULL);
    lv_obj_set_size(ui->ws2812b, 480, 320);
    lv_obj_set_scrollbar_mode(ui->ws2812b, LV_SCROLLBAR_MODE_OFF);

    //Write style for ws2812b, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->ws2812b, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->ws2812b, lv_color_hex(0x153726), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->ws2812b, LV_GRAD_DIR_VER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_color(ui->ws2812b, lv_color_hex(0x333638), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_main_stop(ui->ws2812b, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_stop(ui->ws2812b, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes ws2812b_label_1
    ui->ws2812b_label_1 = lv_label_create(ui->ws2812b);
    lv_label_set_text(ui->ws2812b_label_1, "灯带");
    lv_label_set_long_mode(ui->ws2812b_label_1, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->ws2812b_label_1, 190, 18);
    lv_obj_set_size(ui->ws2812b_label_1, 100, 20);

    //Write style for ws2812b_label_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->ws2812b_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->ws2812b_label_1, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->ws2812b_label_1, &lv_font_FangZhengKaiTi_GBK_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->ws2812b_label_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->ws2812b_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->ws2812b_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->ws2812b_label_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->ws2812b_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->ws2812b_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->ws2812b_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->ws2812b_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->ws2812b_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->ws2812b_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes ws2812b_tabview_1
    ui->ws2812b_tabview_1 = lv_tabview_create(ui->ws2812b, LV_DIR_BOTTOM, 50);
    lv_obj_set_pos(ui->ws2812b_tabview_1, 0, 0);
    lv_obj_set_size(ui->ws2812b_tabview_1, 480, 320);
    lv_obj_set_scrollbar_mode(ui->ws2812b_tabview_1, LV_SCROLLBAR_MODE_OFF);

    //Write style for ws2812b_tabview_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->ws2812b_tabview_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->ws2812b_tabview_1, lv_color_hex(0x4d4d4d), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->ws2812b_tabview_1, &lv_font_FangZhengKaiTi_GBK_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->ws2812b_tabview_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->ws2812b_tabview_1, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->ws2812b_tabview_1, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->ws2812b_tabview_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_tabview_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->ws2812b_tabview_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style state: LV_STATE_DEFAULT for &style_ws2812b_tabview_1_extra_btnm_main_default
    static lv_style_t style_ws2812b_tabview_1_extra_btnm_main_default;
    ui_init_style(&style_ws2812b_tabview_1_extra_btnm_main_default);

    lv_style_set_bg_opa(&style_ws2812b_tabview_1_extra_btnm_main_default, 255);
    lv_style_set_bg_color(&style_ws2812b_tabview_1_extra_btnm_main_default, lv_color_hex(0xffffff));
    lv_style_set_bg_grad_dir(&style_ws2812b_tabview_1_extra_btnm_main_default, LV_GRAD_DIR_NONE);
    lv_style_set_border_width(&style_ws2812b_tabview_1_extra_btnm_main_default, 0);
    lv_style_set_radius(&style_ws2812b_tabview_1_extra_btnm_main_default, 0);
    lv_obj_add_style(lv_tabview_get_tab_btns(ui->ws2812b_tabview_1), &style_ws2812b_tabview_1_extra_btnm_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style state: LV_STATE_DEFAULT for &style_ws2812b_tabview_1_extra_btnm_items_default
    static lv_style_t style_ws2812b_tabview_1_extra_btnm_items_default;
    ui_init_style(&style_ws2812b_tabview_1_extra_btnm_items_default);

    lv_style_set_text_color(&style_ws2812b_tabview_1_extra_btnm_items_default, lv_color_hex(0x4d4d4d));
    lv_style_set_text_font(&style_ws2812b_tabview_1_extra_btnm_items_default, &lv_font_montserratMedium_12);
    lv_style_set_text_opa(&style_ws2812b_tabview_1_extra_btnm_items_default, 255);
    lv_obj_add_style(lv_tabview_get_tab_btns(ui->ws2812b_tabview_1), &style_ws2812b_tabview_1_extra_btnm_items_default, LV_PART_ITEMS|LV_STATE_DEFAULT);

    //Write style state: LV_STATE_CHECKED for &style_ws2812b_tabview_1_extra_btnm_items_checked
    static lv_style_t style_ws2812b_tabview_1_extra_btnm_items_checked;
    ui_init_style(&style_ws2812b_tabview_1_extra_btnm_items_checked);

    lv_style_set_text_color(&style_ws2812b_tabview_1_extra_btnm_items_checked, lv_color_hex(0x2195f6));
    lv_style_set_text_font(&style_ws2812b_tabview_1_extra_btnm_items_checked, &lv_font_montserratMedium_12);
    lv_style_set_text_opa(&style_ws2812b_tabview_1_extra_btnm_items_checked, 255);
    lv_style_set_border_width(&style_ws2812b_tabview_1_extra_btnm_items_checked, 4);
    lv_style_set_border_opa(&style_ws2812b_tabview_1_extra_btnm_items_checked, 255);
    lv_style_set_border_color(&style_ws2812b_tabview_1_extra_btnm_items_checked, lv_color_hex(0x2195f6));
    lv_style_set_border_side(&style_ws2812b_tabview_1_extra_btnm_items_checked, LV_BORDER_SIDE_BOTTOM);
    lv_style_set_radius(&style_ws2812b_tabview_1_extra_btnm_items_checked, 0);
    lv_style_set_bg_opa(&style_ws2812b_tabview_1_extra_btnm_items_checked, 60);
    lv_style_set_bg_color(&style_ws2812b_tabview_1_extra_btnm_items_checked, lv_color_hex(0x2195f6));
    lv_style_set_bg_grad_dir(&style_ws2812b_tabview_1_extra_btnm_items_checked, LV_GRAD_DIR_NONE);
    lv_obj_add_style(lv_tabview_get_tab_btns(ui->ws2812b_tabview_1), &style_ws2812b_tabview_1_extra_btnm_items_checked, LV_PART_ITEMS|LV_STATE_CHECKED);

    //Write codes 单色调光
    ui->ws2812b_tabview_1_tab_1 = lv_tabview_add_tab(ui->ws2812b_tabview_1,"单色调光");
    lv_obj_t * ws2812b_tabview_1_tab_1_label = lv_label_create(ui->ws2812b_tabview_1_tab_1);
    lv_label_set_text(ws2812b_tabview_1_tab_1_label, "");

    //Write codes ws2812b_label_B
    ui->ws2812b_label_B = lv_label_create(ui->ws2812b_tabview_1_tab_1);
    lv_label_set_text(ui->ws2812b_label_B, "B");
    lv_label_set_long_mode(ui->ws2812b_label_B, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->ws2812b_label_B, 160, 199);
    lv_obj_set_size(ui->ws2812b_label_B, 50, 20);

    //Write style for ws2812b_label_B, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->ws2812b_label_B, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_label_B, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->ws2812b_label_B, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->ws2812b_label_B, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->ws2812b_label_B, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->ws2812b_label_B, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->ws2812b_label_B, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->ws2812b_label_B, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->ws2812b_label_B, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->ws2812b_label_B, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->ws2812b_label_B, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->ws2812b_label_B, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->ws2812b_label_B, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->ws2812b_label_B, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes ws2812b_label_G
    ui->ws2812b_label_G = lv_label_create(ui->ws2812b_tabview_1_tab_1);
    lv_label_set_text(ui->ws2812b_label_G, "G");
    lv_label_set_long_mode(ui->ws2812b_label_G, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->ws2812b_label_G, 160, 130);
    lv_obj_set_size(ui->ws2812b_label_G, 50, 20);

    //Write style for ws2812b_label_G, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->ws2812b_label_G, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_label_G, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->ws2812b_label_G, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->ws2812b_label_G, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->ws2812b_label_G, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->ws2812b_label_G, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->ws2812b_label_G, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->ws2812b_label_G, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->ws2812b_label_G, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->ws2812b_label_G, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->ws2812b_label_G, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->ws2812b_label_G, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->ws2812b_label_G, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->ws2812b_label_G, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes ws2812b_slider_R
    ui->ws2812b_slider_R = lv_slider_create(ui->ws2812b_tabview_1_tab_1);
    lv_slider_set_range(ui->ws2812b_slider_R, 0, 255);
    lv_slider_set_mode(ui->ws2812b_slider_R, LV_SLIDER_MODE_NORMAL);
    lv_slider_set_value(ui->ws2812b_slider_R, 0, LV_ANIM_OFF);
    lv_obj_set_pos(ui->ws2812b_slider_R, 230, 60);
    lv_obj_set_size(ui->ws2812b_slider_R, 200, 20);

    //Write style for ws2812b_slider_R, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->ws2812b_slider_R, 112, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->ws2812b_slider_R, lv_color_hex(0xff0000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->ws2812b_slider_R, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_slider_R, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui->ws2812b_slider_R, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->ws2812b_slider_R, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for ws2812b_slider_R, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->ws2812b_slider_R, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->ws2812b_slider_R, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->ws2812b_slider_R, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_slider_R, 8, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for ws2812b_slider_R, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->ws2812b_slider_R, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->ws2812b_slider_R, lv_color_hex(0x2195f6), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->ws2812b_slider_R, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_slider_R, 8, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes ws2812b_slider_G
    ui->ws2812b_slider_G = lv_slider_create(ui->ws2812b_tabview_1_tab_1);
    lv_slider_set_range(ui->ws2812b_slider_G, 0, 255);
    lv_slider_set_mode(ui->ws2812b_slider_G, LV_SLIDER_MODE_NORMAL);
    lv_slider_set_value(ui->ws2812b_slider_G, 0, LV_ANIM_OFF);
    lv_obj_set_pos(ui->ws2812b_slider_G, 230, 130);
    lv_obj_set_size(ui->ws2812b_slider_G, 200, 20);

    //Write style for ws2812b_slider_G, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->ws2812b_slider_G, 112, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->ws2812b_slider_G, lv_color_hex(0x00ff00), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->ws2812b_slider_G, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_slider_G, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui->ws2812b_slider_G, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->ws2812b_slider_G, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for ws2812b_slider_G, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->ws2812b_slider_G, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->ws2812b_slider_G, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->ws2812b_slider_G, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_slider_G, 8, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for ws2812b_slider_G, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->ws2812b_slider_G, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->ws2812b_slider_G, lv_color_hex(0x2195f6), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->ws2812b_slider_G, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_slider_G, 8, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes ws2812b_slider_B
    ui->ws2812b_slider_B = lv_slider_create(ui->ws2812b_tabview_1_tab_1);
    lv_slider_set_range(ui->ws2812b_slider_B, 0, 255);
    lv_slider_set_mode(ui->ws2812b_slider_B, LV_SLIDER_MODE_NORMAL);
    lv_slider_set_value(ui->ws2812b_slider_B, 0, LV_ANIM_OFF);
    lv_obj_set_pos(ui->ws2812b_slider_B, 230, 200);
    lv_obj_set_size(ui->ws2812b_slider_B, 200, 20);

    //Write style for ws2812b_slider_B, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->ws2812b_slider_B, 112, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->ws2812b_slider_B, lv_color_hex(0x0000ff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->ws2812b_slider_B, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_slider_B, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui->ws2812b_slider_B, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->ws2812b_slider_B, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for ws2812b_slider_B, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->ws2812b_slider_B, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->ws2812b_slider_B, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->ws2812b_slider_B, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_slider_B, 8, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for ws2812b_slider_B, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->ws2812b_slider_B, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->ws2812b_slider_B, lv_color_hex(0x2195f6), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->ws2812b_slider_B, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_slider_B, 8, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes ws2812b_ws2812_led
    ui->ws2812b_ws2812_led = lv_led_create(ui->ws2812b_tabview_1_tab_1);
    lv_led_set_brightness(ui->ws2812b_ws2812_led, 255);
    lv_led_set_color(ui->ws2812b_ws2812_led, lv_color_hex(0x000000));
    lv_obj_set_pos(ui->ws2812b_ws2812_led, 60, 95);
    lv_obj_set_size(ui->ws2812b_ws2812_led, 40, 40);

    //Write codes ws2812b_label_R
    ui->ws2812b_label_R = lv_label_create(ui->ws2812b_tabview_1_tab_1);
    lv_label_set_text(ui->ws2812b_label_R, "R");
    lv_label_set_long_mode(ui->ws2812b_label_R, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->ws2812b_label_R, 160, 60);
    lv_obj_set_size(ui->ws2812b_label_R, 50, 20);

    //Write style for ws2812b_label_R, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->ws2812b_label_R, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_label_R, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->ws2812b_label_R, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->ws2812b_label_R, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->ws2812b_label_R, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->ws2812b_label_R, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->ws2812b_label_R, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->ws2812b_label_R, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->ws2812b_label_R, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->ws2812b_label_R, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->ws2812b_label_R, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->ws2812b_label_R, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->ws2812b_label_R, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->ws2812b_label_R, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes ws2812b_label_4
    ui->ws2812b_label_4 = lv_label_create(ui->ws2812b_tabview_1_tab_1);
    lv_label_set_text(ui->ws2812b_label_4, "灯珠数量");
    lv_label_set_long_mode(ui->ws2812b_label_4, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->ws2812b_label_4, 31, 158);
    lv_obj_set_size(ui->ws2812b_label_4, 99, 19);

    //Write style for ws2812b_label_4, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->ws2812b_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->ws2812b_label_4, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->ws2812b_label_4, &lv_font_FangZhengKaiTi_GBK_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->ws2812b_label_4, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->ws2812b_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->ws2812b_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->ws2812b_label_4, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->ws2812b_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->ws2812b_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->ws2812b_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->ws2812b_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->ws2812b_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->ws2812b_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes ws2812b_label_5
    ui->ws2812b_label_5 = lv_label_create(ui->ws2812b_tabview_1_tab_1);
    lv_label_set_text(ui->ws2812b_label_5, "0");
    lv_label_set_long_mode(ui->ws2812b_label_5, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->ws2812b_label_5, 29, 190);
    lv_obj_set_size(ui->ws2812b_label_5, 99, 19);

    //Write style for ws2812b_label_5, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->ws2812b_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->ws2812b_label_5, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->ws2812b_label_5, &lv_font_FangZhengKaiTi_GBK_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->ws2812b_label_5, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->ws2812b_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->ws2812b_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->ws2812b_label_5, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->ws2812b_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->ws2812b_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->ws2812b_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->ws2812b_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->ws2812b_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->ws2812b_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes 光效选择
    ui->ws2812b_tabview_1_tab_2 = lv_tabview_add_tab(ui->ws2812b_tabview_1,"光效选择");
    lv_obj_t * ws2812b_tabview_1_tab_2_label = lv_label_create(ui->ws2812b_tabview_1_tab_2);
    lv_label_set_text(ws2812b_tabview_1_tab_2_label, "");

    //Write codes ws2812b_ddlist_1
    ui->ws2812b_ddlist_1 = lv_dropdown_create(ui->ws2812b_tabview_1_tab_2);
    lv_dropdown_set_options(ui->ws2812b_ddlist_1, "呼吸灯\n幻彩流转\n脉冲");
    lv_obj_set_pos(ui->ws2812b_ddlist_1, 180, 57);
    lv_obj_set_size(ui->ws2812b_ddlist_1, 120, 40);

    //Write style for ws2812b_ddlist_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_text_color(ui->ws2812b_ddlist_1, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->ws2812b_ddlist_1, &lv_font_FangZhengKaiTi_GBK_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->ws2812b_ddlist_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->ws2812b_ddlist_1, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->ws2812b_ddlist_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->ws2812b_ddlist_1, lv_color_hex(0xe1e6ee), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->ws2812b_ddlist_1, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->ws2812b_ddlist_1, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->ws2812b_ddlist_1, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->ws2812b_ddlist_1, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_ddlist_1, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->ws2812b_ddlist_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->ws2812b_ddlist_1, lv_color_hex(0x19854f), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->ws2812b_ddlist_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->ws2812b_ddlist_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style state: LV_STATE_CHECKED for &style_ws2812b_ddlist_1_extra_list_selected_checked
    static lv_style_t style_ws2812b_ddlist_1_extra_list_selected_checked;
    ui_init_style(&style_ws2812b_ddlist_1_extra_list_selected_checked);

    lv_style_set_border_width(&style_ws2812b_ddlist_1_extra_list_selected_checked, 1);
    lv_style_set_border_opa(&style_ws2812b_ddlist_1_extra_list_selected_checked, 255);
    lv_style_set_border_color(&style_ws2812b_ddlist_1_extra_list_selected_checked, lv_color_hex(0xe1e6ee));
    lv_style_set_border_side(&style_ws2812b_ddlist_1_extra_list_selected_checked, LV_BORDER_SIDE_FULL);
    lv_style_set_radius(&style_ws2812b_ddlist_1_extra_list_selected_checked, 3);
    lv_style_set_bg_opa(&style_ws2812b_ddlist_1_extra_list_selected_checked, 255);
    lv_style_set_bg_color(&style_ws2812b_ddlist_1_extra_list_selected_checked, lv_color_hex(0x00a1b5));
    lv_style_set_bg_grad_dir(&style_ws2812b_ddlist_1_extra_list_selected_checked, LV_GRAD_DIR_NONE);
    lv_obj_add_style(lv_dropdown_get_list(ui->ws2812b_ddlist_1), &style_ws2812b_ddlist_1_extra_list_selected_checked, LV_PART_SELECTED|LV_STATE_CHECKED);

    //Write style state: LV_STATE_DEFAULT for &style_ws2812b_ddlist_1_extra_list_main_default
    static lv_style_t style_ws2812b_ddlist_1_extra_list_main_default;
    ui_init_style(&style_ws2812b_ddlist_1_extra_list_main_default);

    lv_style_set_max_height(&style_ws2812b_ddlist_1_extra_list_main_default, 90);
    lv_style_set_text_color(&style_ws2812b_ddlist_1_extra_list_main_default, lv_color_hex(0x0D3055));
    lv_style_set_text_font(&style_ws2812b_ddlist_1_extra_list_main_default, &lv_font_montserratMedium_12);
    lv_style_set_text_opa(&style_ws2812b_ddlist_1_extra_list_main_default, 255);
    lv_style_set_border_width(&style_ws2812b_ddlist_1_extra_list_main_default, 1);
    lv_style_set_border_opa(&style_ws2812b_ddlist_1_extra_list_main_default, 255);
    lv_style_set_border_color(&style_ws2812b_ddlist_1_extra_list_main_default, lv_color_hex(0xe1e6ee));
    lv_style_set_border_side(&style_ws2812b_ddlist_1_extra_list_main_default, LV_BORDER_SIDE_FULL);
    lv_style_set_radius(&style_ws2812b_ddlist_1_extra_list_main_default, 3);
    lv_style_set_bg_opa(&style_ws2812b_ddlist_1_extra_list_main_default, 255);
    lv_style_set_bg_color(&style_ws2812b_ddlist_1_extra_list_main_default, lv_color_hex(0xffffff));
    lv_style_set_bg_grad_dir(&style_ws2812b_ddlist_1_extra_list_main_default, LV_GRAD_DIR_NONE);
    lv_obj_add_style(lv_dropdown_get_list(ui->ws2812b_ddlist_1), &style_ws2812b_ddlist_1_extra_list_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style state: LV_STATE_DEFAULT for &style_ws2812b_ddlist_1_extra_list_scrollbar_default
    static lv_style_t style_ws2812b_ddlist_1_extra_list_scrollbar_default;
    ui_init_style(&style_ws2812b_ddlist_1_extra_list_scrollbar_default);

    lv_style_set_radius(&style_ws2812b_ddlist_1_extra_list_scrollbar_default, 3);
    lv_style_set_bg_opa(&style_ws2812b_ddlist_1_extra_list_scrollbar_default, 255);
    lv_style_set_bg_color(&style_ws2812b_ddlist_1_extra_list_scrollbar_default, lv_color_hex(0x00ff00));
    lv_style_set_bg_grad_dir(&style_ws2812b_ddlist_1_extra_list_scrollbar_default, LV_GRAD_DIR_NONE);
    lv_obj_add_style(lv_dropdown_get_list(ui->ws2812b_ddlist_1), &style_ws2812b_ddlist_1_extra_list_scrollbar_default, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

    //Write codes ws2812b_slider_Num
    ui->ws2812b_slider_Num = lv_slider_create(ui->ws2812b_tabview_1_tab_2);
    lv_slider_set_range(ui->ws2812b_slider_Num, 0, 100);
    lv_slider_set_mode(ui->ws2812b_slider_Num, LV_SLIDER_MODE_NORMAL);
    lv_slider_set_value(ui->ws2812b_slider_Num, 0, LV_ANIM_OFF);
    lv_obj_set_pos(ui->ws2812b_slider_Num, 220, 200);
    lv_obj_set_size(ui->ws2812b_slider_Num, 200, 20);

    //Write style for ws2812b_slider_Num, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->ws2812b_slider_Num, 60, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->ws2812b_slider_Num, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->ws2812b_slider_Num, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_slider_Num, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui->ws2812b_slider_Num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->ws2812b_slider_Num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for ws2812b_slider_Num, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->ws2812b_slider_Num, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->ws2812b_slider_Num, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->ws2812b_slider_Num, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_slider_Num, 8, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for ws2812b_slider_Num, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->ws2812b_slider_Num, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->ws2812b_slider_Num, lv_color_hex(0x2195f6), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->ws2812b_slider_Num, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_slider_Num, 8, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes ws2812b_slider_time
    ui->ws2812b_slider_time = lv_slider_create(ui->ws2812b_tabview_1_tab_2);
    lv_slider_set_range(ui->ws2812b_slider_time, 0, 100);
    lv_slider_set_mode(ui->ws2812b_slider_time, LV_SLIDER_MODE_NORMAL);
    lv_slider_set_value(ui->ws2812b_slider_time, 0, LV_ANIM_OFF);
    lv_obj_set_pos(ui->ws2812b_slider_time, 220, 130);
    lv_obj_set_size(ui->ws2812b_slider_time, 200, 20);

    //Write style for ws2812b_slider_time, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->ws2812b_slider_time, 60, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->ws2812b_slider_time, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->ws2812b_slider_time, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_slider_time, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui->ws2812b_slider_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->ws2812b_slider_time, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for ws2812b_slider_time, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->ws2812b_slider_time, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->ws2812b_slider_time, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->ws2812b_slider_time, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_slider_time, 8, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for ws2812b_slider_time, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->ws2812b_slider_time, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->ws2812b_slider_time, lv_color_hex(0x2195f6), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->ws2812b_slider_time, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_slider_time, 8, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes ws2812b_label_2
    ui->ws2812b_label_2 = lv_label_create(ui->ws2812b_tabview_1_tab_2);
    lv_label_set_text(ui->ws2812b_label_2, "时间:       毫秒");
    lv_label_set_long_mode(ui->ws2812b_label_2, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->ws2812b_label_2, 20, 130);
    lv_obj_set_size(ui->ws2812b_label_2, 140, 20);

    //Write style for ws2812b_label_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->ws2812b_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->ws2812b_label_2, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->ws2812b_label_2, &lv_font_FangZhengKaiTi_GBK_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->ws2812b_label_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->ws2812b_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->ws2812b_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->ws2812b_label_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->ws2812b_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->ws2812b_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->ws2812b_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->ws2812b_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->ws2812b_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->ws2812b_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes ws2812b_label_3
    ui->ws2812b_label_3 = lv_label_create(ui->ws2812b_tabview_1_tab_2);
    lv_label_set_text(ui->ws2812b_label_3, "次数:");
    lv_label_set_long_mode(ui->ws2812b_label_3, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->ws2812b_label_3, 20, 200);
    lv_obj_set_size(ui->ws2812b_label_3, 57, 21);

    //Write style for ws2812b_label_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->ws2812b_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->ws2812b_label_3, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->ws2812b_label_3, &lv_font_FangZhengKaiTi_GBK_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->ws2812b_label_3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->ws2812b_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->ws2812b_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->ws2812b_label_3, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->ws2812b_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->ws2812b_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->ws2812b_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->ws2812b_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->ws2812b_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->ws2812b_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes ws2812b_time_ms
    ui->ws2812b_time_ms = lv_label_create(ui->ws2812b_tabview_1_tab_2);
    lv_label_set_text(ui->ws2812b_time_ms, "0");
    lv_label_set_long_mode(ui->ws2812b_time_ms, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->ws2812b_time_ms, 71, 130);
    lv_obj_set_size(ui->ws2812b_time_ms, 40, 20);

    //Write style for ws2812b_time_ms, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->ws2812b_time_ms, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_time_ms, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->ws2812b_time_ms, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->ws2812b_time_ms, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->ws2812b_time_ms, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->ws2812b_time_ms, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->ws2812b_time_ms, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->ws2812b_time_ms, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->ws2812b_time_ms, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->ws2812b_time_ms, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->ws2812b_time_ms, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->ws2812b_time_ms, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->ws2812b_time_ms, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->ws2812b_time_ms, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes ws2812b_label_number
    ui->ws2812b_label_number = lv_label_create(ui->ws2812b_tabview_1_tab_2);
    lv_label_set_text(ui->ws2812b_label_number, "0");
    lv_label_set_long_mode(ui->ws2812b_label_number, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->ws2812b_label_number, 77, 200);
    lv_obj_set_size(ui->ws2812b_label_number, 40, 20);

    //Write style for ws2812b_label_number, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->ws2812b_label_number, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_label_number, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->ws2812b_label_number, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->ws2812b_label_number, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->ws2812b_label_number, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->ws2812b_label_number, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->ws2812b_label_number, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->ws2812b_label_number, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->ws2812b_label_number, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->ws2812b_label_number, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->ws2812b_label_number, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->ws2812b_label_number, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->ws2812b_label_number, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->ws2812b_label_number, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes ws2812b_sw_1
    ui->ws2812b_sw_1 = lv_switch_create(ui->ws2812b_tabview_1_tab_2);
    lv_obj_set_pos(ui->ws2812b_sw_1, 339, 55);
    lv_obj_set_size(ui->ws2812b_sw_1, 94, 42);

    //Write style for ws2812b_sw_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->ws2812b_sw_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->ws2812b_sw_1, lv_color_hex(0xe6e2e6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->ws2812b_sw_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->ws2812b_sw_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_sw_1, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->ws2812b_sw_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for ws2812b_sw_1, Part: LV_PART_INDICATOR, State: LV_STATE_CHECKED.
    lv_obj_set_style_bg_opa(ui->ws2812b_sw_1, 255, LV_PART_INDICATOR|LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui->ws2812b_sw_1, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_CHECKED);
    lv_obj_set_style_bg_grad_dir(ui->ws2812b_sw_1, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_CHECKED);
    lv_obj_set_style_border_width(ui->ws2812b_sw_1, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);

    //Write style for ws2812b_sw_1, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->ws2812b_sw_1, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->ws2812b_sw_1, lv_color_hex(0xffffff), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->ws2812b_sw_1, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->ws2812b_sw_1, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_sw_1, 10, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes ws2812b_btn_1
    ui->ws2812b_btn_1 = lv_btn_create(ui->ws2812b);
    ui->ws2812b_btn_1_label = lv_label_create(ui->ws2812b_btn_1);
    lv_label_set_text(ui->ws2812b_btn_1_label, "返回主页");
    lv_label_set_long_mode(ui->ws2812b_btn_1_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->ws2812b_btn_1_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->ws2812b_btn_1, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->ws2812b_btn_1_label, LV_PCT(100));
    lv_obj_set_pos(ui->ws2812b_btn_1, 0, 0);
    lv_obj_set_size(ui->ws2812b_btn_1, 100, 50);

    //Write style for ws2812b_btn_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->ws2812b_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->ws2812b_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->ws2812b_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->ws2812b_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->ws2812b_btn_1, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->ws2812b_btn_1, &lv_font_FangZhengKaiTi_GBK_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->ws2812b_btn_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->ws2812b_btn_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of ws2812b.


    //Update current screen layout.
    lv_obj_update_layout(ui->ws2812b);

    //Init events for screen.
    events_init_ws2812b(ui);
}
