/**
 * @file lv_port_indev.h
 * @brief LVGL v9.5 Input Device Port Header (XPT2046 Touch + On-board Keys)
 */
#ifndef LV_PORT_INDEV_H
#define LV_PORT_INDEV_H

#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"

extern lv_indev_t * indev_touchpad;
extern lv_indev_t * indev_keypad;

void lv_port_indev_init(void);
void lv_port_indev_get_last_point(int32_t *x, int32_t *y);

#ifdef __cplusplus
}
#endif

#endif /* LV_PORT_INDEV_H */
