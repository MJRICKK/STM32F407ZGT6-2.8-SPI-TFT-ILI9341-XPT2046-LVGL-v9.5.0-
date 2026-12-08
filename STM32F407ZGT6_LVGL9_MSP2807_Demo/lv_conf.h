/**
 * @file lv_conf.h
 * @brief LVGL v9.5.0 Configuration for STM32F407ZGT6 (168MHz, 128KB SRAM + 64KB CCMRAM, 1MB Flash)
 *        Display: MSP2807 2.8" 320x240 SPI TFT (ILI9341V + XPT2046)
 */

/* clang-format off */
#if 1 /* Set to "1" to enable content */

#ifndef LV_CONF_H
#define LV_CONF_H

/*====================
   COLOR SETTINGS
 *====================*/
/** Color depth: 16 (RGB565) matches ILI9341 16-bit 65K color mode (0x3A = 0x55) */
#define LV_COLOR_DEPTH 16

/*=========================
   STDLIB WRAPPER SETTINGS
 *=========================*/
#define LV_USE_STDLIB_MALLOC    LV_STDLIB_BUILTIN
#define LV_USE_STDLIB_STRING    LV_STDLIB_BUILTIN
#define LV_USE_STDLIB_SPRINTF   LV_STDLIB_BUILTIN

#define LV_STDINT_INCLUDE       <stdint.h>
#define LV_STDDEF_INCLUDE       <stddef.h>
#define LV_STDBOOL_INCLUDE      <stdbool.h>
#define LV_INTTYPES_INCLUDE     <inttypes.h>
#define LV_LIMITS_INCLUDE       <limits.h>
#define LV_STDARG_INCLUDE       <stdarg.h>

#if LV_USE_STDLIB_MALLOC == LV_STDLIB_BUILTIN
    /** 60 KB LVGL dynamic object heap placed in STM32F407 64KB CCMRAM (0x10000000)
     *  via LV_ATTRIBUTE_LARGE_RAM_ARRAY below (zero wait-state CPU access; never DMA'd). */
    #define LV_MEM_SIZE             (60 * 1024U)
    #define LV_MEM_POOL_EXPAND_SIZE 0
    #define LV_MEM_ADR              0
#endif

/*====================
   HAL SETTINGS
 *====================*/
/** 16 ms refresh period (~60 FPS for partial UI updates) */
#define LV_DEF_REFR_PERIOD      16      /**< [ms] */
#define LV_DPI_DEF              140     /**< 2.8" 320x240 ~ 143 PPI */

/*=================
 * OPERATING SYSTEM
 *=================*/
#define LV_USE_OS               LV_OS_NONE

/*========================
 * RENDERING CONFIGURATION
 *========================*/
#define LV_DRAW_BUF_STRIDE_ALIGN        1
#define LV_DRAW_BUF_ALIGN               4
#define LV_DRAW_TRANSFORM_USE_MATRIX    0
#define LV_DRAW_LAYER_SIMPLE_BUF_SIZE   (12 * 1024)
#define LV_DRAW_LAYER_MAX_MEMORY        0

#define LV_USE_DRAW_SW 1
#if LV_USE_DRAW_SW == 1
    #define LV_DRAW_SW_SUPPORT_RGB565               1
    #define LV_DRAW_SW_SUPPORT_RGB565_SWAPPED       1
    #define LV_DRAW_SW_SUPPORT_RGB565A8             1
    #define LV_DRAW_SW_SUPPORT_RGB888               1
    #define LV_DRAW_SW_SUPPORT_XRGB8888             1
    #define LV_DRAW_SW_SUPPORT_ARGB8888             1
    #define LV_DRAW_SW_SUPPORT_ARGB8888_PREMULTIPLIED 0
    #define LV_DRAW_SW_SUPPORT_L8                   1
    #define LV_DRAW_SW_SUPPORT_AL88                 0
    #define LV_DRAW_SW_SUPPORT_A8                   1
    #define LV_DRAW_SW_SUPPORT_I1                   1

    #define LV_DRAW_SW_DRAW_UNIT_CNT                1
    #define LV_DRAW_SW_COMPLEX                      1
    #if LV_DRAW_SW_COMPLEX == 1
        #define LV_DRAW_SW_SHADOW_CACHE_SIZE        0
        #define LV_DRAW_SW_CIRCLE_CACHE_SIZE        4
    #endif
    #define LV_USE_DRAW_SW_ASM                      LV_DRAW_SW_ASM_NONE
    #define LV_USE_DRAW_SW_COMPLEX_GRADIENTS        0
#endif

/*=======================
 * FEATURE CONFIGURATION
 *=======================*/
/* Logging over USART1 (PA9/PA10, 115200 8N1) */
#define LV_USE_LOG              1
#if LV_USE_LOG
    #define LV_LOG_LEVEL            LV_LOG_LEVEL_WARN
    #define LV_LOG_PRINTF           0
    #define LV_LOG_USE_TIMESTAMP    1
    #define LV_LOG_USE_FILE_LINE    1
#endif

