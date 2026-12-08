#include "user_spinbox.h"
void user_spinbox_add_cb(lv_event_t *e){
    //获取旋转框
    lv_obj_t *spinbox1 = lv_event_get_user_data(e);
    //调用
    lv_spinbox_increment(spinbox1);
}
void user_spinbox_sub_cb(lv_event_t *e){
    lv_obj_t *spinbox1 = lv_event_get_user_data(e);
    lv_spinbox_decrement(spinbox1);
}
void user_spinbox_create(void){//旋转框
    //1.创建旋转框组件
    lv_obj_t *spinbox1 = lv_spinbox_create(lv_screen_active());
    //2.设置旋转框的范围
    lv_spinbox_set_range(spinbox1, 0, 10000);//小数点并不是浮点数，此时底层用整数储存 添加小数点表示即可
    // 3.添加小数点显示的地方
    lv_spinbox_set_dec_point_pos(spinbox1, 3);//3为小数点前有3位整数
    //修改位置到屏幕中间
    lv_obj_center(spinbox1);
    //获取旋转框大小
    uint32_t height = lv_obj_get_height(spinbox1);
    //4.添加加减的按钮
    lv_obj_t *btn_add = lv_btn_create(lv_screen_active());
    lv_obj_t *btn_sub = lv_btn_create(lv_screen_active());
    //5.设置合理大小
    lv_obj_set_size(btn_add, height, height);
    lv_obj_set_size(btn_sub, height, height);
    //设置符号
    lv_obj_set_style_bg_image_src(btn_add, LV_SYMBOL_PLUS, LV_PART_MAIN);
    lv_obj_set_style_bg_image_src(btn_sub, LV_SYMBOL_MINUS, LV_PART_MAIN);
    //6.设置按钮位置到两侧
    lv_obj_align_to(btn_add, spinbox1, LV_ALIGN_OUT_RIGHT_MID, 0, 0);
    lv_obj_align_to(btn_sub, spinbox1, LV_ALIGN_OUT_LEFT_MID, 0, 0);
    //7.添加按钮的回调函数实现加减
    lv_obj_add_event_cb(btn_add, user_spinbox_add_cb, LV_EVENT_CLICKED, spinbox1);

    lv_obj_add_event_cb(btn_sub, user_spinbox_sub_cb, LV_EVENT_CLICKED, spinbox1);
}
