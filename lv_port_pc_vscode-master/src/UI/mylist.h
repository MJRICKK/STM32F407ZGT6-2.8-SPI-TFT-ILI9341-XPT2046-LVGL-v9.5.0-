#ifndef __MYLIST_H__
#define __MYLIST_H__


#include "lvgl/lvgl.h"//最核心的头文件
#include <stdio.h>
typedef struct
{
    lv_obj_t *btn;
    uint32_t count;
} mylist_t;

/*
 * @brief 创建一个mylist
 * @param parent 父对象
 * @return mylist_t * 自定义列表组件
 *
 */
mylist_t *lv_mylist_create(lv_obj_t *parent);

void lv_mylist_delete(mylist_t *mylist);

void lv_mylist_set_size(mylist_t *mylist,uint16_t width,uint16_t height);

void lv_mylist_set_pos(mylist_t *mylist,uint16_t x,uint16_t y);

#endif // __MYLIST_H__