/* Asserts */
#define LV_USE_ASSERT_NULL          1
#define LV_USE_ASSERT_MALLOC        1
#define LV_USE_ASSERT_STYLE         0
#define LV_USE_ASSERT_MEM_INTEGRITY 0
#define LV_USE_ASSERT_OBJ           0
#define LV_ASSERT_HANDLER_INCLUDE   <stdint.h>
#define LV_ASSERT_HANDLER           while(1);

/* Compiler & Memory Placement Attributes */
#define LV_BIG_ENDIAN_SYSTEM        0
#define LV_ATTRIBUTE_TICK_INC
#define LV_ATTRIBUTE_TIMER_HANDLER
#define LV_ATTRIBUTE_FLUSH_READY
#define LV_ATTRIBUTE_MEM_ALIGN_SIZE 4
#define LV_ATTRIBUTE_MEM_ALIGN      __attribute__((aligned(4)))
#define LV_ATTRIBUTE_LARGE_CONST
/** Place LVGL's 60KB work_mem_int[] heap into STM32F407 CCMRAM (.ccmram section) */
#define LV_ATTRIBUTE_LARGE_RAM_ARRAY __attribute__((section(".ccmram"), aligned(4)))
#define LV_ATTRIBUTE_FAST_MEM

/** Enable float support for Cortex-M4F FPU & lv_subject_init_float / %.1f binding */
#define LV_USE_FLOAT                1
#define LV_USE_MATRIX               0

/*==================
 *   FONT USAGE
 *===================*/
#define LV_FONT_MONTSERRAT_12       1
#define LV_FONT_MONTSERRAT_14       1
#define LV_FONT_MONTSERRAT_16       1
#define LV_FONT_MONTSERRAT_20       1

/** Custom CJK Font migrated from lv_port_pc_vscode-master */
#define LV_FONT_CUSTOM_DECLARE      LV_FONT_DECLARE(noto_sans_sc_16)
#define LV_FONT_DEFAULT             &lv_font_montserrat_14
#define LV_TXT_ENC                  LV_TXT_ENC_UTF8

/*==================
 * WIDGETS
 *================*/
#define LV_WIDGETS_HAS_DEFAULT_VALUE 1
#define LV_USE_ARC                  1
#define LV_USE_BAR                  1
#define LV_USE_BUTTON               1
#define LV_USE_BUTTONMATRIX         1
#define LV_USE_CALENDAR             1
#define LV_USE_CANVAS               1
#define LV_USE_CHART                1
#define LV_USE_CHECKBOX             1
#define LV_USE_DROPDOWN             1
#define LV_USE_IMAGE                1
#define LV_USE_KEYBOARD             1
#define LV_USE_LABEL                1
#define LV_USE_LED                  1
#define LV_USE_LINE                 1
#define LV_USE_LIST                 1
#define LV_USE_MSGBOX               1
#define LV_USE_ROLLER               1
#define LV_USE_SCALE                1
#define LV_USE_SLIDER               1
#define LV_USE_SPAN                 1
#define LV_USE_SPINBOX              1
#define LV_USE_SPINNER              1
#define LV_USE_SWITCH               1
#define LV_USE_TABLE                1
#define LV_USE_TABVIEW              1
#define LV_USE_TEXTAREA             1

/*==================
 * THEMES & LAYOUTS
 *==================*/
#define LV_USE_THEME_DEFAULT        1
#if LV_USE_THEME_DEFAULT
    #define LV_THEME_DEFAULT_DARK               0
    #define LV_THEME_DEFAULT_GROW               1
    #define LV_THEME_DEFAULT_TRANSITION_TIME    80
#endif
#define LV_USE_THEME_SIMPLE         1
#define LV_USE_FLEX                 1
#define LV_USE_GRID                 1

/*==================
 * AUXILIARY MODULES
 *==================*/
/** System Monitor: Live FPS/CPU & LVGL Heap Monitor */
#define LV_USE_SYSMON               1
#if LV_USE_SYSMON
    #define LV_USE_PERF_MONITOR     1
    #if LV_USE_PERF_MONITOR
        #define LV_USE_PERF_MONITOR_POS LV_ALIGN_BOTTOM_RIGHT
        #define LV_USE_PERF_MONITOR_LOG_MODE 0
    #endif
    #define LV_USE_MEM_MONITOR      1
    #if LV_USE_MEM_MONITOR
        #define LV_USE_MEM_MONITOR_POS  LV_ALIGN_BOTTOM_LEFT
    #endif
#endif

/** Observer Pattern & Multi-language Static Translation (used in user_home UI) */
#define LV_USE_OBSERVER             1
#define LV_USE_TRANSLATION          1

/* Optional Built-in MIPI ILI9341 Driver (0 = using custom high-speed DMA bsp_ili9341.c) */
#define LV_USE_ILI9341              0

/* Disable heavy desktop examples/demos */
#define LV_BUILD_EXAMPLES           0
#define LV_BUILD_DEMOS              0

#endif /* LV_CONF_H */
#endif /* End of Content enable */
