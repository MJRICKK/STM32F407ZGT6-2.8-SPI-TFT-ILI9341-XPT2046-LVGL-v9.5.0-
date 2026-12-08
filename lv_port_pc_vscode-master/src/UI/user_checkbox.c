# include "user_checkbox.h"

void user_checkbox_create(void){

    lv_obj_t *obj = lv_obj_create(lv_screen_active());
    lv_obj_set_flex_flow(obj, LV_FLEX_FLOW_COLUMN);//设置为列布局
    //1.创建复选框
    lv_obj_t *checkbox1 = lv_checkbox_create(obj);
    //2.添加对应文本
    lv_checkbox_set_text(checkbox1, "apple\n");
    //2.1 设置单选按钮
    lv_obj_add_flag(checkbox1, LV_OBJ_FLAG_RADIO_BUTTON);//按下其他被弹起
    // 1.创建复选框
    lv_obj_t *checkbox2 = lv_checkbox_create(obj);
    // 2.添加对应文本
    lv_checkbox_set_text(checkbox2, "orange\n");
    // 2.1 设置单选按钮
    lv_obj_add_flag(checkbox2, LV_OBJ_FLAG_RADIO_BUTTON); // 按下其他被弹起
}
void user_roller_create(void){//滚动条
    // 滚动条
    lv_obj_t *roller1 = lv_roller_create(lv_screen_active());
    lv_roller_set_options(roller1,
                          "January\n"
                          "February\n"
                          "March\n"
                          "April\n"
                          "May\n"
                          "June\n"
                          "July\n"
                          "August\n"
                          "September\n"
                          "October\n"
                          "November\n"
                          "December",
                          LV_ROLLER_MODE_INFINITE);//设置环形滚动 到头可以绕回开头

    lv_roller_set_visible_row_count(roller1, 4);
    lv_obj_center(roller1);
}
