/**
  ******************************************************************************
  * @file    bsp_ili9341.c
  * @brief   MSP2807 (QD-TFT2803 + ILI9341V) 4-Wire SPI1 + DMA2_Stream3 Driver
  ******************************************************************************
  */
#include "bsp_ili9341.h"

/* Direct BSRR register macros for sub-20ns GPIO switching */
#define LCD_CS_LOW()    (LCD_CS_GPIO_Port->BSRR  = ((uint32_t)LCD_CS_Pin  << 16U))
#define LCD_CS_HIGH()   (LCD_CS_GPIO_Port->BSRR  = (uint32_t)LCD_CS_Pin)
#define LCD_DC_CMD()    (LCD_DC_GPIO_Port->BSRR  = ((uint32_t)LCD_DC_Pin  << 16U))
#define LCD_DC_DATA()   (LCD_DC_GPIO_Port->BSRR  = (uint32_t)LCD_DC_Pin)
#define LCD_RST_LOW()   (LCD_RST_GPIO_Port->BSRR = ((uint32_t)LCD_RST_Pin << 16U))
#define LCD_RST_HIGH()  (LCD_RST_GPIO_Port->BSRR = (uint32_t)LCD_RST_Pin)

/* ILI9341 MADCTL Bits */
#define MADCTL_MY       0x80U
#define MADCTL_MX       0x40U
#define MADCTL_MV       0x20U
#define MADCTL_ML       0x10U
#define MADCTL_BGR      0x08U

static volatile bool s_dma_busy    = false;
static uint16_t      s_detected_id = 0x0000U;
static uint8_t       s_backlight   = 100U;

static void prv_write_cmd(uint8_t cmd)
{
    while (s_dma_busy) {}
    LCD_DC_CMD();
    LCD_CS_LOW();
    HAL_SPI_Transmit(&hspi1, &cmd, 1U, 10U);
    LCD_CS_HIGH();
}

static void prv_write_cmd_data(uint8_t cmd, const uint8_t *data, uint16_t len)
{
    while (s_dma_busy) {}
    LCD_DC_CMD();
    LCD_CS_LOW();
    HAL_SPI_Transmit(&hspi1, &cmd, 1U, 10U);
    if (data != NULL && len > 0U)
    {
        LCD_DC_DATA();
        HAL_SPI_Transmit(&hspi1, (uint8_t *)data, len, 20U);
    }
    LCD_CS_HIGH();
}

static void prv_set_spi1_prescaler(uint32_t prescaler)
{
    __HAL_SPI_DISABLE(&hspi1);
    MODIFY_REG(hspi1.Instance->CR1, SPI_CR1_BR, prescaler);
    __HAL_SPI_ENABLE(&hspi1);
}

/**
  * @brief  Read ILI9341 ID4 (0xD3 -> 0x00, 0x93, 0x41) via PA6 (SPI1_MISO).
  * @note   ILI9341 Datasheet specifies max SPI Read Clock = 6.67 MHz (trc >= 150ns).
  *         Temporarily lowers SPI1 to 84MHz/16 = 5.25 MHz, then restores 42 MHz!
  */
uint16_t BSP_ILI9341_ReadID(void)
{
    uint8_t cmd       = 0xD3U;
    uint8_t tx_dummy[4] = {0x00U, 0x00U, 0x00U, 0x00U};
    uint8_t rx_buf[4]   = {0};

    while (s_dma_busy) {}
    prv_set_spi1_prescaler(SPI_BAUDRATEPRESCALER_16); /* 5.25 MHz safe read */

    LCD_DC_CMD();
    LCD_CS_LOW();
    HAL_SPI_Transmit(&hspi1, &cmd, 1U, 10U);
    LCD_DC_DATA();
    HAL_SPI_TransmitReceive(&hspi1, tx_dummy, rx_buf, 4U, 10U);
    LCD_CS_HIGH();

    prv_set_spi1_prescaler(SPI_BAUDRATEPRESCALER_2);  /* Restore 42.0 MHz write */

    /* Standard ILI9341 0xD3 response: rx[0]=dummy, rx[1]=0x00, rx[2]=0x93, rx[3]=0x41 */
    uint16_t id = ((uint16_t)rx_buf[2] << 8U) | rx_buf[3];
    if (id != 0x9341U)
    {
        /* Some ILI9341V revisions shift by 1 byte without extra dummy cycle */
        uint16_t alt = ((uint16_t)rx_buf[1] << 8U) | rx_buf[2];
        if (alt == 0x9341U)
        {
            id = alt;
        }
    }
    return id;
}

