/**
 * @file main.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#ifndef _DEFAULT_SOURCE
#define _DEFAULT_SOURCE /* needed for usleep() */
#endif

#include <stdlib.h>
#include <stdio.h>
#ifdef _MSC_VER
#include <Windows.h>
#else
#include <unistd.h>
#include <pthread.h>
#endif
#include "lvgl/lvgl.h"
#include "lvgl/examples/lv_examples.h"
#include "lvgl/demos/lv_demos.h"
#include <SDL.h>

#include "hal/hal.h"

#include "UI/ui.h"          //在UI这个文件夹下的ui.h头文件中定义了ui_init()函数,用于初始化ui界面
#include "UI/static_easy.h" //在UI这个文件夹下的static_easy.h头文件中定义了static_easy_ui_create()函数,用于创建不同的ui静态组件
#include "UI/anim.h"        //在UI这个文件夹下的anim.h头文件中定义了anim_create()函数,用于创建动画
#include "UI/user_lottie.h" //在UI这个文件夹下的user_lottie.h头文件中定义了user_lottie_create()函数,用于创建lottie动画
#include "UI/calendar.h"    //在UI这个文件夹下的calendar.h头文件中定义了calendar_create()函数,用于创建日历
#include "UI/user_table.h"  //在UI这个文件夹下的user_table.h头文件中定义了user_table_create()函数,用于创建用户表格
#include "UI/user_chart.h"  //在UI这个文件夹下的user_chart.h头文件中定义了user_chart_create()函数,用于创建用户图表
#include "UI/user_tableview.h" //在UI这个文件夹下的user_tableview.h头文件中定义了user_tableview_create()函数,用于创建用户表格视图
#include "UI/user_switch.h" //在UI这个文件夹下的user_switch.h头文件中定义了user_switch_create()函数,用于创建用户开关组件
#include "UI/user_dropdown.h"
#include "UI/user_checkbox.h"
#include "UI/user_spinbox.h"
#include "UI/user_list.h"
#include "UI/user_pinyin_keyboard.h"
#include "UI/user_home.h"
#include "UI/myui.h" //在UI这个文件夹下的myui.h头文件中定义了myui_create()函数,用于创建用户自定义界面




/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *  STATIC VARIABLES
 **********************/

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

#if LV_USE_OS != LV_OS_FREERTOS

int main(int argc, char **argv)
{
  /*
  1.初始化时钟外设
  2.调用lv_init()函数初始化lvgl库,初始化config文件中定义的各种参数
  3.调用sdl_hal_init()or自己的设备函数初始化sdl库,注册完所有输入设备
  4.创建ui界面,可以使用lvgl自带的demo,也可以自己创建
  5.在while循环中调用lv_timer_handler()函数,
  该函数会处理所有的返回值,返回值为下一次需要运行的时间,单位为毫秒
  lv_timer_handler()直接影响帧数-1s内运行60帧,则帧率为60fps
  和sleep_time_ms搭配使用,可以实现稳定的帧率控制
  参数设置在config文件中,默认是60fps,即每16.666ms刷新一次
  刷新周期可以设置为16ms,24ms,32ms等,根据实际需求调整
  还有读取输入设备的状态,处理事件等=》触摸屏鼠标
  触发回调事件
  处理动画
  运行用户创建的简单定时器
  */

  (void)argc; /*Unused*/
  (void)argv; /*Unused*/

  /*Initialize LVGL*/
  lv_init();

  /*Initialize the HAL (display, input devices, tick) for LVGL*/
  sdl_hal_init(320, 480);

  /* Run the default demo */   // 默认运行一个demo
                               /* To try a different demo or example, replace this with one of: */
  /* - lv_demo_benchmark(); */ // 基准测试demo
                               /* - lv_demo_stress(); */
                               /* - lv_example_label_1(); */
                               /* - etc. */

  // lv_demo_widgets();
  // static_easy_ui_create();//创建不同的ui静态组件
  // ui_init();//初始化ui界面
  // anim_create();//创建动画

  // user_lottie_create();//创建lottie动画
  // user_table_create(); // 创建用户表格
  // calendar_create(); // 创建日历
  //user_table_create(); // 创建用户表格
  //user_chart_create(); // 创建用户图表
  //user_tableview_create(); // 创建用户表格视图
  //user_switch_create();
  //user_msgbox_create();//创建用户消息框组件
  //user_dropdown_create();
  //user_roller_create();//创建滚动条
  //user_checkbox_create();//复选框
  //user_roller_create();
  ///user_spinbox_create();
  //user_list_create();
  //user_pinyin_keyboard_create();
  //user_home_create();//创建用户首页
  myui_create();//创建用户自定义界面
  /*
    lv_obj_t *  scr = lv_screen_active();
    lv_obj_t * child = lv_obj_get_child(scr, 0);//获取scr的第一个子级,下标从0开始,所以1是第二个子级
    lv_obj_set_size(child, 200, 200);
  */

  while (1)
  {
    /* Periodically call the lv_task handler.
     * It could be done in a timer interrupt or an OS task too.*/
    uint32_t sleep_time_ms = lv_timer_handler(); // 在循环调用lv_timer_handler()
    // 返回值为下一次需要运行的时间，单位为毫秒
    if (sleep_time_ms == LV_NO_TIMER_READY)
    {
      sleep_time_ms = LV_DEF_REFR_PERIOD;
    }
#ifdef _MSC_VER
    Sleep(sleep_time_ms);
#else
    usleep(sleep_time_ms * 1000); // 休眠延时单位为微秒所有*1000
#endif
  }

  return 0;
}

#endif

/**********************
 *   STATIC FUNCTIONS
 **********************/
