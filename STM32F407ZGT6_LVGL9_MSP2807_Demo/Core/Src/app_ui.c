/**
 * @file app_ui.c
 * @brief Complete 320x240 LVGL v9.5 Interactive Case Study for STM32F407ZGT6 + MSP2807
 *
 * Tabs:
 *  [1] Hardware: Live ILI9341 ID4 (0x9341), Touch (X,Y) & Raw ADC, Backlight PWM (PB0),
 *                On-board LED0 (PF9) / LED1 (PF10) Switches
 *  [2] Obs/翻译 : Adapted directly from user's lv_port_pc_vscode-master/src/UI/user_home.c
 *                (lv_subject_t float observer + en/cn translation + noto_sans_sc_16)
 *  [3] Calib   : Live Touch Test Dot + 4-Corner Resistive Touch Calibration Wizard
 */

#include "app_ui.h"
#include "main.h"
#include "bsp_ili9341.h"
#include "bsp_xpt2046.h"
#include "lv_port_indev.h"
#include <stdio.h>

/* ==================== Global / Static State ==================== */
static lv_subject_t s_temp_subject;
static lv_obj_t *   s_lbl_touch_info = NULL;
static lv_obj_t *   s_lbl_bl_pct     = NULL;
static lv_obj_t *   s_touch_dot      = NULL;
static uint32_t     s_uptime_sec     = 0U;

/* 4-Point Calibration Overlay State */
static lv_obj_t *   s_cal_layer      = NULL;
static lv_obj_t *   s_cal_cross_h    = NULL;
static lv_obj_t *   s_cal_cross_v    = NULL;
static lv_obj_t *   s_cal_hint       = NULL;
static uint8_t      s_cal_step       = 0U;
static bool         s_cal_wait_rel   = false;
static uint16_t     s_cal_rx[4];
static uint16_t     s_cal_ry[4];

static const int32_t s_cal_target_x[4] = {20, 300, 300, 20};
static const int32_t s_cal_target_y[4] = {20, 20, 220, 220};

/* Static Translation Table (matching user_home.c + noto_sans_sc_16 glyphs) */
static const char * const s_languages[]    = {"en", "cn", NULL};
static const char * const s_tags[]         = {"Obs", "Translation", NULL};
static const char * const s_translations[] = {
    "Obs",         "观察者",
    "Translation", "翻译"
};

/* ==================== Tab 1: Hardware Control Callbacks ==================== */
static void led0_sw_cb(lv_event_t * e)
{
    lv_obj_t * sw = lv_event_get_target(e);
    bool on = lv_obj_has_state(sw, LV_STATE_CHECKED);
    /* DevEBox LED0 (PF9) is Active LOW */
    HAL_GPIO_WritePin(LED0_GPIO_Port, LED0_Pin, on ? GPIO_PIN_RESET : GPIO_PIN_SET);
    printf("[GPIO] LED0 (PF9) -> %s\r\n", on ? "ON" : "OFF");
}

static void led1_sw_cb(lv_event_t * e)
{
    lv_obj_t * sw = lv_event_get_target(e);
    bool on = lv_obj_has_state(sw, LV_STATE_CHECKED);
    /* DevEBox LED1 (PF10) is Active LOW */
    HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, on ? GPIO_PIN_RESET : GPIO_PIN_SET);
    printf("[GPIO] LED1 (PF10) -> %s\r\n", on ? "ON" : "OFF");
}

static void bl_slider_cb(lv_event_t * e)
{
    lv_obj_t * slider = lv_event_get_target(e);
    int32_t val = lv_slider_get_value(slider);
    if (val < 5) val = 5; /* Prevent turning screen completely dark by accident */
    BSP_ILI9341_SetBacklight((uint8_t)val);
    if (s_lbl_bl_pct != NULL)
    {
        lv_label_set_text_fmt(s_lbl_bl_pct, "PWM: %ld%%", (long)val);
    }
}

