#include "user_list.h"
void user_list_btn1_cb(lv_event_t *e)
{
    // 获取按钮
    lv_obj_t *btn1 = lv_event_get_user_data(e);
    // 调用
    printf("Bluetooth\n");
}
 void user_list_btn2_cb(lv_event_t *e)
{
    // 获取按钮
    lv_obj_t *btn2 = lv_event_get_user_data(e);
    // 调用
    printf("battery\n");
}
void user_list_btn3_cb(lv_event_t *e)
{
    // 获取按钮
    lv_obj_t *btn3 = lv_event_get_user_data(e);
    // 调用
    printf("WiFi\n");
}
void user_list_create(void)
{
    // 创建列表
    lv_obj_t *list1 = lv_list_create(lv_screen_active());
    // 设置位置大小
    lv_obj_set_size(list1, 200, 200);
    lv_obj_center(list1);
    // 1.添加标题
    lv_list_add_text(list1, "Title:");
    // 2.添加按钮
    lv_obj_t *btn1 = lv_list_add_button(list1, LV_SYMBOL_BLUETOOTH, "Bluetooth");
    // 添加回调函数
    lv_obj_add_event_cb(btn1, user_list_btn1_cb, LV_EVENT_CLICKED, btn1);
    // 2.添加按钮
    lv_obj_t *btn2 = lv_list_add_button(list1, LV_SYMBOL_BATTERY_1, "battery");
    // 添加回调函数
    lv_obj_add_event_cb(btn2, user_list_btn2_cb, LV_EVENT_CLICKED, btn2);
    // 2.添加按钮
    lv_obj_t *btn3 = lv_list_add_button(list1, LV_SYMBOL_WIFI, "WiFi");
    // 添加回调函数
    lv_obj_add_event_cb(btn3, user_list_btn3_cb, LV_EVENT_CLICKED, btn3);
}
