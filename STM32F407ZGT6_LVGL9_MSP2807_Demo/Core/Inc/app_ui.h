/**
 * @file app_ui.h
 * @brief LVGL v9.5 Interactive Demo UI for STM32F407ZGT6 + MSP2807 (320x240)
 */
#ifndef __APP_UI_H
#define __APP_UI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"

void APP_UI_Create(void);
void APP_UI_Update1Hz(void);

#ifdef __cplusplus
}
#endif

#endif /* __APP_UI_H */
