#include "user_tableview.h"
void win_close_event_cb(lv_event_t *e)
{
    lv_obj_t *win = lv_event_get_user_data(e);
    lv_obj_delete_async(win); // 异步删除窗口
}
void user_tableview_create(void)
{
    /*tableview

        // 1.获取屏幕
        lv_obj_t *scr = lv_screen_active();
        // 2.创建一个表格视图
        lv_obj_t *tableview = lv_tabview_create(scr);
        //修改背景颜色
        lv_obj_set_style_bg_color(tableview, lv_palette_main(LV_PALETTE_GREY), LV_PART_MAIN);
        //设置标签栏位置
        lv_tabview_set_tab_bar_position(tableview, LV_DIR_LEFT);
        //设置标签栏的大小
        lv_tabview_set_tab_bar_size(tableview, LV_PCT(20));

        // 3.添加标签页
        // lv_tabview_add_tab可以接收返回值、返回值指代这一页内容
        lv_obj_t *tab1 = lv_tabview_add_tab(tableview, "P1");
        lv_obj_t *tab2 = lv_tabview_add_tab(tableview, "P2");
        lv_obj_t *tab3 = lv_tabview_add_tab(tableview, "P3");
        //4.修改每一页颜色
        lv_obj_set_style_bg_color(tab1, lv_palette_main(LV_PALETTE_GREEN), LV_PART_MAIN);
        lv_obj_set_style_bg_color(tab2, lv_palette_main(LV_PALETTE_BLUE), LV_PART_MAIN);
        lv_obj_set_style_bg_color(tab3, lv_palette_main(LV_PALETTE_RED), LV_PART_MAIN);
        //此时还是看到父对象的颜色，需要切换到这一页才能看到这一页的颜色
        //需要调用bg_opa函数设置透明度
        lv_obj_set_style_bg_opa(tab1, LV_OPA_COVER, LV_PART_MAIN);
        lv_obj_set_style_bg_opa(tab2, LV_OPA_COVER, LV_PART_MAIN);
        lv_obj_set_style_bg_opa(tab3, LV_OPA_COVER, LV_PART_MAIN);
        //5.创建组件
        lv_obj_t *lable1 = lv_label_create(tab1);
        lv_label_set_text(lable1, "Page 1");
        lv_obj_center(lable1);
        lv_obj_t *lable2 = lv_label_create(tab2);
        lv_label_set_text(lable2, "Page 2");
        lv_obj_center(lable2);
        lv_obj_t *lable3 = lv_label_create(tab3);
        lv_label_set_text(lable3, "Page 3");
        lv_obj_center(lable3);
        //获取标签栏  修改背景颜色
        lv_obj_t *tab_bar = lv_tabview_get_tab_bar(tableview);
        lv_obj_set_style_bg_color(tab_bar, lv_palette_main(LV_PALETTE_BLUE_GREY), LV_PART_MAIN);
    */

    /*瓦片视图
        //瓦片视图
        lv_obj_t *tv = lv_tileview_create(lv_screen_active());

        lv_obj_t *tile1 = lv_tileview_add_tile(tv, 0, 0, LV_DIR_BOTTOM);
        lv_obj_t *label = lv_label_create(tile1);
        lv_label_set_text(label, "Scroll down");
        lv_obj_center(label);

        lv_obj_t *tile2 = lv_tileview_add_tile(tv, 0, 1, (lv_dir_t)(LV_DIR_TOP | LV_DIR_RIGHT));//类似链表
        lv_obj_t *btn = lv_button_create(tile2);
        label = lv_label_create(btn);
        lv_label_set_text(label, "Scroll up or right");
        lv_obj_set_size(btn, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
        lv_obj_center(btn);

        lv_obj_t *tile3 = lv_tileview_add_tile(tv, 1, 1, LV_DIR_LEFT);
        lv_obj_t *list = lv_list_create(tile3);
        lv_obj_set_size(list, LV_PCT(100), LV_PCT(100));
        lv_list_add_button(list, NULL, "One");
        lv_list_add_button(list, NULL, "Two");
        lv_list_add_button(list, NULL, "Three");
        lv_list_add_button(list, NULL, "Four");
        lv_list_add_button(list, NULL, "Five");
        lv_list_add_button(list, NULL, "Six");
        lv_list_add_button(list, NULL, "Seven");
        lv_list_add_button(list, NULL, "Eight");
        lv_list_add_button(list, NULL, "Nine");
        lv_list_add_button(list, NULL, "Ten");
    */

    // 窗口
    lv_obj_t *win = lv_win_create(lv_screen_active());
    lv_obj_t *title = lv_win_add_title(win, "Window");
    lv_obj_align(title, LV_ALIGN_CENTER, 0, 0);
    // 添加一个关闭按钮
    lv_obj_t *close_btn = lv_win_add_button(win, LV_SYMBOL_CLOSE, 40);
    // 添加回调函数
    lv_obj_add_event_cb(close_btn, win_close_event_cb, LV_EVENT_CLICKED, win); // 参数win才能关闭窗口

    lv_obj_t *cont = lv_win_get_content(win); /*Content can be added here*/
    lv_obj_t *label = lv_label_create(cont);
    lv_label_set_text(label, "This is\n"
                             "a pretty\n"
                             "long text\n"
                             "to see how\n"
                             "the window\n"
                             "becomes\n"
                             "scrollable.\n"
                             "\n"
                             "\n"
                             "Some more\n"
                             "text to be\n"
                             "sure it\n"
                             "overflows. :)");
}
