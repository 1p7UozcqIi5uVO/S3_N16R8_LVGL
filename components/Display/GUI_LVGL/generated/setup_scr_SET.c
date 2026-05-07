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



int SET_digital_clock_1_min_value = 0;
int SET_digital_clock_1_hour_value = 0;
int SET_digital_clock_1_sec_value = 1;
void setup_scr_SET(lv_ui *ui)
{
    //Write codes SET
    ui->SET = lv_obj_create(NULL);
    lv_obj_set_size(ui->SET, 480, 320);
    lv_obj_set_scrollbar_mode(ui->SET, LV_SCROLLBAR_MODE_OFF);

    //Write style for SET, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->SET, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->SET, lv_color_hex(0x484c4c), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->SET, LV_GRAD_DIR_VER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_color(ui->SET, lv_color_hex(0x1b1b1b), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_main_stop(ui->SET, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_stop(ui->SET, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes SET_menu_1
    ui->SET_menu_1 = lv_menu_create(ui->SET);

    //Create sidebar page for menu SET_menu_1
    ui->SET_menu_1_sidebar_page = lv_menu_page_create(ui->SET_menu_1, "设置");
    lv_menu_set_sidebar_page(ui->SET_menu_1, ui->SET_menu_1_sidebar_page);
    lv_obj_set_scrollbar_mode(ui->SET_menu_1_sidebar_page, LV_SCROLLBAR_MODE_OFF);

    //Create subpage for SET_menu_1
    ui->SET_menu_1_subpage_1 = lv_menu_page_create(ui->SET_menu_1, NULL);
    ui->SET_menu_1_cont_1 = lv_menu_cont_create(ui->SET_menu_1_sidebar_page);
    ui->SET_menu_1_label_1 = lv_label_create(ui->SET_menu_1_cont_1);
    lv_label_set_text(ui->SET_menu_1_label_1, "基础设置");
    lv_obj_set_size(ui->SET_menu_1_label_1, LV_PCT(100), LV_SIZE_CONTENT);
    lv_obj_set_scrollbar_mode(ui->SET_menu_1_subpage_1, LV_SCROLLBAR_MODE_OFF);
    lv_menu_set_load_page_event(ui->SET_menu_1, ui->SET_menu_1_cont_1, ui->SET_menu_1_subpage_1);

    //Create subpage for SET_menu_1
    ui->SET_menu_1_subpage_2 = lv_menu_page_create(ui->SET_menu_1, NULL);
    ui->SET_menu_1_cont_2 = lv_menu_cont_create(ui->SET_menu_1_sidebar_page);
    ui->SET_menu_1_label_2 = lv_label_create(ui->SET_menu_1_cont_2);
    lv_label_set_text(ui->SET_menu_1_label_2, "WIFI");
    lv_obj_set_size(ui->SET_menu_1_label_2, LV_PCT(100), LV_SIZE_CONTENT);
    lv_obj_set_scrollbar_mode(ui->SET_menu_1_subpage_2, LV_SCROLLBAR_MODE_OFF);
    lv_menu_set_load_page_event(ui->SET_menu_1, ui->SET_menu_1_cont_2, ui->SET_menu_1_subpage_2);

    //Create subpage for SET_menu_1
    ui->SET_menu_1_subpage_3 = lv_menu_page_create(ui->SET_menu_1, NULL);
    ui->SET_menu_1_cont_3 = lv_menu_cont_create(ui->SET_menu_1_sidebar_page);
    ui->SET_menu_1_label_3 = lv_label_create(ui->SET_menu_1_cont_3);
    lv_label_set_text(ui->SET_menu_1_label_3, "时间校准");
    lv_obj_set_size(ui->SET_menu_1_label_3, LV_PCT(100), LV_SIZE_CONTENT);
    lv_obj_set_scrollbar_mode(ui->SET_menu_1_subpage_3, LV_SCROLLBAR_MODE_OFF);
    lv_menu_set_load_page_event(ui->SET_menu_1, ui->SET_menu_1_cont_3, ui->SET_menu_1_subpage_3);

    //Create subpage for SET_menu_1
    ui->SET_menu_1_subpage_4 = lv_menu_page_create(ui->SET_menu_1, NULL);
    ui->SET_menu_1_cont_4 = lv_menu_cont_create(ui->SET_menu_1_sidebar_page);
    ui->SET_menu_1_label_4 = lv_label_create(ui->SET_menu_1_cont_4);
    lv_label_set_text(ui->SET_menu_1_label_4, "item_2");
    lv_obj_set_size(ui->SET_menu_1_label_4, LV_PCT(100), LV_SIZE_CONTENT);
    lv_obj_set_scrollbar_mode(ui->SET_menu_1_subpage_4, LV_SCROLLBAR_MODE_OFF);
    lv_menu_set_load_page_event(ui->SET_menu_1, ui->SET_menu_1_cont_4, ui->SET_menu_1_subpage_4);

    //Create subpage for SET_menu_1
    ui->SET_menu_1_subpage_5 = lv_menu_page_create(ui->SET_menu_1, NULL);
    ui->SET_menu_1_cont_5 = lv_menu_cont_create(ui->SET_menu_1_sidebar_page);
    ui->SET_menu_1_label_5 = lv_label_create(ui->SET_menu_1_cont_5);
    lv_label_set_text(ui->SET_menu_1_label_5, "item_3");
    lv_obj_set_size(ui->SET_menu_1_label_5, LV_PCT(100), LV_SIZE_CONTENT);
    lv_obj_set_scrollbar_mode(ui->SET_menu_1_subpage_5, LV_SCROLLBAR_MODE_OFF);
    lv_menu_set_load_page_event(ui->SET_menu_1, ui->SET_menu_1_cont_5, ui->SET_menu_1_subpage_5);

    //Create subpage for SET_menu_1
    ui->SET_menu_1_subpage_6 = lv_menu_page_create(ui->SET_menu_1, NULL);
    ui->SET_menu_1_cont_6 = lv_menu_cont_create(ui->SET_menu_1_sidebar_page);
    ui->SET_menu_1_label_6 = lv_label_create(ui->SET_menu_1_cont_6);
    lv_label_set_text(ui->SET_menu_1_label_6, "item_4");
    lv_obj_set_size(ui->SET_menu_1_label_6, LV_PCT(100), LV_SIZE_CONTENT);
    lv_obj_set_scrollbar_mode(ui->SET_menu_1_subpage_6, LV_SCROLLBAR_MODE_OFF);
    lv_menu_set_load_page_event(ui->SET_menu_1, ui->SET_menu_1_cont_6, ui->SET_menu_1_subpage_6);

    //Create subpage for SET_menu_1
    ui->SET_menu_1_subpage_7 = lv_menu_page_create(ui->SET_menu_1, NULL);
    ui->SET_menu_1_cont_7 = lv_menu_cont_create(ui->SET_menu_1_sidebar_page);
    ui->SET_menu_1_label_7 = lv_label_create(ui->SET_menu_1_cont_7);
    lv_label_set_text(ui->SET_menu_1_label_7, "固件升级");
    lv_obj_set_size(ui->SET_menu_1_label_7, LV_PCT(100), LV_SIZE_CONTENT);
    lv_obj_set_scrollbar_mode(ui->SET_menu_1_subpage_7, LV_SCROLLBAR_MODE_OFF);
    lv_menu_set_load_page_event(ui->SET_menu_1, ui->SET_menu_1_cont_7, ui->SET_menu_1_subpage_7);
    lv_event_send(ui->SET_menu_1_cont_1, LV_EVENT_CLICKED, NULL);
    lv_obj_set_pos(ui->SET_menu_1, 0, 40);
    lv_obj_set_size(ui->SET_menu_1, 480, 280);
    lv_obj_set_scrollbar_mode(ui->SET_menu_1, LV_SCROLLBAR_MODE_OFF);

    //Write style for SET_menu_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->SET_menu_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->SET_menu_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->SET_menu_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style state: LV_STATE_DEFAULT for &style_SET_menu_1_extra_sidebar_page_main_default
    static lv_style_t style_SET_menu_1_extra_sidebar_page_main_default;
    ui_init_style(&style_SET_menu_1_extra_sidebar_page_main_default);

    lv_style_set_bg_opa(&style_SET_menu_1_extra_sidebar_page_main_default, 255);
    lv_style_set_bg_color(&style_SET_menu_1_extra_sidebar_page_main_default, lv_color_hex(0xdaf2f8));
    lv_style_set_bg_grad_dir(&style_SET_menu_1_extra_sidebar_page_main_default, LV_GRAD_DIR_NONE);
    lv_style_set_radius(&style_SET_menu_1_extra_sidebar_page_main_default, 0);
    lv_obj_add_style(ui->SET_menu_1_sidebar_page, &style_SET_menu_1_extra_sidebar_page_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style state: LV_STATE_DEFAULT for &style_SET_menu_1_extra_option_btns_main_default
    static lv_style_t style_SET_menu_1_extra_option_btns_main_default;
    ui_init_style(&style_SET_menu_1_extra_option_btns_main_default);

    lv_style_set_text_color(&style_SET_menu_1_extra_option_btns_main_default, lv_color_hex(0x151212));
    lv_style_set_text_font(&style_SET_menu_1_extra_option_btns_main_default, &lv_font_montserratMedium_12);
    lv_style_set_text_opa(&style_SET_menu_1_extra_option_btns_main_default, 255);
    lv_style_set_text_align(&style_SET_menu_1_extra_option_btns_main_default, LV_TEXT_ALIGN_CENTER);
    lv_style_set_pad_top(&style_SET_menu_1_extra_option_btns_main_default, 10);
    lv_style_set_pad_bottom(&style_SET_menu_1_extra_option_btns_main_default, 10);
    lv_obj_add_style(ui->SET_menu_1_cont_7, &style_SET_menu_1_extra_option_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_add_style(ui->SET_menu_1_cont_6, &style_SET_menu_1_extra_option_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_add_style(ui->SET_menu_1_cont_5, &style_SET_menu_1_extra_option_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_add_style(ui->SET_menu_1_cont_4, &style_SET_menu_1_extra_option_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_add_style(ui->SET_menu_1_cont_3, &style_SET_menu_1_extra_option_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_add_style(ui->SET_menu_1_cont_2, &style_SET_menu_1_extra_option_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_add_style(ui->SET_menu_1_cont_1, &style_SET_menu_1_extra_option_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style state: LV_STATE_CHECKED for &style_SET_menu_1_extra_option_btns_main_checked
    static lv_style_t style_SET_menu_1_extra_option_btns_main_checked;
    ui_init_style(&style_SET_menu_1_extra_option_btns_main_checked);

    lv_style_set_text_color(&style_SET_menu_1_extra_option_btns_main_checked, lv_color_hex(0x9ab700));
    lv_style_set_text_font(&style_SET_menu_1_extra_option_btns_main_checked, &lv_font_montserratMedium_12);
    lv_style_set_text_opa(&style_SET_menu_1_extra_option_btns_main_checked, 255);
    lv_style_set_text_align(&style_SET_menu_1_extra_option_btns_main_checked, LV_TEXT_ALIGN_CENTER);
    lv_style_set_border_width(&style_SET_menu_1_extra_option_btns_main_checked, 0);
    lv_style_set_radius(&style_SET_menu_1_extra_option_btns_main_checked, 0);
    lv_style_set_bg_opa(&style_SET_menu_1_extra_option_btns_main_checked, 60);
    lv_style_set_bg_color(&style_SET_menu_1_extra_option_btns_main_checked, lv_color_hex(0x00e0b8));
    lv_style_set_bg_grad_dir(&style_SET_menu_1_extra_option_btns_main_checked, LV_GRAD_DIR_NONE);
    lv_obj_add_style(ui->SET_menu_1_cont_7, &style_SET_menu_1_extra_option_btns_main_checked, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_add_style(ui->SET_menu_1_cont_6, &style_SET_menu_1_extra_option_btns_main_checked, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_add_style(ui->SET_menu_1_cont_5, &style_SET_menu_1_extra_option_btns_main_checked, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_add_style(ui->SET_menu_1_cont_4, &style_SET_menu_1_extra_option_btns_main_checked, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_add_style(ui->SET_menu_1_cont_3, &style_SET_menu_1_extra_option_btns_main_checked, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_add_style(ui->SET_menu_1_cont_2, &style_SET_menu_1_extra_option_btns_main_checked, LV_PART_MAIN|LV_STATE_CHECKED);
    lv_obj_add_style(ui->SET_menu_1_cont_1, &style_SET_menu_1_extra_option_btns_main_checked, LV_PART_MAIN|LV_STATE_CHECKED);

    //Write style state: LV_STATE_DEFAULT for &style_SET_menu_1_extra_main_title_main_default
    static lv_style_t style_SET_menu_1_extra_main_title_main_default;
    ui_init_style(&style_SET_menu_1_extra_main_title_main_default);

    lv_style_set_text_color(&style_SET_menu_1_extra_main_title_main_default, lv_color_hex(0x41485a));
    lv_style_set_text_font(&style_SET_menu_1_extra_main_title_main_default, &lv_font_montserratMedium_12);
    lv_style_set_text_opa(&style_SET_menu_1_extra_main_title_main_default, 255);
    lv_style_set_text_align(&style_SET_menu_1_extra_main_title_main_default, LV_TEXT_ALIGN_CENTER);
    lv_style_set_bg_opa(&style_SET_menu_1_extra_main_title_main_default, 255);
    lv_style_set_bg_color(&style_SET_menu_1_extra_main_title_main_default, lv_color_hex(0xffffff));
    lv_style_set_bg_grad_dir(&style_SET_menu_1_extra_main_title_main_default, LV_GRAD_DIR_NONE);
    lv_style_set_pad_top(&style_SET_menu_1_extra_main_title_main_default, 0);
    lv_style_set_pad_bottom(&style_SET_menu_1_extra_main_title_main_default, 0);
    lv_menu_t * SET_menu_1_menu= (lv_menu_t *)ui->SET_menu_1;
    lv_obj_t * SET_menu_1_title = SET_menu_1_menu->sidebar_header_title;
    lv_obj_set_size(SET_menu_1_title, LV_PCT(100), LV_SIZE_CONTENT);
    lv_obj_add_style(lv_menu_get_sidebar_header(ui->SET_menu_1), &style_SET_menu_1_extra_main_title_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);



    //Write codes SET_cont_1
    ui->SET_cont_1 = lv_obj_create(ui->SET_menu_1_subpage_1);
    lv_obj_set_pos(ui->SET_cont_1, -391, 267);
    lv_obj_set_size(ui->SET_cont_1, 340, 250);
    lv_obj_set_scrollbar_mode(ui->SET_cont_1, LV_SCROLLBAR_MODE_OFF);

    //Write style for SET_cont_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->SET_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->SET_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->SET_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->SET_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->SET_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->SET_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->SET_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->SET_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes SET_label_2
    ui->SET_label_2 = lv_label_create(ui->SET_cont_1);
    lv_label_set_text(ui->SET_label_2, "屏幕亮度          %");
    lv_label_set_long_mode(ui->SET_label_2, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->SET_label_2, 36, 140);
    lv_obj_set_size(ui->SET_label_2, 251, 37);

    //Write style for SET_label_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->SET_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->SET_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->SET_label_2, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->SET_label_2, &lv_font_FangZhengKaiTi_GBK_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->SET_label_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->SET_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->SET_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->SET_label_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->SET_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->SET_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->SET_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->SET_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->SET_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->SET_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes SET_slider_1
    ui->SET_slider_1 = lv_slider_create(ui->SET_cont_1);
    lv_slider_set_range(ui->SET_slider_1, 10, 100);
    lv_slider_set_mode(ui->SET_slider_1, LV_SLIDER_MODE_NORMAL);
    lv_slider_set_value(ui->SET_slider_1, 100, LV_ANIM_OFF);
    lv_obj_set_pos(ui->SET_slider_1, 65, 191);
    lv_obj_set_size(ui->SET_slider_1, 200, 20);

    //Write style for SET_slider_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->SET_slider_1, 60, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->SET_slider_1, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->SET_slider_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->SET_slider_1, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui->SET_slider_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->SET_slider_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for SET_slider_1, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->SET_slider_1, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->SET_slider_1, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->SET_slider_1, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->SET_slider_1, 8, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for SET_slider_1, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->SET_slider_1, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->SET_slider_1, lv_color_hex(0x2195f6), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->SET_slider_1, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->SET_slider_1, 8, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes SET_label_1
    ui->SET_label_1 = lv_label_create(ui->SET_cont_1);
    lv_label_set_text(ui->SET_label_1, "100");
    lv_label_set_long_mode(ui->SET_label_1, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->SET_label_1, 174, 140);
    lv_obj_set_size(ui->SET_label_1, 60, 40);

    //Write style for SET_label_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->SET_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->SET_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->SET_label_1, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->SET_label_1, &lv_font_montserratMedium_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->SET_label_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->SET_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->SET_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->SET_label_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->SET_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->SET_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->SET_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->SET_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->SET_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->SET_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes SET_buzzer
    ui->SET_buzzer = lv_switch_create(ui->SET_cont_1);
    lv_obj_set_pos(ui->SET_buzzer, 215, 84);
    lv_obj_set_size(ui->SET_buzzer, 60, 40);

    //Write style for SET_buzzer, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->SET_buzzer, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->SET_buzzer, lv_color_hex(0xe6e2e6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->SET_buzzer, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->SET_buzzer, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->SET_buzzer, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->SET_buzzer, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for SET_buzzer, Part: LV_PART_INDICATOR, State: LV_STATE_CHECKED.
    lv_obj_set_style_bg_opa(ui->SET_buzzer, 255, LV_PART_INDICATOR|LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui->SET_buzzer, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_CHECKED);
    lv_obj_set_style_bg_grad_dir(ui->SET_buzzer, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_CHECKED);
    lv_obj_set_style_border_width(ui->SET_buzzer, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);

    //Write style for SET_buzzer, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->SET_buzzer, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->SET_buzzer, lv_color_hex(0xffffff), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->SET_buzzer, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->SET_buzzer, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->SET_buzzer, 10, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes SET_vibration
    ui->SET_vibration = lv_switch_create(ui->SET_cont_1);
    lv_obj_set_pos(ui->SET_vibration, 53, 84);
    lv_obj_set_size(ui->SET_vibration, 60, 40);

    //Write style for SET_vibration, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->SET_vibration, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->SET_vibration, lv_color_hex(0xe6e2e6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->SET_vibration, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->SET_vibration, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->SET_vibration, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->SET_vibration, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for SET_vibration, Part: LV_PART_INDICATOR, State: LV_STATE_CHECKED.
    lv_obj_set_style_bg_opa(ui->SET_vibration, 255, LV_PART_INDICATOR|LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui->SET_vibration, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_CHECKED);
    lv_obj_set_style_bg_grad_dir(ui->SET_vibration, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_CHECKED);
    lv_obj_set_style_border_width(ui->SET_vibration, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);

    //Write style for SET_vibration, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->SET_vibration, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->SET_vibration, lv_color_hex(0xffffff), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->SET_vibration, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->SET_vibration, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->SET_vibration, 10, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes SET_label_6
    ui->SET_label_6 = lv_label_create(ui->SET_cont_1);
    lv_label_set_text(ui->SET_label_6, "震动");
    lv_label_set_long_mode(ui->SET_label_6, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->SET_label_6, 33, 35);
    lv_obj_set_size(ui->SET_label_6, 100, 32);

    //Write style for SET_label_6, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->SET_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->SET_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->SET_label_6, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->SET_label_6, &lv_font_FangZhengKaiTi_GBK_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->SET_label_6, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->SET_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->SET_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->SET_label_6, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->SET_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->SET_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->SET_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->SET_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->SET_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->SET_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes SET_label_7
    ui->SET_label_7 = lv_label_create(ui->SET_cont_1);
    lv_label_set_text(ui->SET_label_7, "蜂鸣器");
    lv_label_set_long_mode(ui->SET_label_7, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->SET_label_7, 195, 35);
    lv_obj_set_size(ui->SET_label_7, 100, 32);

    //Write style for SET_label_7, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->SET_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->SET_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->SET_label_7, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->SET_label_7, &lv_font_FangZhengKaiTi_GBK_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->SET_label_7, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->SET_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->SET_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->SET_label_7, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->SET_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->SET_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->SET_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->SET_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->SET_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->SET_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);



    //Write codes SET_cont_2
    ui->SET_cont_2 = lv_obj_create(ui->SET_menu_1_subpage_2);
    lv_obj_set_pos(ui->SET_cont_2, 0, 0);
    lv_obj_set_size(ui->SET_cont_2, 340, 250);
    lv_obj_set_scrollbar_mode(ui->SET_cont_2, LV_SCROLLBAR_MODE_OFF);

    //Write style for SET_cont_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->SET_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->SET_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->SET_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->SET_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->SET_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->SET_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->SET_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->SET_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes SET_label_4
    ui->SET_label_4 = lv_label_create(ui->SET_cont_2);
    lv_label_set_text(ui->SET_label_4, "wifi名称");
    lv_label_set_long_mode(ui->SET_label_4, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->SET_label_4, 26, 57);
    lv_obj_set_size(ui->SET_label_4, 116, 33);

    //Write style for SET_label_4, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->SET_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->SET_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->SET_label_4, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->SET_label_4, &lv_font_FangZhengKaiTi_GBK_18, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->SET_label_4, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->SET_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->SET_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->SET_label_4, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->SET_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->SET_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->SET_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->SET_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->SET_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->SET_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);



    //Write codes SET_cont_3
    ui->SET_cont_3 = lv_obj_create(ui->SET_menu_1_subpage_3);
    lv_obj_set_pos(ui->SET_cont_3, -388, 243);
    lv_obj_set_size(ui->SET_cont_3, 340, 250);
    lv_obj_set_scrollbar_mode(ui->SET_cont_3, LV_SCROLLBAR_MODE_OFF);

    //Write style for SET_cont_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->SET_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->SET_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->SET_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->SET_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->SET_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->SET_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->SET_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->SET_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes SET_btn_2
    ui->SET_btn_2 = lv_btn_create(ui->SET_cont_3);
    ui->SET_btn_2_label = lv_label_create(ui->SET_btn_2);
    lv_label_set_text(ui->SET_btn_2_label, "确认设置");
    lv_label_set_long_mode(ui->SET_btn_2_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->SET_btn_2_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->SET_btn_2, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->SET_btn_2_label, LV_PCT(100));
    lv_obj_set_pos(ui->SET_btn_2, 190, 183);
    lv_obj_set_size(ui->SET_btn_2, 120, 50);

    //Write style for SET_btn_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->SET_btn_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->SET_btn_2, lv_color_hex(0x143247), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->SET_btn_2, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->SET_btn_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->SET_btn_2, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->SET_btn_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->SET_btn_2, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->SET_btn_2, &lv_font_FangZhengKaiTi_GBK_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->SET_btn_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->SET_btn_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes SET_digital_clock_1
    static bool SET_digital_clock_1_timer_enabled = false;
    ui->SET_digital_clock_1 = lv_dclock_create(ui->SET_cont_3, "0:00:01");
    if (!SET_digital_clock_1_timer_enabled) {
        lv_timer_create(SET_digital_clock_1_timer, 1000, NULL);
        SET_digital_clock_1_timer_enabled = true;
    }
    lv_obj_set_pos(ui->SET_digital_clock_1, 105, 21);
    lv_obj_set_size(ui->SET_digital_clock_1, 140, 42);

    //Write style for SET_digital_clock_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_radius(ui->SET_digital_clock_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->SET_digital_clock_1, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->SET_digital_clock_1, &lv_font_montserratMedium_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->SET_digital_clock_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->SET_digital_clock_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->SET_digital_clock_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->SET_digital_clock_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->SET_digital_clock_1, 7, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->SET_digital_clock_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->SET_digital_clock_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->SET_digital_clock_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->SET_digital_clock_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes SET_btn_3
    ui->SET_btn_3 = lv_btn_create(ui->SET_cont_3);
    ui->SET_btn_3_label = lv_label_create(ui->SET_btn_3);
    lv_label_set_text(ui->SET_btn_3_label, "网络校准");
    lv_label_set_long_mode(ui->SET_btn_3_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->SET_btn_3_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->SET_btn_3, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->SET_btn_3_label, LV_PCT(100));
    lv_obj_set_pos(ui->SET_btn_3, 37, 184);
    lv_obj_set_size(ui->SET_btn_3, 120, 50);

    //Write style for SET_btn_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->SET_btn_3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->SET_btn_3, lv_color_hex(0x143247), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->SET_btn_3, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->SET_btn_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->SET_btn_3, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->SET_btn_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->SET_btn_3, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->SET_btn_3, &lv_font_FangZhengKaiTi_GBK_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->SET_btn_3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->SET_btn_3, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes SET_roller_1
    ui->SET_roller_1 = lv_roller_create(ui->SET_cont_3);
    lv_roller_set_options(ui->SET_roller_1, "1\n2\n3\n4\n5\n6\n7\n8\n9\n10\n11\n12\n13\n14\n15\n16\n17\n18\n19\n20\n21\n22\n23\n0", LV_ROLLER_MODE_INFINITE);
    lv_obj_set_pos(ui->SET_roller_1, 47, 78);
    lv_obj_set_width(ui->SET_roller_1, 100);

    //Write style for SET_roller_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_radius(ui->SET_roller_1, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->SET_roller_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->SET_roller_1, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->SET_roller_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->SET_roller_1, lv_color_hex(0x333333), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->SET_roller_1, &lv_font_montserratMedium_12, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->SET_roller_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->SET_roller_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->SET_roller_1, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->SET_roller_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->SET_roller_1, lv_color_hex(0xe6e6e6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->SET_roller_1, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->SET_roller_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->SET_roller_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->SET_roller_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for SET_roller_1, Part: LV_PART_SELECTED, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->SET_roller_1, 255, LV_PART_SELECTED|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->SET_roller_1, lv_color_hex(0x2195f6), LV_PART_SELECTED|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->SET_roller_1, LV_GRAD_DIR_NONE, LV_PART_SELECTED|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->SET_roller_1, lv_color_hex(0xFFFFFF), LV_PART_SELECTED|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->SET_roller_1, &lv_font_montserratMedium_12, LV_PART_SELECTED|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->SET_roller_1, 255, LV_PART_SELECTED|LV_STATE_DEFAULT);

    lv_roller_set_visible_row_count(ui->SET_roller_1, 3);
    //Write codes SET_roller_2
    ui->SET_roller_2 = lv_roller_create(ui->SET_cont_3);
    lv_roller_set_options(ui->SET_roller_2, "0\n2\n4\n6\n8\n10\n12\n14\n16\n18\n20\n22\n24\n26\n28\n30\n32\n34\n36\n38\n40\n42\n44\n46\n48\n50\n52\n54\n56\n58", LV_ROLLER_MODE_INFINITE);
    lv_obj_set_pos(ui->SET_roller_2, 200, 78);
    lv_obj_set_width(ui->SET_roller_2, 100);

    //Write style for SET_roller_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_radius(ui->SET_roller_2, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->SET_roller_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->SET_roller_2, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->SET_roller_2, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->SET_roller_2, lv_color_hex(0x333333), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->SET_roller_2, &lv_font_montserratMedium_12, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->SET_roller_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->SET_roller_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->SET_roller_2, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->SET_roller_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->SET_roller_2, lv_color_hex(0xe6e6e6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->SET_roller_2, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->SET_roller_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->SET_roller_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->SET_roller_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for SET_roller_2, Part: LV_PART_SELECTED, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->SET_roller_2, 255, LV_PART_SELECTED|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->SET_roller_2, lv_color_hex(0x2195f6), LV_PART_SELECTED|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->SET_roller_2, LV_GRAD_DIR_NONE, LV_PART_SELECTED|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->SET_roller_2, lv_color_hex(0xFFFFFF), LV_PART_SELECTED|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->SET_roller_2, &lv_font_montserratMedium_12, LV_PART_SELECTED|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->SET_roller_2, 255, LV_PART_SELECTED|LV_STATE_DEFAULT);

    lv_roller_set_visible_row_count(ui->SET_roller_2, 3);








    //Write codes SET_back
    ui->SET_back = lv_btn_create(ui->SET);
    ui->SET_back_label = lv_label_create(ui->SET_back);
    lv_label_set_text(ui->SET_back_label, "返回主页");
    lv_label_set_long_mode(ui->SET_back_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->SET_back_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->SET_back, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->SET_back_label, LV_PCT(100));
    lv_obj_set_pos(ui->SET_back, 0, 0);
    lv_obj_set_size(ui->SET_back, 100, 50);

    //Write style for SET_back, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->SET_back, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->SET_back, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->SET_back, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->SET_back, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->SET_back, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->SET_back, &lv_font_FangZhengKaiTi_GBK_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->SET_back, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->SET_back, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes SET_txt
    ui->SET_txt = lv_label_create(ui->SET);
    lv_label_set_text(ui->SET_txt, "字体预加载,要不然会乱码,这样做方便,从代码改麻烦\n屏幕亮度,固件升级,设置,时间校准,基础设置,校准确认");
    lv_label_set_long_mode(ui->SET_txt, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->SET_txt, 334, 289);
    lv_obj_set_size(ui->SET_txt, 136, 19);

    //Write style for SET_txt, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->SET_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->SET_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->SET_txt, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->SET_txt, &lv_font_FangZhengKaiTi_GBK_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->SET_txt, 249, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->SET_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->SET_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->SET_txt, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->SET_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->SET_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->SET_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->SET_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->SET_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->SET_txt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of SET.


    //Update current screen layout.
    lv_obj_update_layout(ui->SET);

    //Init events for screen.
    events_init_SET(ui);
}
