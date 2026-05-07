/*
* Copyright 2026 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#include "events_init.h"
#include <stdio.h>
#include "lvgl.h"

#if LV_USE_GUIDER_SIMULATOR && LV_USE_FREEMASTER
#include "freemaster_client.h"
#endif


static void Infinite_loop_imgbtn_5_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.mechanical_arm, guider_ui.mechanical_arm_del, &guider_ui.Infinite_loop_del, setup_scr_mechanical_arm, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, true, false);
        break;
    }
    default:
        break;
    }
}

static void Infinite_loop_imgbtn_4_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.ws2812b, guider_ui.ws2812b_del, &guider_ui.Infinite_loop_del, setup_scr_ws2812b, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, true, false);
        break;
    }
    default:
        break;
    }
}

static void Infinite_loop_imgbtn_3_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.SET, guider_ui.SET_del, &guider_ui.Infinite_loop_del, setup_scr_SET, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, false, false);
        break;
    }
    default:
        break;
    }
}

static void Infinite_loop_imgbtn_2_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.PWM_k, guider_ui.PWM_k_del, &guider_ui.Infinite_loop_del, setup_scr_PWM_k, LV_SCR_LOAD_ANIM_NONE, 200, 200, true, false);
        break;
    }
    default:
        break;
    }
}

static void Infinite_loop_imgbtn_1_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.remote_control_car, guider_ui.remote_control_car_del, &guider_ui.Infinite_loop_del, setup_scr_remote_control_car, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, true, false);
        break;
    }
    default:
        break;
    }
}

void events_init_Infinite_loop (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->Infinite_loop_imgbtn_5, Infinite_loop_imgbtn_5_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->Infinite_loop_imgbtn_4, Infinite_loop_imgbtn_4_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->Infinite_loop_imgbtn_3, Infinite_loop_imgbtn_3_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->Infinite_loop_imgbtn_2, Infinite_loop_imgbtn_2_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->Infinite_loop_imgbtn_1, Infinite_loop_imgbtn_1_event_handler, LV_EVENT_ALL, ui);
}

static void ws2812b_btn_1_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.Infinite_loop, guider_ui.Infinite_loop_del, &guider_ui.ws2812b_del, setup_scr_Infinite_loop, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, false, false);
        break;
    }
    default:
        break;
    }
}

void events_init_ws2812b (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->ws2812b_btn_1, ws2812b_btn_1_event_handler, LV_EVENT_ALL, ui);
}

static void SET_back_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.Infinite_loop, guider_ui.Infinite_loop_del, &guider_ui.SET_del, setup_scr_Infinite_loop, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, false, false);
        break;
    }
    default:
        break;
    }
}

void events_init_SET (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->SET_back, SET_back_event_handler, LV_EVENT_ALL, ui);
}

static void mechanical_arm_btn_1_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.Infinite_loop, guider_ui.Infinite_loop_del, &guider_ui.mechanical_arm_del, setup_scr_Infinite_loop, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, true, false);
        break;
    }
    default:
        break;
    }
}

void events_init_mechanical_arm (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->mechanical_arm_btn_1, mechanical_arm_btn_1_event_handler, LV_EVENT_ALL, ui);
}

static void PWM_k_btn_1_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.Infinite_loop, guider_ui.Infinite_loop_del, &guider_ui.PWM_k_del, setup_scr_Infinite_loop, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, true, true);
        break;
    }
    default:
        break;
    }
}

void events_init_PWM_k (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->PWM_k_btn_1, PWM_k_btn_1_event_handler, LV_EVENT_ALL, ui);
}

static void remote_control_car_btn_1_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.Infinite_loop, guider_ui.Infinite_loop_del, &guider_ui.remote_control_car_del, setup_scr_Infinite_loop, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, true, false);
        break;
    }
    default:
        break;
    }
}

void events_init_remote_control_car (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->remote_control_car_btn_1, remote_control_car_btn_1_event_handler, LV_EVENT_ALL, ui);
}


void events_init(lv_ui *ui)
{

}
