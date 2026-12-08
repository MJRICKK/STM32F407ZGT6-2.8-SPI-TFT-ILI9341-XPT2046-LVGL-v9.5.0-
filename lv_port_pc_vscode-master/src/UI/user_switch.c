#include "user_switch.h"
void switch1_event_cb(lv_event_t *e){
    lv_obj_t *sw1 = lv_event_get_target(e);
    if(lv_obj_has_state(sw1, LV_STATE_CHECKED)==1){//打开有返回值1
        //on 控制其他程序
        printf("sw1on\n");
    }
    else{
        printf("sw1off\n");
        //off 控制其他程序
    }
}
void switch2_event_cb(lv_event_t *e)
{
    lv_obj_t *sw2 = lv_event_get_target(e);
    if (lv_obj_has_state(sw2, LV_STATE_CHECKED) == 1)
    {
        // on 控制其他程序
        printf("sw2on\n");
    }
    else
    {
        printf("sw2off\n");
        // off 控制其他程序
    }
}
void msgbox_btn_yes_event_cb(lv_event_t *e)
{
    lv_obj_t *btn_yes = lv_event_get_target(e);
    printf("btn_yes\n");
    //点yes关闭 获取user_data
    lv_obj_t *msgbox = lv_event_get_user_data(e);
    lv_msgbox_close(msgbox);    
}
void msgbox_btn_no_event_cb(lv_event_t *e)
{

    printf("btn_no\n");
}
void user_switch_create(void)
{
    // 1.获取当前活动屏幕
    lv_obj_t *scr = lv_screen_active();
    // 2.创建一个开关组件
    lv_obj_t *sw1 = lv_switch_create(scr);
    lv_obj_t *sw2 = lv_switch_create(scr);
    // 设置开关的方向
    lv_switch_set_orientation(sw1, LV_SWITCH_ORIENTATION_HORIZONTAL); // 设置开关的方向为水平
    lv_switch_set_orientation(sw2, LV_SWITCH_ORIENTATION_VERTICAL);
    // 2.2设置开关的初始状态
    lv_obj_add_state(sw1, LV_STATE_CHECKED);
    lv_obj_add_state(sw2, LV_STATE_DEFAULT);

   //3.开关使用方式
   //3.1回调函数
   lv_obj_add_event_cb(sw1, switch1_event_cb, LV_EVENT_VALUE_CHANGED, NULL);
   lv_obj_add_event_cb(sw2, switch2_event_cb, LV_EVENT_VALUE_CHANGED, NULL);
}

void user_msgbox_create(void)//消息框
{
    // 1.获取当前活动屏幕
    lv_obj_t *scr = lv_screen_active();
    // 2.创建一个消息框组件
    lv_obj_t *msgbox = lv_msgbox_create(scr);
    //2.1添加标题信息
    lv_msgbox_add_title(msgbox, "Title");
    //2.2添加消息内容
    lv_msgbox_add_text(msgbox, "This is a message box");
    //2.3添加关闭按钮
    lv_msgbox_add_close_button(msgbox);
    //2.4添加用户选项
    lv_obj_t *btn_yes = lv_msgbox_add_footer_button(msgbox,"yes");
    lv_obj_t *btn_no = lv_msgbox_add_footer_button(msgbox,"no");
    //2.5设置按钮回调函数
    lv_obj_add_event_cb(btn_yes, msgbox_btn_yes_event_cb, LV_EVENT_CLICKED  , msgbox);//传父类
    lv_obj_add_event_cb(btn_no, msgbox_btn_no_event_cb, LV_EVENT_CLICKED, msgbox);
}