/* ==================== Tab 2: Observer & Translation Callbacks ==================== */
static void temp_obs_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    (void)observer;
    float pre_val = lv_subject_get_previous_float(subject);
    float cur_val = lv_subject_get_float(subject);
    printf("[Observer] temp_subject: %.1f -> %.1f C\r\n", pre_val, cur_val);
}

static void btn_temp_delta_cb(lv_event_t * e)
{
    intptr_t dir = (intptr_t)lv_event_get_user_data(e);
    float cur = lv_subject_get_float(&s_temp_subject);
    lv_subject_set_float(&s_temp_subject, cur + (float)dir);
}

static void lang_dropdown_cb(lv_event_t * e)
{
    lv_obj_t * dd = lv_event_get_target(e);
    uint32_t idx  = lv_dropdown_get_selected(dd);
    lv_translation_set_language(idx == 0U ? "en" : "cn");
}

static void lang_changed_cb(lv_event_t * e)
{
    lv_obj_t * label  = lv_event_get_target(e);
    const char * tag  = (const char *)lv_event_get_user_data(e);
    lv_label_set_text(label, lv_tr(tag));
}

/* ==================== Tab 3: 4-Corner Calibration Logic ==================== */
static void prv_move_cal_crosshair(uint8_t step)
{
    int32_t cx = s_cal_target_x[step];
    int32_t cy = s_cal_target_y[step];
    lv_obj_set_pos(s_cal_cross_h, cx - 10, cy);
    lv_obj_set_pos(s_cal_cross_v, cx, cy - 10);
    lv_label_set_text_fmt(s_cal_hint, "Tap Crosshair %u / 4\n(%ld, %ld)",
                          (unsigned)(step + 1U), (long)cx, (long)cy);
}

static void prv_finish_calibration(void)
{
    /* Determine whether panel axes are swapped relative to 320x240 landscape */
    int32_t dx_raw = (int32_t)s_cal_rx[1] - (int32_t)s_cal_rx[0];
    int32_t dy_raw = (int32_t)s_cal_ry[1] - (int32_t)s_cal_ry[0];
    int32_t abs_dx = (dx_raw >= 0) ? dx_raw : -dx_raw;
    int32_t abs_dy = (dy_raw >= 0) ? dy_raw : -dy_raw;

    xpt2046_cal_t cal;
    cal.swap_xy = (abs_dy > abs_dx);

    float s0_x, s1_x, s0_y, s2_y;
    if (cal.swap_xy)
    {
        s0_x = ((float)s_cal_ry[0] + (float)s_cal_ry[3]) * 0.5f;
        s1_x = ((float)s_cal_ry[1] + (float)s_cal_ry[2]) * 0.5f;
        s0_y = ((float)s_cal_rx[0] + (float)s_cal_rx[1]) * 0.5f;
        s2_y = ((float)s_cal_rx[3] + (float)s_cal_rx[2]) * 0.5f;
    }
    else
    {
        s0_x = ((float)s_cal_rx[0] + (float)s_cal_rx[3]) * 0.5f;
        s1_x = ((float)s_cal_rx[1] + (float)s_cal_rx[2]) * 0.5f;
        s0_y = ((float)s_cal_ry[0] + (float)s_cal_ry[1]) * 0.5f;
        s2_y = ((float)s_cal_ry[3] + (float)s_cal_ry[2]) * 0.5f;
    }

    if ((s1_x - s0_x) != 0.0f && (s2_y - s0_y) != 0.0f)
    {
        cal.xfac = (float)(s_cal_target_x[1] - s_cal_target_x[0]) / (s1_x - s0_x);
        cal.xoff = (float)s_cal_target_x[0] - cal.xfac * s0_x;
        cal.yfac = (float)(s_cal_target_y[2] - s_cal_target_y[0]) / (s2_y - s0_y);
        cal.yoff = (float)s_cal_target_y[0] - cal.yfac * s0_y;
        BSP_XPT2046_SetCalibration(&cal);

        printf("[Calib] Solved! swap_xy=%d, xfac=%.5f, xoff=%.2f, yfac=%.5f, yoff=%.2f\r\n",
               (int)cal.swap_xy, cal.xfac, cal.xoff, cal.yfac, cal.yoff);
    }

    if (s_cal_layer != NULL)
    {
        lv_obj_delete(s_cal_layer);
        s_cal_layer = NULL;
    }
}

