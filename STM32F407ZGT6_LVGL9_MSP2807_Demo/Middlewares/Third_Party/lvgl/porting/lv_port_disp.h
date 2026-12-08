/**
 * @file lv_port_disp.h
 * @brief LVGL v9.5 Display Port Header for STM32F407ZGT6 + ILI9341 SPI1 DMA
 */
#ifndef LV_PORT_DISP_H
#define LV_PORT_DISP_H

#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"

#define MY_DISP_HOR_RES     320
#define MY_DISP_VER_RES     240
#define MY_DISP_BUF_LINES   40   /* 320 * 40 * 2 = 25,600 bytes per buffer (51.2 KB total in Main SRAM) */

void lv_port_disp_init(void);
lv_display_t * lv_port_disp_get_default(void);

#ifdef __cplusplus
}
#endif

#endif /* LV_PORT_DISP_H */
