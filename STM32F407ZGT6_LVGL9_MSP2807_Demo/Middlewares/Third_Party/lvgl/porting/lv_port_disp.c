/**
 * @file lv_port_disp.c
 * @brief LVGL v9.5 Display Port Implementation (ILI9341 + SPI1 42MHz + DMA2_Stream3)
 *
 * Key Architectural Notes:
 *  1. Partial Double Buffering: Two 320x40 RGB565 buffers (2 x 25.6 KB = 51.2 KB)
 *     allocated in Main SRAM (0x20000000). NEVER place DMA buffers in CCMRAM (0x10000000)!
 *  2. RGB565 Byte Order: Cortex-M4 is Little-Endian while 8-bit SPI ILI9341 expects
 *     Big-Endian (MSB byte first). `lv_draw_sw_rgb565_swap()` swaps 2 pixels per 32-bit word
 *     right before DMA starts, while CPU immediately begins rendering the next frame into buf_2.
 *  3. Asynchronous Flush Completion: `HAL_SPI_TxCpltCallback()` raises CS and calls
 *     `lv_display_flush_ready()` from the DMA2_Stream3 interrupt context.
 */

#include "lv_port_disp.h"
#include "bsp_ili9341.h"

#define BYTE_PER_PIXEL  2U  /* RGB565 = 2 bytes/pixel */
#define DISP_BUF_BYTES  (MY_DISP_HOR_RES * MY_DISP_BUF_LINES * BYTE_PER_PIXEL)

/* Placed in Main SRAM (.bss @ 0x20000000) so DMA2_Stream3 has direct AHB bus access */
LV_ATTRIBUTE_MEM_ALIGN static uint8_t s_draw_buf_1[DISP_BUF_BYTES];
LV_ATTRIBUTE_MEM_ALIGN static uint8_t s_draw_buf_2[DISP_BUF_BYTES];

static lv_display_t * s_disp = NULL;

static void disp_flush_cb(lv_display_t * disp, const lv_area_t * area, uint8_t * px_map)
{
    (void)disp;

    uint32_t width     = (uint32_t)(area->x2 - area->x1 + 1);
    uint32_t height    = (uint32_t)(area->y2 - area->y1 + 1);
    uint32_t pixel_cnt = width * height;
    uint32_t byte_len  = pixel_cnt * BYTE_PER_PIXEL;

    /* Swap RGB565 Little-Endian -> Big-Endian in-place using LVGL v9 32-bit word swap */
    lv_draw_sw_rgb565_swap(px_map, pixel_cnt);

    /* Non-blocking DMA2_Stream3 SPI1 transmit; lv_display_flush_ready() is called in ISR */
    BSP_ILI9341_SendColorDMA((uint16_t)area->x1,
                             (uint16_t)area->y1,
                             (uint16_t)area->x2,
                             (uint16_t)area->y2,
                             px_map,
                             byte_len);
}

/**
  * @brief STM32 HAL SPI Tx Transfer Complete Callback (invoked by DMA2_Stream3_IRQHandler)
  */
void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
    if (hspi->Instance == SPI1)
    {
        BSP_ILI9341_OnDMAComplete();
        if (s_disp != NULL)
        {
            lv_display_flush_ready(s_disp);
        }
    }
}

void HAL_SPI_ErrorCallback(SPI_HandleTypeDef *hspi)
{
    if (hspi->Instance == SPI1)
    {
        BSP_ILI9341_OnDMAComplete();
        if (s_disp != NULL)
        {
            lv_display_flush_ready(s_disp);
        }
    }
}

void lv_port_disp_init(void)
{
    /* 1. Initialize ILI9341 hardware in 320x240 Landscape mode */
    BSP_ILI9341_Init(ILI9341_ROTATION_LANDSCAPE);

    /* 2. Create LVGL v9 Display Object & Bind Flush Callback */
    s_disp = lv_display_create(MY_DISP_HOR_RES, MY_DISP_VER_RES);
    lv_display_set_color_format(s_disp, LV_COLOR_FORMAT_RGB565);
    lv_display_set_flush_cb(s_disp, disp_flush_cb);

    /* 3. Register Dual Partial Buffers (DMA renders buf_2 while SPI1 sends buf_1) */
    lv_display_set_buffers(s_disp,
                           s_draw_buf_1,
                           s_draw_buf_2,
                           sizeof(s_draw_buf_1),
                           LV_DISPLAY_RENDER_MODE_PARTIAL);
}

lv_display_t * lv_port_disp_get_default(void)
{
    return s_disp;
}
