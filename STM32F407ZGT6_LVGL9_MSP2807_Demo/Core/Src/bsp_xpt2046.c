/**
  ******************************************************************************
  * @file    bsp_xpt2046.c
  * @brief   MSP2807 XPT2046 Touch Driver via Hardware SPI2 (PB10/PC2/PC3)
  ******************************************************************************
  */
#include "bsp_xpt2046.h"
#include "bsp_ili9341.h"

/* XPT2046 12-bit Differential Control Bytes (PENIRQ Enabled: PD1..0 = 00) */
#define XPT2046_CMD_RDX     0xD0U
#define XPT2046_CMD_RDY     0x90U

#define TP_CS_LOW()         (TP_CS_GPIO_Port->BSRR = ((uint32_t)TP_CS_Pin << 16U))
#define TP_CS_HIGH()        (TP_CS_GPIO_Port->BSRR = (uint32_t)TP_CS_Pin)

#define SAMPLE_COUNT        5U
#define DUAL_ERR_THRESHOLD  50U

static uint16_t      s_last_raw_x = 0U;
static uint16_t      s_last_raw_y = 0U;
static xpt2046_cal_t s_cal;

/**
  * @brief Load factory calibration derived directly from MSP2807 cali_para.h
  *        (Landscape 320x240; Y direction adjusted for the observed panel orientation)
  *        Landscape mapping (lcd_rotation=1, touch_rotation=3):
  *          screen_x = 319 - (350.0f - 0.0894f * raw_y) = -31.0f + 0.0894f * raw_y
  *          screen_y = (0.0663f * raw_x) - 13.0f
  */
void BSP_XPT2046_ResetFactoryCalibration(void)
{
    s_cal.swap_xy = true;    /* Landscape swaps panel raw_y -> screen_x, raw_x -> screen_y */
    s_cal.xfac    = 0.0894f;
    s_cal.xoff    = -31.0f;
    s_cal.yfac    = 0.0663f;
    s_cal.yoff    = -13.0f;
}

void BSP_XPT2046_Init(void)
{
    TP_CS_HIGH();
    BSP_XPT2046_ResetFactoryCalibration();

    /* Dummy read once to ensure XPT2046 PENIRQ (PD1..0 = 00) is armed */
    uint8_t tx[3] = {XPT2046_CMD_RDX, 0x00U, 0x00U};
    uint8_t rx[3] = {0};
    TP_CS_LOW();
    HAL_SPI_TransmitReceive(&hspi2, tx, rx, 3U, 5U);
    TP_CS_HIGH();
}

bool BSP_XPT2046_IsPressed(void)
{
    return (HAL_GPIO_ReadPin(TP_IRQ_GPIO_Port, TP_IRQ_Pin) == GPIO_PIN_RESET);
}

/**
  * @brief 24-clock SPI2 read:
  *        Byte 0: Control byte (8 clocks)
  *        Byte 1..2: Bit 15 = BUSY(0), Bits 14..3 = D11..D0 (12-bit ADC), Bits 2..0 = 0
  */
static uint16_t prv_read_adc12(uint8_t cmd)
{
    uint8_t tx[3] = {cmd, 0x00U, 0x00U};
    uint8_t rx[3] = {0};

    HAL_SPI_TransmitReceive(&hspi2, tx, rx, 3U, 5U);
    return (uint16_t)(((((uint16_t)rx[1] << 8U) | rx[2]) >> 3U) & 0x0FFFU);
}

static uint16_t prv_read_filtered_channel(uint8_t cmd)
{
    uint16_t buf[SAMPLE_COUNT];
    for (uint32_t i = 0; i < SAMPLE_COUNT; i++)
    {
        buf[i] = prv_read_adc12(cmd);
    }

    /* Insertion sort 5 samples */
    for (uint32_t i = 1; i < SAMPLE_COUNT; i++)
    {
        uint16_t key = buf[i];
        int32_t  j   = (int32_t)i - 1;
        while (j >= 0 && buf[j] > key)
        {
            buf[j + 1] = buf[j];
            j--;
        }
        buf[j + 1] = key;
    }

    /* Discard min (buf[0]) and max (buf[4]), average middle 3 samples */
    return (uint16_t)((buf[1] + buf[2] + buf[3]) / 3U);
}

bool BSP_XPT2046_ReadRaw(uint16_t *raw_x, uint16_t *raw_y)
{
    if (!BSP_XPT2046_IsPressed())
    {
        return false;
    }

    TP_CS_LOW();
    uint16_t x1 = prv_read_filtered_channel(XPT2046_CMD_RDX);
    uint16_t y1 = prv_read_filtered_channel(XPT2046_CMD_RDY);
    uint16_t x2 = prv_read_filtered_channel(XPT2046_CMD_RDX);
    uint16_t y2 = prv_read_filtered_channel(XPT2046_CMD_RDY);
    TP_CS_HIGH();

    /* Reject edge lift-off / rail noise */
    if (x1 < 80U || x1 > 4000U || y1 < 80U || y1 > 4000U)
    {
        return false;
    }

    uint16_t dx = (x1 > x2) ? (x1 - x2) : (x2 - x1);
    uint16_t dy = (y1 > y2) ? (y1 - y2) : (y2 - y1);
    if (dx > DUAL_ERR_THRESHOLD || dy > DUAL_ERR_THRESHOLD)
    {
        return false;
    }

    s_last_raw_x = (uint16_t)((x1 + x2) >> 1U);
    s_last_raw_y = (uint16_t)((y1 + y2) >> 1U);

    if (raw_x != NULL) *raw_x = s_last_raw_x;
    if (raw_y != NULL) *raw_y = s_last_raw_y;
    return true;
}

bool BSP_XPT2046_ReadPoint(int32_t *x, int32_t *y)
{
    uint16_t rx = 0, ry = 0;
    if (!BSP_XPT2046_ReadRaw(&rx, &ry))
    {
        return false;
    }

    float src_x = s_cal.swap_xy ? (float)ry : (float)rx;
    float src_y = s_cal.swap_xy ? (float)rx : (float)ry;

    int32_t px = (int32_t)(s_cal.xfac * src_x + s_cal.xoff + 0.5f);
    int32_t py = (int32_t)(s_cal.yfac * src_y + s_cal.yoff + 0.5f);

    if (px < 0) px = 0;
    if (px >= (int32_t)ILI9341_HOR_RES) px = (int32_t)ILI9341_HOR_RES - 1;
    if (py < 0) py = 0;
    if (py >= (int32_t)ILI9341_VER_RES) py = (int32_t)ILI9341_VER_RES - 1;

    *x = px;
    *y = py;
    return true;
}

void BSP_XPT2046_GetLastRaw(uint16_t *raw_x, uint16_t *raw_y)
{
    if (raw_x != NULL) *raw_x = s_last_raw_x;
    if (raw_y != NULL) *raw_y = s_last_raw_y;
}

void BSP_XPT2046_SetCalibration(const xpt2046_cal_t *cal)
{
    if (cal != NULL)
    {
        s_cal = *cal;
    }
}

void BSP_XPT2046_GetCalibration(xpt2046_cal_t *cal)
{
    if (cal != NULL)
    {
        *cal = s_cal;
    }
}
