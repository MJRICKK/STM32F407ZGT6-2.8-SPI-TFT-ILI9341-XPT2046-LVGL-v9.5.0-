/**
 * @file lv_port_indev.c
 * @brief LVGL v9.5 Input Device Port Implementation
 *        1. Pointer: MSP2807 XPT2046 Resistive Touch over SPI2 (PB10/PC2/PC3 + PC0/PC1)
 *        2. Keypad : DevEBox STM32F407ZGT6 On-board Keys (KEY0=PE4, KEY1=PE3, WK_UP=PA0)
 */

#include "lv_port_indev.h"
#include "bsp_xpt2046.h"
#include "main.h"

lv_indev_t * indev_touchpad = NULL;
lv_indev_t * indev_keypad   = NULL;

static int32_t s_last_x = 0;
static int32_t s_last_y = 0;

static void touchpad_read_cb(lv_indev_t * indev, lv_indev_data_t * data)
{
    (void)indev;
    int32_t x = 0, y = 0;

    if (BSP_XPT2046_ReadPoint(&x, &y))
    {
        s_last_x    = x;
        s_last_y    = y;
        data->state = LV_INDEV_STATE_PRESSED;
    }
    else
    {
        data->state = LV_INDEV_STATE_RELEASED;
    }

    data->point.x = s_last_x;
    data->point.y = s_last_y;
}

static uint32_t prv_keypad_scan(void)
{
    if (HAL_GPIO_ReadPin(KEY0_GPIO_Port, KEY0_Pin) == GPIO_PIN_RESET)
    {
        return LV_KEY_NEXT;
    }
    if (HAL_GPIO_ReadPin(KEY1_GPIO_Port, KEY1_Pin) == GPIO_PIN_RESET)
    {
        return LV_KEY_PREV;
    }
    if (HAL_GPIO_ReadPin(WK_UP_GPIO_Port, WK_UP_Pin) == GPIO_PIN_SET)
    {
        return LV_KEY_ENTER;
    }
    return 0U;
}

static void keypad_read_cb(lv_indev_t * indev, lv_indev_data_t * data)
{
    (void)indev;
    static uint32_t s_last_key = 0U;

    uint32_t act_key = prv_keypad_scan();
    if (act_key != 0U)
    {
        s_last_key  = act_key;
        data->state = LV_INDEV_STATE_PRESSED;
    }
    else
    {
        data->state = LV_INDEV_STATE_RELEASED;
    }
    data->key = s_last_key;
}

void lv_port_indev_init(void)
{
    /* 1. Initialize XPT2046 Touch Controller */
    BSP_XPT2046_Init();

    indev_touchpad = lv_indev_create();
    lv_indev_set_type(indev_touchpad, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(indev_touchpad, touchpad_read_cb);

    /* 2. Register On-Board Physical Buttons (KEY0/KEY1/WK_UP) */
    indev_keypad = lv_indev_create();
    lv_indev_set_type(indev_keypad, LV_INDEV_TYPE_KEYPAD);
    lv_indev_set_read_cb(indev_keypad, keypad_read_cb);
}

void lv_port_indev_get_last_point(int32_t *x, int32_t *y)
{
    if (x != NULL) *x = s_last_x;
    if (y != NULL) *y = s_last_y;
}
