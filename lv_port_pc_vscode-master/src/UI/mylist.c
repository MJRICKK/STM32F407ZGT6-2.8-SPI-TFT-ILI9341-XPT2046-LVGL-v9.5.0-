#include "mylist.h"


static void mylist_callback(lv_event_t *e) // 声明回调函数
{
    //获取user_data
    mylist_t *mylist = lv_event_get_user_data(e);
    mylist->count++;
    printf("count: %d\n", mylist->count);

}





/*
 * @brief 创建一个mylist => 创建一个按钮 => 实现累加功能
 * @param parent 父对象
 * @return mylist_t * 自定义列表组件
 *
 */
mylist_t *lv_mylist_create(lv_obj_t *parent){

    //创建mylist作为返回值 放堆里
    mylist_t *mylist = lv_malloc_zeroed(sizeof(mylist_t));



    //1.创建一个底层结构体 =》屏幕
    lv_obj_t * obj = lv_obj_create(parent);

    //2.根据按钮需要的样式修改
    //2.1 删除边框
    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN);
    //2.2修改颜色
    lv_obj_set_style_bg_color(obj, lv_palette_main(LV_PALETTE_PINK), LV_PART_MAIN);
    //2.3设置默认大小
    lv_obj_set_size(obj, 40, 20);
    lv_obj_set_pos(obj, 0, 0);

    //2.4添加阴影
    lv_obj_set_style_shadow_color(obj, lv_palette_main(LV_PALETTE_GREY), LV_PART_MAIN);
    lv_obj_set_style_shadow_width(obj, 5, LV_PART_MAIN);
    lv_obj_set_style_shadow_offset_x(obj, 2, LV_PART_MAIN);
    lv_obj_set_style_shadow_offset_y(obj, 2, LV_PART_MAIN);

    //3.添加标志 可点击
    lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(obj, mylist_callback, LV_EVENT_CLICKED,mylist); // 添加回调函数

    mylist->btn = obj;
    mylist->count = 0;

    //返回mylist指针
    return mylist;
}


/**
 * @brief 删除一个mylist
 *
 * @param mylist_t
 */
void lv_mylist_delete(mylist_t *mylist){
    //1.删除掉内部obj
    lv_obj_delete_async(mylist->btn);//异步删除
    //2.清空内存
    lv_free(mylist);

}



/**
 * @brief 设置mylist的大小
 *
 * @param mylist
 * @param width 宽度
 * @param height 高度
 */
void lv_mylist_set_size(mylist_t *mylist,uint16_t width,uint16_t height){
    lv_obj_set_size(mylist->btn, width, height);
}

/**
 * @brief 设置mylist的位置
 *
 * @param mylist
 * @param x 横坐标
 * @param y 纵坐标
 */
void lv_mylist_set_pos(mylist_t *mylist,uint16_t x,uint16_t y){
    lv_obj_set_pos(mylist->btn, x, y);
}