uint16_t BSP_ILI9341_GetDetectedID(void)
{
    return s_detected_id;
}

void BSP_ILI9341_Init(ili9341_rotation_t rotation)
{
    /* 1. Hardware Reset Sequence */
    LCD_CS_HIGH();
    LCD_DC_DATA();
    LCD_RST_HIGH();
    HAL_Delay(10);
    LCD_RST_LOW();
    HAL_Delay(20);
    LCD_RST_HIGH();
    HAL_Delay(120);

    /* 2. Read Controller ID4 via MISO (PA6) */
    s_detected_id = BSP_ILI9341_ReadID();

    /* 3. Software Reset & Power/Gamma Initialization for QD-TFT2803 (ILI9341V) */
    prv_write_cmd(0x01U); /* Software Reset */
    HAL_Delay(120);

    prv_write_cmd_data(0xCFU, (const uint8_t[]){0x00, 0xC1, 0x30}, 3);
    prv_write_cmd_data(0xEDU, (const uint8_t[]){0x64, 0x03, 0x12, 0x81}, 4);
    prv_write_cmd_data(0xE8U, (const uint8_t[]){0x85, 0x10, 0x7A}, 3);
    prv_write_cmd_data(0xCBU, (const uint8_t[]){0x39, 0x2C, 0x00, 0x34, 0x02}, 5);
    prv_write_cmd_data(0xF7U, (const uint8_t[]){0x20}, 1);
    prv_write_cmd_data(0xEAU, (const uint8_t[]){0x00, 0x00}, 2);

    prv_write_cmd_data(0xC0U, (const uint8_t[]){0x1B}, 1);       /* Power Control 1: VRH=4.20V */
    prv_write_cmd_data(0xC1U, (const uint8_t[]){0x01}, 1);       /* Power Control 2: BT */
    prv_write_cmd_data(0xC5U, (const uint8_t[]){0x30, 0x30}, 2); /* VCOM Control 1 */
    prv_write_cmd_data(0xC7U, (const uint8_t[]){0xB7}, 1);       /* VCOM Control 2 */

    prv_write_cmd_data(0x3AU, (const uint8_t[]){0x55}, 1);       /* Pixel Format: 16-bit RGB565 */
    prv_write_cmd_data(0xB1U, (const uint8_t[]){0x00, 0x18}, 2); /* Frame Rate: 79 Hz */
    prv_write_cmd_data(0xB6U, (const uint8_t[]){0x0A, 0xA2}, 2); /* Display Function Control */
    prv_write_cmd_data(0xF2U, (const uint8_t[]){0x00}, 1);       /* 3Gamma Disable */
    prv_write_cmd_data(0x26U, (const uint8_t[]){0x01}, 1);       /* Gamma Curve 1 (G2.2) */

    prv_write_cmd_data(0xE0U, (const uint8_t[]){
        0x0F, 0x2A, 0x28, 0x08, 0x0E, 0x08, 0x54, 0xA9,
        0x43, 0x0A, 0x0F, 0x00, 0x00, 0x00, 0x00
    }, 15);
    prv_write_cmd_data(0xE1U, (const uint8_t[]){
        0x00, 0x15, 0x17, 0x07, 0x11, 0x06, 0x2B, 0x56,
        0x3C, 0x05, 0x10, 0x0F, 0x3F, 0x3F, 0x0F
    }, 15);

    BSP_ILI9341_SetRotation(rotation);

    prv_write_cmd(0x11U); /* Exit Sleep */
    HAL_Delay(120);
    prv_write_cmd(0x29U); /* Display ON */
    HAL_Delay(20);
}

