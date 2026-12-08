#ifndef UI_H
#define UI_H

#include "lvgl/lvgl.h"//最核心的头文件
#include <stdlib.h>
#include <stdio.h>

//不推荐的使用方式=-》将组件至真作为全局变量,在其他函数中直接使用
//lv_obj_t *slider;

/*
 * @brief 初始化ui界面
 * @param void
 * @return void
 */
void ui_init(void);


#endif // UI_H
