#include "anim.h"
static lv_anim_t anim_template; // 创建一个动画模板
static lv_anim_t *running_anim=NULL; // 指向当前运行的动画

void anim_exec_xcb(void *obj, int32_t value)
{

    lv_obj_set_x((lv_obj_t *)obj, value);
}
/**
 * @brief 按钮按下的回调函数
 *
 * @param e
 */
void anim_click_event(lv_event_t *e)
{
    (void)e;
    static bool pause_flag = false;

    if (running_anim == NULL) {
        running_anim = lv_anim_start(&anim_template);
        pause_flag = false;
    }
    else if (pause_flag) {
        lv_anim_resume(running_anim);
        pause_flag = false;
    }
    else {
        lv_anim_pause(running_anim);
        pause_flag = true;
    }
}
/**
 * @brief 动画运行结束的回调函数
 *
 * @param anim
 */
void completed_cb(lv_anim_t *anim)
{
    running_anim = NULL; // 动画运行结束后将指针置空
}

/**
 * @brief 动画创建
 *
 */
void anim_create(void)
{

    // 1.获取屏幕
    lv_obj_t *scr = lv_screen_active();
    // 2.创建一个按钮
    lv_obj_t *btn = lv_btn_create(scr);
    lv_obj_align(btn, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_size(btn, 40, 40);
    // 按键添加回调函数触发动画
    lv_obj_add_event_cb(btn, anim_click_event, LV_EVENT_CLICKED, NULL);

    // 3.创建一行标签
    lv_obj_t *label = lv_label_create(scr);
    lv_label_set_text(label, "Hello World");
    // 3.1设置标签的初始位置
    lv_obj_set_x(label, -140);
    // 4.创建一个动画
    lv_anim_init(&anim_template);
    // 4.1设置动画函数
    lv_anim_set_exec_cb(&anim_template, anim_exec_xcb);
    // 4.2添加动画控制对象
    lv_anim_set_var(&anim_template, label);
    // 4.3动画运行时间
    lv_anim_set_duration(&anim_template, 500); // 设置动画运行时间为500ms
    // 4.4设置动画起始位置和结束位置
    lv_anim_set_values(&anim_template, -140, 140); // 设置动画起始
    // 4.5添加反向运行
    lv_anim_set_reverse_duration(&anim_template, 500); // 设置动画运行时间为500ms
    lv_anim_set_reverse_delay(&anim_template, 200);    // 设置反向运行延迟时间为200ms
    // 4.6添加动画运行结束的回调函数
    lv_anim_set_completed_cb(&anim_template, completed_cb);
}