void BSP_ILI9341_SetRotation(ili9341_rotation_t rotation)
{
    uint8_t madctl = MADCTL_MX | MADCTL_BGR;
    switch (rotation)
    {
        case ILI9341_ROTATION_PORTRAIT:
            madctl = MADCTL_MX | MADCTL_BGR;                       /* 0x48: 240x320 */
            break;
        case ILI9341_ROTATION_LANDSCAPE:
            madctl = MADCTL_MX | MADCTL_MV | MADCTL_BGR;           /* 0x68: 320x240, horizontal mirror corrected */
            break;
        case ILI9341_ROTATION_PORTRAIT_INV:
            madctl = MADCTL_MY | MADCTL_ML | MADCTL_BGR;           /* 0x98: 240x320 */
            break;
        case ILI9341_ROTATION_LANDSCAPE_INV:
            madctl = MADCTL_MX | MADCTL_MY | MADCTL_ML | MADCTL_MV | MADCTL_BGR; /* 0xF8 */
            break;
        default:
            break;
    }
    prv_write_cmd_data(0x36U, &madctl, 1U);
}

void BSP_ILI9341_SetBacklight(uint8_t brightness_pct)
{
    if (brightness_pct > 100U)
    {
        brightness_pct = 100U;
    }
    s_backlight = brightness_pct;
    /* TIM3 Period = 999 -> CCR3 range 0..1000 */
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, (uint32_t)brightness_pct * 10U);
}

uint8_t BSP_ILI9341_GetBacklight(void)
{
    return s_backlight;
}

void BSP_ILI9341_SetWindow(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2)
{
    uint8_t col_data[4] = {
        (uint8_t)(x1 >> 8U), (uint8_t)(x1 & 0xFFU),
        (uint8_t)(x2 >> 8U), (uint8_t)(x2 & 0xFFU)
    };
    uint8_t row_data[4] = {
        (uint8_t)(y1 >> 8U), (uint8_t)(y1 & 0xFFU),
        (uint8_t)(y2 >> 8U), (uint8_t)(y2 & 0xFFU)
    };
    uint8_t ramwr = 0x2CU;

    LCD_CS_LOW();

    LCD_DC_CMD();
    HAL_SPI_Transmit(&hspi1, (uint8_t[]){0x2AU}, 1U, 10U);
    LCD_DC_DATA();
    HAL_SPI_Transmit(&hspi1, col_data, 4U, 10U);

    LCD_DC_CMD();
    HAL_SPI_Transmit(&hspi1, (uint8_t[]){0x2BU}, 1U, 10U);
    LCD_DC_DATA();
    HAL_SPI_Transmit(&hspi1, row_data, 4U, 10U);

    LCD_DC_CMD();
    HAL_SPI_Transmit(&hspi1, &ramwr, 1U, 10U);
    LCD_DC_DATA();
    /* Keep CS LOW for upcoming pixel stream */
}

void BSP_ILI9341_SendColorDMA(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2,
                              uint8_t *px_map_be, uint32_t byte_len)
{
    while (s_dma_busy) {}
    s_dma_busy = true;

    BSP_ILI9341_SetWindow(x1, y1, x2, y2);

    /* Partial buffer 320 * 40 * 2 = 25,600 bytes <= 65,535 (single NDTR transfer) */
    if (HAL_SPI_Transmit_DMA(&hspi1, px_map_be, (uint16_t)byte_len) != HAL_OK)
    {
        LCD_CS_HIGH();
        s_dma_busy = false;
    }
}

bool BSP_ILI9341_IsDMABusy(void)
{
    return s_dma_busy;
}

void BSP_ILI9341_OnDMAComplete(void)
{
    LCD_CS_HIGH();
    s_dma_busy = false;
}
