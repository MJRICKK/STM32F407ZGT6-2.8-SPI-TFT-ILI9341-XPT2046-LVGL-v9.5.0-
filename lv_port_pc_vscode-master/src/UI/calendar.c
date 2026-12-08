#include "calendar.h"
#include "stdio.h"
void calendar_event_cb(lv_event_t * e)
{
    //使用current_target获取当前日
    lv_obj_t * obj = lv_event_get_current_target(e);
    static lv_calendar_date_t date;
    lv_calendar_get_pressed_date(obj, &date);
    printf("Pressed date: %04d-%02d-%02d\n", date.year, date.month, date.day);
    //将点击日期高亮
    lv_calendar_set_highlighted_dates(obj, &date, 1);
}


void calendar_create(void){
    //1.创建日历
    lv_obj_t *calendar = lv_calendar_create(lv_screen_active());
    //2.设置日历的对齐方式和位置
    lv_obj_align(calendar, LV_ALIGN_CENTER, 0, 0);
    //3.设置日历的大小
    lv_obj_set_size(calendar, 300, 300);
    //4.设置日历的日期
    lv_calendar_set_today_date(calendar, 2026, 11, 29);
    //4.1设置日历显示月份
    lv_calendar_set_month_shown(calendar,2026, 11);
    //5.添加年、月份的选择
    //需要cfg文件中LV_USE_CALENDAR_HEADER_DROPDOWN宏定义为1,否则无法使用
    //lv_calendar_add_header_dropdown(calendar);
    //需要cfg文件中LV_USE_CALENDAR_HEADER_ARROW宏定义为1,否则无法使用
    lv_calendar_add_header_arrow(calendar);

    //6.修改为中国农历
    //需要cfg文件中LV_USE_CALENDAR_CHINESE宏定义为1,否则无法使用
    lv_calendar_set_chinese_mode(calendar,true);
    //修改字体类型 包含中文字体
    lv_obj_set_style_text_font(calendar, &lv_font_source_han_sans_sc_14_cjk, LV_PART_MAIN | LV_STATE_DEFAULT);

    //7.添加点击事件
    lv_obj_add_event_cb(calendar, calendar_event_cb, LV_EVENT_VALUE_CHANGED, NULL);





}