static void start_cal_btn_cb(lv_event_t * e)
{
    (void)e;
    if (s_cal_layer != NULL) return;

    s_cal_step     = 0U;
    s_cal_wait_rel = true;

    s_cal_layer = lv_obj_create(lv_layer_top());
    lv_obj_set_size(s_cal_layer, 320, 240);
    lv_obj_set_pos(s_cal_layer, 0, 0);
    lv_obj_set_style_bg_color(s_cal_layer, lv_color_hex(0x0F172A), 0);
    lv_obj_set_style_bg_opa(s_cal_layer, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(s_cal_layer, 0, 0);
    lv_obj_set_style_pad_all(s_cal_layer, 0, 0);
    lv_obj_remove_flag(s_cal_layer, LV_OBJ_FLAG_SCROLLABLE);

    s_cal_hint = lv_label_create(s_cal_layer);
    lv_obj_set_style_text_color(s_cal_hint, lv_color_hex(0xE2E8F0), 0);
    lv_obj_set_style_text_align(s_cal_hint, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_center(s_cal_hint);

    s_cal_cross_h = lv_obj_create(s_cal_layer);
    lv_obj_set_size(s_cal_cross_h, 21, 1);
    lv_obj_set_style_bg_color(s_cal_cross_h, lv_color_hex(0x38BDF8), 0);
    lv_obj_set_style_border_width(s_cal_cross_h, 0, 0);

    s_cal_cross_v = lv_obj_create(s_cal_layer);
    lv_obj_set_size(s_cal_cross_v, 1, 21);
    lv_obj_set_style_bg_color(s_cal_cross_v, lv_color_hex(0x38BDF8), 0);
    lv_obj_set_style_border_width(s_cal_cross_v, 0, 0);

    prv_move_cal_crosshair(0U);
}

static void reset_cal_btn_cb(lv_event_t * e)
{
    (void)e;
    BSP_XPT2046_ResetFactoryCalibration();
    printf("[Calib] Restored MSP2807 factory calibration.\r\n");
}

/* ==================== Periodic Telemetry & Calibration Timer ==================== */
static void ui_fast_timer_cb(lv_timer_t * timer)
{
    (void)timer;

    /* 1. Handle active 4-corner calibration state machine */
    if (s_cal_layer != NULL)
    {
        uint16_t rx = 0, ry = 0;
        if (s_cal_wait_rel)
        {
            if (!BSP_XPT2046_IsPressed())
            {
                s_cal_wait_rel = false;
            }
        }
        else if (BSP_XPT2046_ReadRaw(&rx, &ry))
        {
            s_cal_rx[s_cal_step] = rx;
            s_cal_ry[s_cal_step] = ry;
            s_cal_step++;
            s_cal_wait_rel = true;

            if (s_cal_step >= 4U)
            {
                prv_finish_calibration();
            }
            else
            {
                prv_move_cal_crosshair(s_cal_step);
            }
        }
        return;
    }

    /* 2. Update Live Touch Status & Indicator Dot */
    int32_t x = 0, y = 0;
    uint16_t rx = 0, ry = 0;
    lv_port_indev_get_last_point(&x, &y);
    BSP_XPT2046_GetLastRaw(&rx, &ry);
    bool pressed = BSP_XPT2046_IsPressed();

    if (s_lbl_touch_info != NULL)
    {
        lv_label_set_text_fmt(s_lbl_touch_info,
                              "Touch: %s (%ld,%ld) Raw(%u,%u)",
                              pressed ? "DOWN" : "IDLE",
                              (long)x, (long)y, rx, ry);
    }

    if (s_touch_dot != NULL && pressed)
    {
        /* Map screen point into local preview box (200x90) */
        int32_t bx = (x * 190) / 320;
        int32_t by = (y * 80) / 240;
        lv_obj_set_pos(s_touch_dot, bx, by);
    }
}

/* ==================== UI Creation ==================== */
void APP_UI_Create(void)
{
    lv_translation_add_static(s_languages, s_tags, s_translations);
    lv_translation_set_language("en");

    lv_obj_t * scr = lv_screen_active();
    lv_obj_set_style_bg_color(scr, lv_color_hex(0xF1F5F9), 0);

    /* Create 320x240 Tabview with compact 32px header for 2.8" screen */
    lv_obj_t * tv = lv_tabview_create(scr);
    lv_tabview_set_tab_bar_size(tv, 32);
    lv_obj_set_size(tv, 320, 240);
    lv_obj_center(tv);

    lv_obj_t * tab_hw  = lv_tabview_add_tab(tv, "STM32 HW");
    lv_obj_t * tab_obs = lv_tabview_add_tab(tv, lv_tr("Obs"));
    lv_obj_t * tab_cal = lv_tabview_add_tab(tv, "Touch Cal");

    lv_obj_t * tab_bar = lv_tabview_get_tab_bar(tv);
    lv_obj_set_style_text_font(tab_bar, &noto_sans_sc_16, LV_PART_ITEMS);

    /* Bind dynamic language event to Tab 2 button label ("Obs" <-> "观察者") */
    lv_obj_t * btn_tab_obs = lv_obj_get_child(tab_bar, 1);
    if (btn_tab_obs != NULL)
    {
        lv_obj_t * lbl = lv_obj_get_child(btn_tab_obs, 0);
        if (lbl != NULL)
        {
            lv_obj_add_event_cb(lbl, lang_changed_cb,
                                LV_EVENT_TRANSLATION_LANGUAGE_CHANGED, (void *)s_tags[0]);
        }
    }

    /* ---------------- TAB 1: Hardware Control ---------------- */
    lv_obj_set_style_pad_all(tab_hw, 6, 0);

    lv_obj_t * lbl_id = lv_label_create(tab_hw);
    lv_label_set_text_fmt(lbl_id, "F407ZGT6 168MHz | ILI9341 ID: 0x%04X",
                          BSP_ILI9341_GetDetectedID());
    lv_obj_set_style_text_color(lbl_id, lv_color_hex(0x0F172A), 0);
    lv_obj_align(lbl_id, LV_ALIGN_TOP_LEFT, 2, 0);

    s_lbl_touch_info = lv_label_create(tab_hw);
    lv_label_set_text(s_lbl_touch_info, "Touch: IDLE (0,0) Raw(0,0)");
    lv_obj_set_style_text_font(s_lbl_touch_info, &lv_font_montserrat_12, 0);
    lv_obj_set_style_text_color(s_lbl_touch_info, lv_color_hex(0x2563EB), 0);
    lv_obj_align(s_lbl_touch_info, LV_ALIGN_TOP_LEFT, 2, 20);

    /* LED0 (PF9) & LED1 (PF10) Card */
    lv_obj_t * card_led = lv_obj_create(tab_hw);
    lv_obj_set_size(card_led, 304, 54);
    lv_obj_align(card_led, LV_ALIGN_TOP_MID, 0, 42);
    lv_obj_set_style_pad_all(card_led, 6, 0);
    lv_obj_remove_flag(card_led, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t * lbl_l0 = lv_label_create(card_led);
    lv_label_set_text(lbl_l0, "LED0 (PF9)");
    lv_obj_align(lbl_l0, LV_ALIGN_LEFT_MID, 4, 0);

    lv_obj_t * sw0 = lv_switch_create(card_led);
    lv_obj_set_size(sw0, 44, 24);
    lv_obj_align(sw0, LV_ALIGN_LEFT_MID, 88, 0);
    lv_obj_add_event_cb(sw0, led0_sw_cb, LV_EVENT_VALUE_CHANGED, NULL);

    lv_obj_t * lbl_l1 = lv_label_create(card_led);
    lv_label_set_text(lbl_l1, "LED1 (PF10)");
    lv_obj_align(lbl_l1, LV_ALIGN_LEFT_MID, 152, 0);

    lv_obj_t * sw1 = lv_switch_create(card_led);
    lv_obj_set_size(sw1, 44, 24);
    lv_obj_align(sw1, LV_ALIGN_RIGHT_MID, -4, 0);
    lv_obj_add_event_cb(sw1, led1_sw_cb, LV_EVENT_VALUE_CHANGED, NULL);

    /* Backlight PWM Slider Card (PB0 TIM3_CH3) */
    lv_obj_t * card_bl = lv_obj_create(tab_hw);
    lv_obj_set_size(card_bl, 304, 68);
    lv_obj_align(card_bl, LV_ALIGN_TOP_MID, 0, 104);
    lv_obj_set_style_pad_all(card_bl, 8, 0);
    lv_obj_remove_flag(card_bl, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t * lbl_bl = lv_label_create(card_bl);
    lv_label_set_text(lbl_bl, "Backlight (PB0 TIM3_CH3)");
    lv_obj_align(lbl_bl, LV_ALIGN_TOP_LEFT, 2, 0);

    s_lbl_bl_pct = lv_label_create(card_bl);
    lv_label_set_text(s_lbl_bl_pct, "PWM: 100%");
    lv_obj_align(s_lbl_bl_pct, LV_ALIGN_TOP_RIGHT, -2, 0);

    lv_obj_t * sl_bl = lv_slider_create(card_bl);
    lv_obj_set_size(sl_bl, 276, 14);
    lv_slider_set_range(sl_bl, 5, 100);
    lv_slider_set_value(sl_bl, 100, LV_ANIM_OFF);
    lv_obj_align(sl_bl, LV_ALIGN_BOTTOM_MID, 0, -4);
    lv_obj_add_event_cb(sl_bl, bl_slider_cb, LV_EVENT_VALUE_CHANGED, NULL);

    /* ---------------- TAB 2: Observer + CN Font (Adapted for 320x240) ---------------- */
    lv_obj_set_style_pad_all(tab_obs, 6, 0);
    lv_subject_init_float(&s_temp_subject, 25.0f);
    lv_subject_add_observer(&s_temp_subject, temp_obs_cb, NULL);

    /* Language Selector Row */
    lv_obj_t * lbl_tr_title = lv_label_create(tab_obs);
    lv_obj_set_style_text_font(lbl_tr_title, &noto_sans_sc_16, 0);
    lv_label_set_text(lbl_tr_title, lv_tr("Translation"));
    lv_obj_align(lbl_tr_title, LV_ALIGN_TOP_LEFT, 8, 6);
    lv_obj_add_event_cb(lbl_tr_title, lang_changed_cb,
                        LV_EVENT_TRANSLATION_LANGUAGE_CHANGED, (void *)s_tags[1]);

    lv_obj_t * dd_lang = lv_dropdown_create(tab_obs);
    lv_obj_set_style_text_font(dd_lang, &noto_sans_sc_16, 0);
    lv_dropdown_set_options(dd_lang, "en\ncn_中文");
    lv_obj_set_width(dd_lang, 115);
    lv_obj_align(dd_lang, LV_ALIGN_TOP_RIGHT, -8, 0);
    lv_obj_add_event_cb(dd_lang, lang_dropdown_cb, LV_EVENT_VALUE_CHANGED, NULL);

    /* Observer Bound Temperature Display & +/- Buttons */
    lv_obj_t * btn_sub = lv_button_create(tab_obs);
    lv_obj_set_size(btn_sub, 46, 42);
    lv_obj_align(btn_sub, LV_ALIGN_CENTER, -95, 4);
    lv_obj_add_event_cb(btn_sub, btn_temp_delta_cb, LV_EVENT_CLICKED, (void *)(intptr_t)(-1));
    lv_obj_t * lbl_sub = lv_label_create(btn_sub);
    lv_label_set_text(lbl_sub, LV_SYMBOL_MINUS);
    lv_obj_center(lbl_sub);

    lv_obj_t * lbl_temp = lv_label_create(tab_obs);
    lv_obj_set_style_text_font(lbl_temp, &noto_sans_sc_16, 0);
    lv_label_bind_text(lbl_temp, &s_temp_subject, "温度: %.1f C");
    lv_obj_align(lbl_temp, LV_ALIGN_CENTER, 0, 4);

    lv_obj_t * btn_add = lv_button_create(tab_obs);
    lv_obj_set_size(btn_add, 46, 42);
    lv_obj_align(btn_add, LV_ALIGN_CENTER, 95, 4);
    lv_obj_add_event_cb(btn_add, btn_temp_delta_cb, LV_EVENT_CLICKED, (void *)(intptr_t)(1));
    lv_obj_t * lbl_add = lv_label_create(btn_add);
    lv_label_set_text(lbl_add, LV_SYMBOL_PLUS);
    lv_obj_center(lbl_add);

    lv_obj_t * sl_temp = lv_slider_create(tab_obs);
    lv_obj_set_size(sl_temp, 260, 14);
    lv_slider_set_range(sl_temp, -40, 100);
    lv_slider_bind_value(sl_temp, &s_temp_subject);
    lv_obj_align(sl_temp, LV_ALIGN_BOTTOM_MID, 0, -14);

    /* ---------------- TAB 3: Touch Preview & 4-Corner Calibration ---------------- */
    lv_obj_set_style_pad_all(tab_cal, 6, 0);

    lv_obj_t * pad_box = lv_obj_create(tab_cal);
    lv_obj_set_size(pad_box, 200, 92);
    lv_obj_align(pad_box, LV_ALIGN_TOP_LEFT, 2, 4);
    lv_obj_set_style_pad_all(pad_box, 0, 0);
    lv_obj_set_style_bg_color(pad_box, lv_color_hex(0xFFFFFF), 0);
    lv_obj_remove_flag(pad_box, LV_OBJ_FLAG_SCROLLABLE);

    s_touch_dot = lv_obj_create(pad_box);
    lv_obj_set_size(s_touch_dot, 10, 10);
    lv_obj_set_style_radius(s_touch_dot, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(s_touch_dot, lv_color_hex(0xEF4444), 0);
    lv_obj_set_style_border_width(s_touch_dot, 0, 0);
    lv_obj_set_pos(s_touch_dot, 95, 41);

    lv_obj_t * btn_cal = lv_button_create(tab_cal);
    lv_obj_set_size(btn_cal, 96, 42);
    lv_obj_align(btn_cal, LV_ALIGN_TOP_RIGHT, -2, 4);
    lv_obj_add_event_cb(btn_cal, start_cal_btn_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t * lbl_cal = lv_label_create(btn_cal);
    lv_label_set_text(lbl_cal, "4-Pt Calib");
    lv_obj_center(lbl_cal);

    lv_obj_t * btn_rst = lv_button_create(tab_cal);
    lv_obj_set_size(btn_rst, 96, 42);
    lv_obj_align(btn_rst, LV_ALIGN_TOP_RIGHT, -2, 54);
    lv_obj_set_style_bg_color(btn_rst, lv_color_hex(0x64748B), 0);
    lv_obj_add_event_cb(btn_rst, reset_cal_btn_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t * lbl_rst = lv_label_create(btn_rst);
    lv_label_set_text(lbl_rst, "Reset Cal");
    lv_obj_center(lbl_rst);

    lv_obj_t * lbl_note = lv_label_create(tab_cal);
    lv_obj_set_style_text_font(lbl_note, &lv_font_montserrat_12, 0);
    lv_obj_set_width(lbl_note, 300);
    lv_label_set_text(lbl_note,
                      "Tip: Tap [4-Pt Calib] to run 4-corner calibration.\n"
                      "Solved xfac/xoff/yfac/yoff are printed over USART1.");
    lv_obj_align(lbl_note, LV_ALIGN_BOTTOM_LEFT, 2, -6);

    /* Start 30ms UI telemetry timer */
    lv_timer_create(ui_fast_timer_cb, 30, NULL);
}

void APP_UI_Update1Hz(void)
{
    s_uptime_sec++;
}
