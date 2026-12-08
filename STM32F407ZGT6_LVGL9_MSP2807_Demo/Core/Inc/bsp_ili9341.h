/**
  ******************************************************************************
  * @file    bsp_ili9341.h
  * @brief   MSP2807 (2.8" 240x320 SPI TFT, Driver IC: ILI9341V) HAL + DMA Driver
  ******************************************************************************
  */
#ifndef __BSP_ILI9341_H
#define __BSP_ILI9341_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include <stdbool.h>
#include <stdint.h>

/* Default Landscape Resolution (Rotation = 1: 320 x 240) */
#define ILI9341_HOR_RES         320U
#define ILI9341_VER_RES         240U

typedef enum {
    ILI9341_ROTATION_PORTRAIT     = 0, /* 240 x 320 */
    ILI9341_ROTATION_LANDSCAPE    = 1, /* 320 x 240 (Default) */
    ILI9341_ROTATION_PORTRAIT_INV = 2, /* 240 x 320 Inverted */
    ILI9341_ROTATION_LANDSCAPE_INV= 3  /* 320 x 240 Inverted */
} ili9341_rotation_t;

void     BSP_ILI9341_Init(ili9341_rotation_t rotation);
uint16_t BSP_ILI9341_ReadID(void);
uint16_t BSP_ILI9341_GetDetectedID(void);
void     BSP_ILI9341_SetRotation(ili9341_rotation_t rotation);
void     BSP_ILI9341_SetBacklight(uint8_t brightness_pct);
uint8_t  BSP_ILI9341_GetBacklight(void);
void     BSP_ILI9341_SetWindow(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2);
void     BSP_ILI9341_SendColorDMA(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2,
                                  uint8_t *px_map_be, uint32_t byte_len);
bool     BSP_ILI9341_IsDMABusy(void);
void     BSP_ILI9341_OnDMAComplete(void);

#ifdef __cplusplus
}
#endif

#endif /* __BSP_ILI9341_H */
