/**
  ******************************************************************************
  * @file    bsp_xpt2046.h
  * @brief   MSP2807 XPT2046 Resistive Touch Controller Driver (SPI2 + Median Filter
  *          + Factory Calibration + 4-Point Runtime Calibration)
  ******************************************************************************
  */
#ifndef __BSP_XPT2046_H
#define __BSP_XPT2046_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    float    xfac;
    float    xoff;
    float    yfac;
    float    yoff;
    bool     swap_xy;
} xpt2046_cal_t;

void BSP_XPT2046_Init(void);
bool BSP_XPT2046_IsPressed(void);
bool BSP_XPT2046_ReadRaw(uint16_t *raw_x, uint16_t *raw_y);
bool BSP_XPT2046_ReadPoint(int32_t *x, int32_t *y);
void BSP_XPT2046_GetLastRaw(uint16_t *raw_x, uint16_t *raw_y);
void BSP_XPT2046_SetCalibration(const xpt2046_cal_t *cal);
void BSP_XPT2046_GetCalibration(xpt2046_cal_t *cal);
void BSP_XPT2046_ResetFactoryCalibration(void);

#ifdef __cplusplus
}
#endif

#endif /* __BSP_XPT2046_H */
