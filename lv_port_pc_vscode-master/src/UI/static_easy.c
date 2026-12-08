#include "static_easy.h"

//lable展示数字
uint16_t label_value = 0;
void btn_click_event(lv_event_t * e)
{
    //获取按钮对象
    lv_obj_t * btn = lv_event_get_target(e);
    //获取按钮的子对象lable
    lv_obj_t * label = lv_obj_get_child(btn, 0);
    //增加数字
    label_value++;
    //更新lable的文本内容
    lv_label_set_text_fmt(label, "xxxxxxxxvalue:%d", label_value);
}

/**
 * @brief 演示不同的ui静态组件
 *
 */
void static_easy_ui_create(void){

    //1.获取屏幕
    lv_obj_t * scr = lv_screen_active();
    /*折线和LED
    //2.创建折线
    lv_obj_t * line = lv_line_create(scr);
    // static const lv_point_precise_t lv_points_pr[] = {
    //     {10, 10}, {100, 50}, {200, 10} //点需要为静态，不然会在函数返回后被释放，导致折线无法显示   //放开头或者静态均可
    // };//折线经过的点-数组，必须在函数返回后仍然有效
    // //设置折线经过的点-数组
    // lv_line_set_points(line, lv_points_pr, 3);
    // //设置折线的样式
    // lv_obj_set_style_line_width(line, 3, LV_PART_MAIN);
    // lv_obj_set_style_line_color(line, lv_palette_main(LV_PALETTE_RED), LV_PART_MAIN);
    // lv_obj_set_style_line_rounded(line, true, LV_PART_MAIN);

    //简单的条形图
    lv_obj_t * bar1 = lv_bar_create(scr);
    lv_obj_set_size(bar1, 200, 20);
    lv_obj_center(bar1);
    lv_bar_set_value(bar1, 75, LV_ANIM_ON);//设置条形图的值为50，动画开启

    // 简单的led灯
    //Create a LED and switch it OFF
    lv_obj_t *led1 = lv_led_create(lv_screen_active());
    lv_obj_align(led1, LV_ALIGN_CENTER, -80, 0);
    lv_led_off(led1);

    //Copy the previous LED and set a brightness
    lv_obj_t *led2 = lv_led_create(lv_screen_active());
    lv_obj_align(led2, LV_ALIGN_CENTER, 0, 0);
    lv_led_set_brightness(led2, 150);
    lv_led_set_color(led2, lv_palette_main(LV_PALETTE_RED));

    //Copy the previous LED and switch it ON
    lv_obj_t *led3 = lv_led_create(lv_screen_active());
    lv_obj_align(led3, LV_ALIGN_CENTER, 80, 0);
    lv_led_on(led3);
*/

    //设置标签lable


    //添加一个按钮 =》显示文本 表示被按下次数
    lv_obj_t * btn = lv_btn_create(scr);
    lv_obj_set_size(btn, 160, 40);
    lv_obj_align(btn, LV_ALIGN_CENTER, 0, 0);
    //创建lable
    lv_obj_t * label = lv_label_create(btn);
    //两种选择添加字符串信息 =》 非静态（使用动态储存空间拷贝内容）、静态（直接到静态内存区获取）
    lv_label_set_text_fmt(label, "xxxxxxxx#ff0000 red#value:%d  %s", label_value, LV_SYMBOL_CALL); // 设置标签的文本内容   //LV_SYMBOL_  为符号，%s可以直接调用

    lv_obj_center(label);

    //添加按钮的点击回调
    lv_obj_add_event_cb(btn, btn_click_event, LV_EVENT_CLICKED, NULL);

    //设置label的大小 小于外部容器
    lv_obj_set_size(label, LV_PCT(60), LV_PCT(80));
    lv_label_set_long_mode(label, LV_LABEL_LONG_MODE_SCROLL_CIRCULAR); // 设置标签的长文本模式为循环滚动

    //修改颜色
    lv_label_set_recolor(label, true); // 允许标签的文本重新着色



}
