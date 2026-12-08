#include "user_chart.h"
void user_chart_create(void)
{
    // 实现简单不带刻度折线图
    // 1.获取当前屏幕
    lv_obj_t *scr = lv_scr_act();
    /*简单图表创建
        //2.创建图表
        lv_obj_t * chart = lv_chart_create(scr);

        //3.设置图表样式
        lv_obj_center(chart);
        lv_obj_set_size(chart, 200, 150);
        lv_chart_set_type(chart, LV_CHART_TYPE_LINE); //设置图表类型为折线图
        //3.1 修改y轴参数
        lv_chart_set_axis_range(chart, LV_CHART_AXIS_PRIMARY_Y, 0, 100);
        lv_chart_set_axis_range(chart, LV_CHART_AXIS_SECONDARY_X, 0, 200);//两个量程不同
        //3.2设置点个数
        lv_chart_set_point_count(chart, 10);
        // 4.创建系列
        lv_chart_series_t *series1 = lv_chart_add_series(chart, lv_palette_main(LV_PALETTE_RED), LV_CHART_AXIS_PRIMARY_Y);
        lv_chart_series_t *series2 = lv_chart_add_series(chart, lv_palette_main
        (LV_PALETTE_GREEN), LV_CHART_AXIS_SECONDARY_X);
        //5.添加数据=》保证数据个数大于lv_chart_get_point_count 10
        //5.1获取数组。修改数组的值
        int32_t * y_array1 = lv_chart_get_series_y_array(chart, series1);
        int32_t *y_array2 = lv_chart_get_series_y_array(chart, series2);
        for (int i = 0; i < 10; i++)
        {
            y_array1[i] = lv_rand(0, 100); //随机数
            lv_chart_set_next_value(chart, series2, lv_rand(0, 500));
        }

        //6.刷新图表
        lv_chart_refresh(chart);
    */

    // 实现带刻度的12月份柱状图  设计层级结构
    // 2.创建屏幕 放置整个图标
    lv_obj_t *obj = lv_obj_create(scr);
    lv_obj_set_size(obj, 200, 150);
    lv_obj_center(obj);
    // 3.创建容器=> 容纳图表和刻度=》父类可以滚动
    lv_obj_t *container = lv_obj_create(obj);
    // lv_obj_center(container);
    // 3.1清空容器的所有样式
    lv_obj_remove_style_all(container);
    lv_obj_set_size(container, LV_PCT(300), LV_PCT(100));
    // 3.2设置容器的布局
    lv_obj_set_layout(container, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(container, LV_FLEX_FLOW_COLUMN);
    // 4.创建图表
    lv_obj_t *chart = lv_chart_create(container);
    lv_obj_set_width(chart, LV_PCT(100));
    lv_obj_set_flex_grow(chart, 1);              // 设置图表在容器中占据剩余空间
    lv_chart_set_type(chart, LV_CHART_TYPE_BAR); // 设置图表类型为柱状图
    // 5.创建刻度
    lv_obj_t *scale = lv_scale_create(container);
    lv_scale_set_mode(scale, LV_SCALE_MODE_HORIZONTAL_BOTTOM);
    lv_obj_set_size(scale, LV_PCT(100), 25);
    // 5.1设置刻度参数个数
    lv_scale_set_total_tick_count(scale, 12); // 设置刻度总数为12
    lv_scale_set_major_tick_every(scale, 1);  // 设置主刻度间隔为1
    static const char *month_labels[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    lv_scale_set_text_src(scale, month_labels); // 设置刻度标签文本
    // 5.2设置刻度间隔=》对齐图标
    lv_obj_set_style_pad_hor(scale, lv_chart_get_first_point_center_offset(chart), LV_PART_MAIN);

    // 4.1设置y轴参数个数
    lv_chart_series_t *series1 = lv_chart_add_series(chart, lv_palette_main(LV_PALETTE_BLUE), LV_CHART_AXIS_PRIMARY_Y);
    lv_chart_series_t *series2 = lv_chart_add_series(chart, lv_palette_main(LV_PALETTE_GREEN), LV_CHART_AXIS_PRIMARY_Y);
    for (int i = 0; i < 12; i++)
    {
        lv_chart_set_next_value(chart, series1, lv_rand(0, 100));
        lv_chart_set_next_value(chart, series2, lv_rand(0, 100));
    }
    lv_chart_refresh(chart);
}
