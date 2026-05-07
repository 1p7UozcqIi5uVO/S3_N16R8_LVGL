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



int Infinite_loop_digital_clock_1_min_value = 0;
int Infinite_loop_digital_clock_1_hour_value = 0;
int Infinite_loop_digital_clock_1_sec_value = 1;
void setup_scr_Infinite_loop(lv_ui *ui)
{
    //Write codes Infinite_loop
    ui->Infinite_loop = lv_obj_create(NULL);
    lv_obj_set_size(ui->Infinite_loop, 480, 320);
    lv_obj_set_scrollbar_mode(ui->Infinite_loop, LV_SCROLLBAR_MODE_OFF);

    //Write style for Infinite_loop, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->Infinite_loop, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->Infinite_loop, lv_color_hex(0x1a5042), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->Infinite_loop, LV_GRAD_DIR_VER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_color(ui->Infinite_loop, lv_color_hex(0x1c1d18), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_main_stop(ui->Infinite_loop, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_stop(ui->Infinite_loop, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Infinite_loop_cont_loop
    ui->Infinite_loop_cont_loop = lv_obj_create(ui->Infinite_loop);
    lv_obj_set_pos(ui->Infinite_loop_cont_loop, 0, 0);
    lv_obj_set_size(ui->Infinite_loop_cont_loop, 480, 320);
    lv_obj_set_scrollbar_mode(ui->Infinite_loop_cont_loop, LV_SCROLLBAR_MODE_OFF);

    //Write style for Infinite_loop_cont_loop, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Infinite_loop_cont_loop, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Infinite_loop_cont_loop, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Infinite_loop_cont_loop, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Infinite_loop_cont_loop, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Infinite_loop_cont_loop, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Infinite_loop_cont_loop, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Infinite_loop_cont_loop, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Infinite_loop_cont_loop, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Infinite_loop_page_5
    ui->Infinite_loop_page_5 = lv_obj_create(ui->Infinite_loop_cont_loop);
    lv_obj_set_pos(ui->Infinite_loop_page_5, 89, 0);
    lv_obj_set_size(ui->Infinite_loop_page_5, 200, 320);
    lv_obj_set_scrollbar_mode(ui->Infinite_loop_page_5, LV_SCROLLBAR_MODE_OFF);

    //Write style for Infinite_loop_page_5, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Infinite_loop_page_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Infinite_loop_page_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Infinite_loop_page_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Infinite_loop_page_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Infinite_loop_page_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Infinite_loop_page_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Infinite_loop_page_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Infinite_loop_page_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Infinite_loop_imgbtn_5
    ui->Infinite_loop_imgbtn_5 = lv_imgbtn_create(ui->Infinite_loop_page_5);
    lv_obj_add_flag(ui->Infinite_loop_imgbtn_5, LV_OBJ_FLAG_CHECKABLE);
    lv_imgbtn_set_src(ui->Infinite_loop_imgbtn_5, LV_IMGBTN_STATE_RELEASED, NULL, &_22_alpha_150x150, NULL);
    ui->Infinite_loop_imgbtn_5_label = lv_label_create(ui->Infinite_loop_imgbtn_5);
    lv_label_set_text(ui->Infinite_loop_imgbtn_5_label, "");
    lv_label_set_long_mode(ui->Infinite_loop_imgbtn_5_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->Infinite_loop_imgbtn_5_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->Infinite_loop_imgbtn_5, 0, LV_STATE_DEFAULT);
    lv_obj_set_pos(ui->Infinite_loop_imgbtn_5, 50, 77);
    lv_obj_set_size(ui->Infinite_loop_imgbtn_5, 150, 150);

    //Write style for Infinite_loop_imgbtn_5, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_text_color(ui->Infinite_loop_imgbtn_5, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Infinite_loop_imgbtn_5, &lv_font_montserratMedium_12, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Infinite_loop_imgbtn_5, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Infinite_loop_imgbtn_5, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Infinite_loop_imgbtn_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->Infinite_loop_imgbtn_5, true, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Infinite_loop_imgbtn_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for Infinite_loop_imgbtn_5, Part: LV_PART_MAIN, State: LV_STATE_PRESSED.
    lv_obj_set_style_img_recolor_opa(ui->Infinite_loop_imgbtn_5, 0, LV_PART_MAIN|LV_STATE_PRESSED);
    lv_obj_set_style_img_opa(ui->Infinite_loop_imgbtn_5, 255, LV_PART_MAIN|LV_STATE_PRESSED);
    lv_obj_set_style_text_color(ui->Infinite_loop_imgbtn_5, lv_color_hex(0xFF33FF), LV_PART_MAIN|LV_STATE_PRESSED);
    lv_obj_set_style_text_font(ui->Infinite_loop_imgbtn_5, &lv_font_montserratMedium_12, LV_PART_MAIN|LV_STATE_PRESSED);
    lv_obj_set_style_text_opa(ui->Infinite_loop_imgbtn_5, 255, LV_PART_MAIN|LV_STATE_PRESSED);
    lv_obj_set_style_shadow_width(ui->Infinite_loop_imgbtn_5, 0, LV_PART_MAIN|LV_STATE_PRESSED);

    //Write style for Infinite_loop_imgbtn_5, Part: LV_PART_MAIN, State: LV_STATE_CHECKED.
    lv_obj_set_style_img_recolor_opa(ui->Infinite_loop_imgbtn_5, 0, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_img_opa(ui->Infinite_loop_imgbtn_5, 255, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_text_color(ui->Infinite_loop_imgbtn_5, lv_color_hex(0xFF33FF), LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_text_font(ui->Infinite_loop_imgbtn_5, &lv_font_montserratMedium_12, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_text_opa(ui->Infinite_loop_imgbtn_5, 255, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_shadow_width(ui->Infinite_loop_imgbtn_5, 0, LV_PART_MAIN|LV_STATE_CHECKED);

    //Write style for Infinite_loop_imgbtn_5, Part: LV_PART_MAIN, State: LV_IMGBTN_STATE_RELEASED.
    lv_obj_set_style_img_recolor_opa(ui->Infinite_loop_imgbtn_5, 0, LV_PART_MAIN|LV_IMGBTN_STATE_RELEASED);
    lv_obj_set_style_img_opa(ui->Infinite_loop_imgbtn_5, 255, LV_PART_MAIN|LV_IMGBTN_STATE_RELEASED);

    //Write codes Infinite_loop_page_4
    ui->Infinite_loop_page_4 = lv_obj_create(ui->Infinite_loop_cont_loop);
    lv_obj_set_pos(ui->Infinite_loop_page_4, -248, 0);
    lv_obj_set_size(ui->Infinite_loop_page_4, 200, 320);
    lv_obj_set_scrollbar_mode(ui->Infinite_loop_page_4, LV_SCROLLBAR_MODE_OFF);

    //Write style for Infinite_loop_page_4, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Infinite_loop_page_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Infinite_loop_page_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Infinite_loop_page_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Infinite_loop_page_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Infinite_loop_page_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Infinite_loop_page_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Infinite_loop_page_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Infinite_loop_page_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Infinite_loop_imgbtn_4
    ui->Infinite_loop_imgbtn_4 = lv_imgbtn_create(ui->Infinite_loop_page_4);
    lv_obj_add_flag(ui->Infinite_loop_imgbtn_4, LV_OBJ_FLAG_CHECKABLE);
    lv_imgbtn_set_src(ui->Infinite_loop_imgbtn_4, LV_IMGBTN_STATE_RELEASED, NULL, &_2812_alpha_150x150, NULL);
    lv_imgbtn_set_src(ui->Infinite_loop_imgbtn_4, LV_IMGBTN_STATE_PRESSED, NULL, &_2812b_alpha_150x150, NULL);
    ui->Infinite_loop_imgbtn_4_label = lv_label_create(ui->Infinite_loop_imgbtn_4);
    lv_label_set_text(ui->Infinite_loop_imgbtn_4_label, "");
    lv_label_set_long_mode(ui->Infinite_loop_imgbtn_4_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->Infinite_loop_imgbtn_4_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->Infinite_loop_imgbtn_4, 0, LV_STATE_DEFAULT);
    lv_obj_set_pos(ui->Infinite_loop_imgbtn_4, 24, 75);
    lv_obj_set_size(ui->Infinite_loop_imgbtn_4, 150, 150);

    //Write style for Infinite_loop_imgbtn_4, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_text_color(ui->Infinite_loop_imgbtn_4, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Infinite_loop_imgbtn_4, &lv_font_montserratMedium_12, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Infinite_loop_imgbtn_4, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Infinite_loop_imgbtn_4, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Infinite_loop_imgbtn_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->Infinite_loop_imgbtn_4, true, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Infinite_loop_imgbtn_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for Infinite_loop_imgbtn_4, Part: LV_PART_MAIN, State: LV_STATE_PRESSED.
    lv_obj_set_style_img_recolor_opa(ui->Infinite_loop_imgbtn_4, 0, LV_PART_MAIN|LV_STATE_PRESSED);
    lv_obj_set_style_img_opa(ui->Infinite_loop_imgbtn_4, 255, LV_PART_MAIN|LV_STATE_PRESSED);
    lv_obj_set_style_text_color(ui->Infinite_loop_imgbtn_4, lv_color_hex(0xFF33FF), LV_PART_MAIN|LV_STATE_PRESSED);
    lv_obj_set_style_text_font(ui->Infinite_loop_imgbtn_4, &lv_font_montserratMedium_12, LV_PART_MAIN|LV_STATE_PRESSED);
    lv_obj_set_style_text_opa(ui->Infinite_loop_imgbtn_4, 255, LV_PART_MAIN|LV_STATE_PRESSED);
    lv_obj_set_style_shadow_width(ui->Infinite_loop_imgbtn_4, 0, LV_PART_MAIN|LV_STATE_PRESSED);

    //Write style for Infinite_loop_imgbtn_4, Part: LV_PART_MAIN, State: LV_STATE_CHECKED.
    lv_obj_set_style_img_recolor_opa(ui->Infinite_loop_imgbtn_4, 0, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_img_opa(ui->Infinite_loop_imgbtn_4, 255, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_text_color(ui->Infinite_loop_imgbtn_4, lv_color_hex(0xFF33FF), LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_text_font(ui->Infinite_loop_imgbtn_4, &lv_font_montserratMedium_12, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_text_opa(ui->Infinite_loop_imgbtn_4, 255, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_shadow_width(ui->Infinite_loop_imgbtn_4, 0, LV_PART_MAIN|LV_STATE_CHECKED);

    //Write style for Infinite_loop_imgbtn_4, Part: LV_PART_MAIN, State: LV_IMGBTN_STATE_RELEASED.
    lv_obj_set_style_img_recolor_opa(ui->Infinite_loop_imgbtn_4, 0, LV_PART_MAIN|LV_IMGBTN_STATE_RELEASED);
    lv_obj_set_style_img_opa(ui->Infinite_loop_imgbtn_4, 255, LV_PART_MAIN|LV_IMGBTN_STATE_RELEASED);

    //Write codes Infinite_loop_page_3
    ui->Infinite_loop_page_3 = lv_obj_create(ui->Infinite_loop_cont_loop);
    lv_obj_set_pos(ui->Infinite_loop_page_3, 792, 0);
    lv_obj_set_size(ui->Infinite_loop_page_3, 200, 320);
    lv_obj_set_scrollbar_mode(ui->Infinite_loop_page_3, LV_SCROLLBAR_MODE_OFF);

    //Write style for Infinite_loop_page_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Infinite_loop_page_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Infinite_loop_page_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Infinite_loop_page_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Infinite_loop_page_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Infinite_loop_page_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Infinite_loop_page_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Infinite_loop_page_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Infinite_loop_page_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Infinite_loop_imgbtn_3
    ui->Infinite_loop_imgbtn_3 = lv_imgbtn_create(ui->Infinite_loop_page_3);
    lv_obj_add_flag(ui->Infinite_loop_imgbtn_3, LV_OBJ_FLAG_CHECKABLE);
    lv_imgbtn_set_src(ui->Infinite_loop_imgbtn_3, LV_IMGBTN_STATE_RELEASED, NULL, &_set_alpha_150x150, NULL);
    ui->Infinite_loop_imgbtn_3_label = lv_label_create(ui->Infinite_loop_imgbtn_3);
    lv_label_set_text(ui->Infinite_loop_imgbtn_3_label, "");
    lv_label_set_long_mode(ui->Infinite_loop_imgbtn_3_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->Infinite_loop_imgbtn_3_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->Infinite_loop_imgbtn_3, 0, LV_STATE_DEFAULT);
    lv_obj_set_pos(ui->Infinite_loop_imgbtn_3, 24, 75);
    lv_obj_set_size(ui->Infinite_loop_imgbtn_3, 150, 150);

    //Write style for Infinite_loop_imgbtn_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_text_color(ui->Infinite_loop_imgbtn_3, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Infinite_loop_imgbtn_3, &lv_font_montserratMedium_12, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Infinite_loop_imgbtn_3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Infinite_loop_imgbtn_3, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Infinite_loop_imgbtn_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->Infinite_loop_imgbtn_3, true, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Infinite_loop_imgbtn_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for Infinite_loop_imgbtn_3, Part: LV_PART_MAIN, State: LV_STATE_PRESSED.
    lv_obj_set_style_img_recolor_opa(ui->Infinite_loop_imgbtn_3, 0, LV_PART_MAIN|LV_STATE_PRESSED);
    lv_obj_set_style_img_opa(ui->Infinite_loop_imgbtn_3, 255, LV_PART_MAIN|LV_STATE_PRESSED);
    lv_obj_set_style_text_color(ui->Infinite_loop_imgbtn_3, lv_color_hex(0xFF33FF), LV_PART_MAIN|LV_STATE_PRESSED);
    lv_obj_set_style_text_font(ui->Infinite_loop_imgbtn_3, &lv_font_montserratMedium_12, LV_PART_MAIN|LV_STATE_PRESSED);
    lv_obj_set_style_text_opa(ui->Infinite_loop_imgbtn_3, 255, LV_PART_MAIN|LV_STATE_PRESSED);
    lv_obj_set_style_shadow_width(ui->Infinite_loop_imgbtn_3, 0, LV_PART_MAIN|LV_STATE_PRESSED);

    //Write style for Infinite_loop_imgbtn_3, Part: LV_PART_MAIN, State: LV_STATE_CHECKED.
    lv_obj_set_style_img_recolor_opa(ui->Infinite_loop_imgbtn_3, 0, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_img_opa(ui->Infinite_loop_imgbtn_3, 255, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_text_color(ui->Infinite_loop_imgbtn_3, lv_color_hex(0xFF33FF), LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_text_font(ui->Infinite_loop_imgbtn_3, &lv_font_montserratMedium_12, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_text_opa(ui->Infinite_loop_imgbtn_3, 255, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_shadow_width(ui->Infinite_loop_imgbtn_3, 0, LV_PART_MAIN|LV_STATE_CHECKED);

    //Write style for Infinite_loop_imgbtn_3, Part: LV_PART_MAIN, State: LV_IMGBTN_STATE_RELEASED.
    lv_obj_set_style_img_recolor_opa(ui->Infinite_loop_imgbtn_3, 0, LV_PART_MAIN|LV_IMGBTN_STATE_RELEASED);
    lv_obj_set_style_img_opa(ui->Infinite_loop_imgbtn_3, 255, LV_PART_MAIN|LV_IMGBTN_STATE_RELEASED);

    //Write codes Infinite_loop_page_2
    ui->Infinite_loop_page_2 = lv_obj_create(ui->Infinite_loop_cont_loop);
    lv_obj_set_pos(ui->Infinite_loop_page_2, 596, 0);
    lv_obj_set_size(ui->Infinite_loop_page_2, 200, 320);
    lv_obj_set_scrollbar_mode(ui->Infinite_loop_page_2, LV_SCROLLBAR_MODE_OFF);

    //Write style for Infinite_loop_page_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Infinite_loop_page_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Infinite_loop_page_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Infinite_loop_page_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Infinite_loop_page_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Infinite_loop_page_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Infinite_loop_page_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Infinite_loop_page_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Infinite_loop_page_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Infinite_loop_imgbtn_2
    ui->Infinite_loop_imgbtn_2 = lv_imgbtn_create(ui->Infinite_loop_page_2);
    lv_obj_add_flag(ui->Infinite_loop_imgbtn_2, LV_OBJ_FLAG_CHECKABLE);
    lv_imgbtn_set_src(ui->Infinite_loop_imgbtn_2, LV_IMGBTN_STATE_RELEASED, NULL, &_pwm_alpha_150x150, NULL);
    ui->Infinite_loop_imgbtn_2_label = lv_label_create(ui->Infinite_loop_imgbtn_2);
    lv_label_set_text(ui->Infinite_loop_imgbtn_2_label, "");
    lv_label_set_long_mode(ui->Infinite_loop_imgbtn_2_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->Infinite_loop_imgbtn_2_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->Infinite_loop_imgbtn_2, 0, LV_STATE_DEFAULT);
    lv_obj_set_pos(ui->Infinite_loop_imgbtn_2, 25, 75);
    lv_obj_set_size(ui->Infinite_loop_imgbtn_2, 150, 150);

    //Write style for Infinite_loop_imgbtn_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_text_color(ui->Infinite_loop_imgbtn_2, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Infinite_loop_imgbtn_2, &lv_font_montserratMedium_12, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Infinite_loop_imgbtn_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Infinite_loop_imgbtn_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Infinite_loop_imgbtn_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->Infinite_loop_imgbtn_2, true, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Infinite_loop_imgbtn_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for Infinite_loop_imgbtn_2, Part: LV_PART_MAIN, State: LV_STATE_PRESSED.
    lv_obj_set_style_img_recolor_opa(ui->Infinite_loop_imgbtn_2, 0, LV_PART_MAIN|LV_STATE_PRESSED);
    lv_obj_set_style_img_opa(ui->Infinite_loop_imgbtn_2, 255, LV_PART_MAIN|LV_STATE_PRESSED);
    lv_obj_set_style_text_color(ui->Infinite_loop_imgbtn_2, lv_color_hex(0xFF33FF), LV_PART_MAIN|LV_STATE_PRESSED);
    lv_obj_set_style_text_font(ui->Infinite_loop_imgbtn_2, &lv_font_montserratMedium_12, LV_PART_MAIN|LV_STATE_PRESSED);
    lv_obj_set_style_text_opa(ui->Infinite_loop_imgbtn_2, 255, LV_PART_MAIN|LV_STATE_PRESSED);
    lv_obj_set_style_shadow_width(ui->Infinite_loop_imgbtn_2, 0, LV_PART_MAIN|LV_STATE_PRESSED);

    //Write style for Infinite_loop_imgbtn_2, Part: LV_PART_MAIN, State: LV_STATE_CHECKED.
    lv_obj_set_style_img_recolor_opa(ui->Infinite_loop_imgbtn_2, 0, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_img_opa(ui->Infinite_loop_imgbtn_2, 255, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_text_color(ui->Infinite_loop_imgbtn_2, lv_color_hex(0xFF33FF), LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_text_font(ui->Infinite_loop_imgbtn_2, &lv_font_montserratMedium_12, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_text_opa(ui->Infinite_loop_imgbtn_2, 255, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_shadow_width(ui->Infinite_loop_imgbtn_2, 0, LV_PART_MAIN|LV_STATE_CHECKED);

    //Write style for Infinite_loop_imgbtn_2, Part: LV_PART_MAIN, State: LV_IMGBTN_STATE_RELEASED.
    lv_obj_set_style_img_recolor_opa(ui->Infinite_loop_imgbtn_2, 0, LV_PART_MAIN|LV_IMGBTN_STATE_RELEASED);
    lv_obj_set_style_img_opa(ui->Infinite_loop_imgbtn_2, 255, LV_PART_MAIN|LV_IMGBTN_STATE_RELEASED);

    //Write codes Infinite_loop_page_1
    ui->Infinite_loop_page_1 = lv_obj_create(ui->Infinite_loop_cont_loop);
    lv_obj_set_pos(ui->Infinite_loop_page_1, 424, 0);
    lv_obj_set_size(ui->Infinite_loop_page_1, 200, 320);
    lv_obj_set_scrollbar_mode(ui->Infinite_loop_page_1, LV_SCROLLBAR_MODE_OFF);

    //Write style for Infinite_loop_page_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Infinite_loop_page_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Infinite_loop_page_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Infinite_loop_page_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Infinite_loop_page_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Infinite_loop_page_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Infinite_loop_page_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Infinite_loop_page_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Infinite_loop_page_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Infinite_loop_imgbtn_1
    ui->Infinite_loop_imgbtn_1 = lv_imgbtn_create(ui->Infinite_loop_page_1);
    lv_obj_add_flag(ui->Infinite_loop_imgbtn_1, LV_OBJ_FLAG_CHECKABLE);
    lv_imgbtn_set_src(ui->Infinite_loop_imgbtn_1, LV_IMGBTN_STATE_RELEASED, NULL, &_g_alpha_150x150, NULL);
    ui->Infinite_loop_imgbtn_1_label = lv_label_create(ui->Infinite_loop_imgbtn_1);
    lv_label_set_text(ui->Infinite_loop_imgbtn_1_label, "");
    lv_label_set_long_mode(ui->Infinite_loop_imgbtn_1_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->Infinite_loop_imgbtn_1_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->Infinite_loop_imgbtn_1, 0, LV_STATE_DEFAULT);
    lv_obj_set_pos(ui->Infinite_loop_imgbtn_1, 25, 75);
    lv_obj_set_size(ui->Infinite_loop_imgbtn_1, 150, 150);

    //Write style for Infinite_loop_imgbtn_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_text_color(ui->Infinite_loop_imgbtn_1, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Infinite_loop_imgbtn_1, &lv_font_montserratMedium_12, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Infinite_loop_imgbtn_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Infinite_loop_imgbtn_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Infinite_loop_imgbtn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->Infinite_loop_imgbtn_1, true, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Infinite_loop_imgbtn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for Infinite_loop_imgbtn_1, Part: LV_PART_MAIN, State: LV_STATE_PRESSED.
    lv_obj_set_style_img_recolor_opa(ui->Infinite_loop_imgbtn_1, 0, LV_PART_MAIN|LV_STATE_PRESSED);
    lv_obj_set_style_img_opa(ui->Infinite_loop_imgbtn_1, 255, LV_PART_MAIN|LV_STATE_PRESSED);
    lv_obj_set_style_text_color(ui->Infinite_loop_imgbtn_1, lv_color_hex(0xFF33FF), LV_PART_MAIN|LV_STATE_PRESSED);
    lv_obj_set_style_text_font(ui->Infinite_loop_imgbtn_1, &lv_font_montserratMedium_12, LV_PART_MAIN|LV_STATE_PRESSED);
    lv_obj_set_style_text_opa(ui->Infinite_loop_imgbtn_1, 255, LV_PART_MAIN|LV_STATE_PRESSED);
    lv_obj_set_style_shadow_width(ui->Infinite_loop_imgbtn_1, 0, LV_PART_MAIN|LV_STATE_PRESSED);

    //Write style for Infinite_loop_imgbtn_1, Part: LV_PART_MAIN, State: LV_STATE_CHECKED.
    lv_obj_set_style_img_recolor_opa(ui->Infinite_loop_imgbtn_1, 0, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_img_opa(ui->Infinite_loop_imgbtn_1, 255, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_text_color(ui->Infinite_loop_imgbtn_1, lv_color_hex(0xFF33FF), LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_text_font(ui->Infinite_loop_imgbtn_1, &lv_font_montserratMedium_12, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_text_opa(ui->Infinite_loop_imgbtn_1, 255, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_set_style_shadow_width(ui->Infinite_loop_imgbtn_1, 0, LV_PART_MAIN|LV_STATE_CHECKED);

    //Write style for Infinite_loop_imgbtn_1, Part: LV_PART_MAIN, State: LV_IMGBTN_STATE_RELEASED.
    lv_obj_set_style_img_recolor_opa(ui->Infinite_loop_imgbtn_1, 0, LV_PART_MAIN|LV_IMGBTN_STATE_RELEASED);
    lv_obj_set_style_img_opa(ui->Infinite_loop_imgbtn_1, 255, LV_PART_MAIN|LV_IMGBTN_STATE_RELEASED);

    //Write codes Infinite_loop_digital_clock_1
    static bool Infinite_loop_digital_clock_1_timer_enabled = false;
    ui->Infinite_loop_digital_clock_1 = lv_dclock_create(ui->Infinite_loop, "0:00:01");
    if (!Infinite_loop_digital_clock_1_timer_enabled) {
        lv_timer_create(Infinite_loop_digital_clock_1_timer, 1000, NULL);
        Infinite_loop_digital_clock_1_timer_enabled = true;
    }
    lv_obj_set_pos(ui->Infinite_loop_digital_clock_1, 190, 0);
    lv_obj_set_size(ui->Infinite_loop_digital_clock_1, 100, 30);

    //Write style for Infinite_loop_digital_clock_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_radius(ui->Infinite_loop_digital_clock_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Infinite_loop_digital_clock_1, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Infinite_loop_digital_clock_1, &lv_font_montserratMedium_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Infinite_loop_digital_clock_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Infinite_loop_digital_clock_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Infinite_loop_digital_clock_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Infinite_loop_digital_clock_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Infinite_loop_digital_clock_1, 7, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Infinite_loop_digital_clock_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Infinite_loop_digital_clock_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Infinite_loop_digital_clock_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Infinite_loop_digital_clock_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Infinite_loop_label_1
    ui->Infinite_loop_label_1 = lv_label_create(ui->Infinite_loop);
    lv_label_set_text(ui->Infinite_loop_label_1, "电池电压         V");
    lv_label_set_long_mode(ui->Infinite_loop_label_1, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->Infinite_loop_label_1, 336, 0);
    lv_obj_set_size(ui->Infinite_loop_label_1, 141, 24);

    //Write style for Infinite_loop_label_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Infinite_loop_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Infinite_loop_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Infinite_loop_label_1, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Infinite_loop_label_1, &lv_font_FangZhengKaiTi_GBK_18, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Infinite_loop_label_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Infinite_loop_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Infinite_loop_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Infinite_loop_label_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Infinite_loop_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Infinite_loop_label_1, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Infinite_loop_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Infinite_loop_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Infinite_loop_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Infinite_loop_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes Infinite_loop_label_2
    ui->Infinite_loop_label_2 = lv_label_create(ui->Infinite_loop);
    lv_label_set_text(ui->Infinite_loop_label_2, "0.00");
    lv_label_set_long_mode(ui->Infinite_loop_label_2, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->Infinite_loop_label_2, 415, 6);
    lv_obj_set_size(ui->Infinite_loop_label_2, 43, 16);

    //Write style for Infinite_loop_label_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->Infinite_loop_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->Infinite_loop_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->Infinite_loop_label_2, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->Infinite_loop_label_2, &lv_font_montserratMedium_18, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->Infinite_loop_label_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->Infinite_loop_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->Infinite_loop_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->Infinite_loop_label_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->Infinite_loop_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->Infinite_loop_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->Infinite_loop_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->Infinite_loop_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->Infinite_loop_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->Infinite_loop_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of Infinite_loop.


    //Update current screen layout.
    lv_obj_update_layout(ui->Infinite_loop);

    //Init events for screen.
    events_init_Infinite_loop(ui);
}
