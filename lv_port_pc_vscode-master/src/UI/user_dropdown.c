#include "user_dropdown.h"

void user_dropdown_event1_cb(lv_event_t * e){
    //获取索引下标
    lv_obj_t * dropdown = lv_event_get_target(e);
    uint32_t index =  lv_dropdown_get_selected(dropdown);
    printf("Selected index: %d\n", index);
}






/**
 * @brief 创建一个下拉菜单UI
 *
 */
void user_dropdown_create(void){
    // lv_obj_t * scr = lv_screen_active();
    // lv_obj_t * dropdown1 = lv_dropdown_create(scr);
    // lv_obj_set_align(dropdown1, LV_ALIGN_TOP_MID);
    // lv_obj_set_y(dropdown1, 20);

    //1.直接创建下拉菜单组件
    lv_obj_t * dropdown1 = lv_dropdown_create(lv_scr_act());
    //2.设置下拉菜单组件的选项
    //lv_dropdown_set_options(dropdown1, "Apple\nBanana\nOrange\nMelon");//常量  写字符串
    lv_dropdown_set_options(dropdown1,
                                "Apple\n"
                                "Banana\n"
                                "Orange\n"
                                "Melon");//更优

    //设置下拉菜单不同方向
    lv_dropdown_set_dir(dropdown1, LV_DIR_RIGHT);//右边
    //修改三角符号 匹配下拉菜单方向
    lv_dropdown_set_symbol(dropdown1, LV_SYMBOL_RIGHT);
    //添加不同选项的回调函数
    lv_obj_add_event_cb(dropdown1, user_dropdown_event1_cb, LV_EVENT_VALUE_CHANGED, NULL);

}
