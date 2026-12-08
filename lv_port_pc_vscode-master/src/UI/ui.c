#include "ui.h"
#include "mylist.h"

// 构建新文件方便后续移植

static void btn_callback(lv_event_t *event) // 挤出时事件 按钮被按下 触发回调
{
  // 获取user_data
  char *str = lv_event_get_user_data(event); // 返回型为任意类型指针
  // 获取当前是哪个对象出发了回调函数
  lv_obj_t *btn1 = lv_event_get_target(event);
  printf("btn callback: %s\n", str);
  // 获取父类
  lv_obj_t *parent = lv_obj_get_parent(btn1);
  lv_obj_t *slider = lv_obj_get_child(parent, 1); // 0是btn1,1是slider 此时修改slider的值
  // 修改slider的值
  lv_slider_set_value(slider, lv_slider_get_value(slider) + 1, LV_ANIM_ON);
  lv_obj_send_event(slider, LV_EVENT_VALUE_CHANGED, NULL); // 发送事件 触发回调
                                                           // 值发生回调并且触发   串联两个组件
}

static void slider_callback(lv_event_t *event) // 滑块值发生变化 触发回调
{
  // 获取滑块当前的值
  lv_obj_t *slider = lv_event_get_target(event);
  int32_t value = lv_slider_get_value(slider);
  printf("slider value: %d\n", value);
}

static void scroll_callback(lv_event_t *event) // 滚动结束 触发回调
{
  // 精准获取当前一次滚动 =》 滚动的方向和距离
  lv_obj_t *scroll = lv_event_get_target(event);

  static int32_t last_scroll_x = 0;
  static int32_t last_scroll_y = 0;

  int32_t current_scroll_x = lv_obj_get_scroll_x(scroll); // 获取滚动的x轴距离 像素
  int32_t current_scroll_y = lv_obj_get_scroll_y(scroll); // 获取滚动的y轴距离

  int32_t diff_x = current_scroll_x - last_scroll_x;
  int32_t diff_y = current_scroll_y - last_scroll_y;

  if (diff_x > 0)
  {
    printf("scroll right: %d\n", diff_x);
  }
  else if (diff_x < 0)
  {
    printf("scroll left: %d\n", -diff_x);
  }
  if (diff_y > 0)
  {
    printf("scroll down: %d\n", diff_y);
  }
  else if (diff_y < 0)
  {
    printf("scroll up: %d\n", -diff_y);
  }
}

/*
 * @brief 初始化ui界面
 * @param void
 * @return void
 */
void ui_init(void)
{
  /*  初始属性介绍

    //可自定义页面设备，不使用  lv_demo_widgets();
    //1.获取当前硬件整个屏幕
    lv_obj_t * scr = lv_screen_active();
    //2.创建一个新的框=》会有默认大小100*100和样式圆角灰色边框
    //用作划分区域实现不同ui元素的布局
    lv_obj_t * obj = lv_obj_create(scr);

    //3.创建一个按钮=》会有默认大小和样式
    lv_obj_t * btn = lv_button_create(obj);
    //3.1设置按钮的大小和位置  obj用来通用设置
    lv_obj_set_size(btn,20, 20);
    //指代左上角点的坐标
    lv_obj_set_pos(btn, 30, 30);

    //4.创建滑块
    lv_obj_t * slider = lv_slider_create(obj);
    //4.1设置通用属性=》滑块的大小和位置  obj用来通用设置
    lv_obj_set_size(slider, 60, 10);
    lv_obj_set_pos(slider, 10, 60);
    //4.2设置独有属性=》滑块的
    lv_slider_set_range(slider, 0, 100);//滑动顿挫感

    lv_slider_set_value(slider, 2, LV_ANIM_ON);//设置滑块的初始值为2,是否使用动画

    //5.延时删除组件  可以及时收回内存
    lv_obj_delete_delayed(slider, 300000);//3秒后删除滑块

    //6.父级和子级的关系  可以设置父级和子级的关系,父级删除,子级也会删除
    //6.1子级显示在父级上
    //lv_obj_set_parent(btn, obj);
    //6.2通过父级找子级的下标方式获取到子级
    //lv_obj_t * child = lv_obj_get_child(obj, 0);

  */
  /* 图层展示=》子级的显示顺序=》父级的显示顺序=》屏幕的显示顺序
    //1.获取当前硬件整个屏幕
    lv_obj_t * scr = lv_screen_active();
    //唯一父级   长子如父、父级在下、子级在上
    //此时显示OBJ3不会被遮挡

    //2.创建一个新的框=》会有默认大小100*100和样式圆角灰色边框
    //用作划分区域实现不同ui元素的布局
    lv_obj_t * obj1 = lv_obj_create(scr);
    lv_obj_set_size(obj1,100,100);
    lv_obj_set_pos(obj1, 20, 20);

    //3.创建第二个子级
    lv_obj_t * obj2 = lv_obj_create(scr);
    lv_obj_set_pos(obj2, 30, 30);

    //4.创建第三个子级
    lv_obj_t * obj3 = lv_obj_create(scr);
    lv_obj_set_pos(obj3, 40, 40);

    //父级通过下标形式可以获取到需要的子级

    //只移动obj3的位置到最下层位置，不改变其他子级的位置
    //lv_obj_move_to_index(obj3, 0);//将obj3移动到下标为0的位置,即最底层
    //此时显示OBJ3会被遮挡

    //交换两个子级的位置
    lv_obj_swap(obj1, obj3);//为交换两个优先级
  */

  /* 位置和大小







    //1.获取当前硬件整个屏幕  唯一父级   长子如父、父级在下、子级在上
    lv_obj_t * scr = lv_screen_active();



    //2.创建一个新的框=》会有默认大小100*100和样式圆角灰色边框
    //用作划分区域实现不同ui元素的布局
    lv_obj_t * obj1 = lv_obj_create(scr);
    lv_obj_set_size(obj1,200,200);
    lv_obj_set_pos(obj1, 0, 0);

    //2.1修改屏幕的边框大小
    lv_obj_set_style_border_width(obj1, 0, LV_PART_MAIN);//最后一个样式类型，0表示本体

    //2.2修改屏幕的圆角大小
    lv_obj_set_style_radius(obj1, 0, LV_PART_MAIN);//最后一个样式类型，0表示本体

    //2.3修改屏幕的内边距 PAD_ALL即上下左右的内边距
    lv_obj_set_style_pad_all(obj1, 0, LV_PART_MAIN);//最后一个样式类型，0表示本体

    //2.4移动obj1位置
    lv_obj_set_pos(obj1, 100, 100);

     //3.创建一个按钮
     lv_obj_t * btn = lv_button_create(obj1);
     //40，40使用像素点表示大小 =》可以使用百分比=》相对于父元素的百分比大小
     //lv_obj_set_size(btn, 40, 40);
     lv_obj_set_size(btn, LV_PCT(50), LV_PCT(50));//百分比表示相对于父元素的大小
     lv_obj_set_pos(btn, 0, 0);//此时包含边框和内边距，显示时左上角并不在00上

     //子元素设置的相对位置是相对于父元素的坐标 不是绝对坐标
     //lv_obj_set_pos(btn,200, 200);//00相对于左上角  超出范围时需滚动到可见区域

      //相对位置
      lv_obj_align(btn, LV_ALIGN_TOP_MID, 0, 10);//10为向下移10像素单位
      //相对更加底层 xy可修正 后两个参数分别表示x轴和y轴的修正值
      //往下为正数，往上为负数
      //LV_ALIGN_TOP_MID即obj1的相对位置

      lv_obj_set_align(btn, LV_ALIGN_CENTER);//没有修正值，默认居中对齐
  */

  /* 部件和状态=》部件和状态的样式设置
  //1.获取当前硬件整个屏幕  唯一父级   长子如父、父级在下、子级在上
    lv_obj_t * scr = lv_screen_active();



    //2.创建一个新的框=》会有默认大小100*100和样式圆角灰色边框
    //用作划分区域实现不同ui元素的布局
    lv_obj_t * obj1 = lv_obj_create(scr);

    //2.1修改屏幕不同部件样式

    //背景颜色
    //lv_color_make(0xff, 0x00, 0x00)表示分别表示红色、绿色、蓝色的值RGB
    //也可以直接使用等预定义的颜色值，颜色盘
    //不同部件指的是最后一个参数LV_PART_MAIN 此时修改了背景颜色
    lv_obj_set_style_bg_color(obj1, lv_palette_main(LV_PALETTE_PINK), LV_PART_MAIN);
    //滚动条默认不显示，可以自己设定永久显示也可以放置一个超出范围组件
    lv_obj_set_style_bg_color(obj1, lv_palette_main(LV_PALETTE_BLUE), LV_PART_SCROLLBAR);

    //2.2创建一个超出范围的组件
    lv_obj_t * btn = lv_button_create(obj1);
    lv_obj_set_pos(btn, 1000, 1000);

    //3.在最底层屏幕上创建一个滑块
    lv_obj_t * slider = lv_slider_create(scr);
    lv_obj_set_size(slider, 100, 10);
    lv_obj_set_pos(slider, 200, 200);//滑块形状确认移动位置 此时为横向滑块

    //修改不同颜色
    lv_obj_set_style_bg_color(slider, lv_palette_main(LV_PALETTE_LIME), LV_PART_MAIN);
    lv_obj_set_style_bg_color(slider, lv_palette_main(LV_PALETTE_CYAN), LV_PART_INDICATOR); //指示器
    //设置按钮的不透明度
    lv_obj_set_style_opa(slider, LV_OPA_40, LV_PART_KNOB); //不透明设置 越小越透明
    lv_obj_set_style_bg_color(slider, lv_palette_main(LV_PALETTE_ORANGE), LV_PART_KNOB); //旋钮

    //同一个部件在不同状态下也可以设置不同样式
    lv_obj_t * btn2 = lv_button_create(scr);
    lv_obj_set_size(btn2, 40, 40);
    lv_obj_set_pos(btn2, 50, 200);

    //调用函数会需要填写一个selector参数，表示修改部件和状态的组合，必须填写
    //按钮在默认状态LV_PART_MAIN下是红色的   每次lv_obj_set_style_bg_color分两部分设置
    lv_obj_set_style_bg_color(btn2, lv_color_darken(lv_palette_main(LV_PALETTE_RED), 100), LV_PART_MAIN);
    //按钮在按下状态LV_PART_MAIN下是绿色的=>按下部件的时候 设置了一个部件的一种状态样式
    lv_obj_set_style_bg_color(btn2, lv_color_lighten(lv_palette_main(LV_PALETTE_GREEN), 100), LV_PART_MAIN | LV_STATE_PRESSED); //释放状态

    //将一种颜色 设置给一个样式 =》将这个样式给到一个按钮
    //lv_style_set_bg_color();


    //设置组件中的不同外观 两套API  1.初始化style设置值 之后添加到组件中；2.本地样式obj_set_style函数直接设置组件（更优）

  */

  /*  过渡效果=》按下渐变状态
     // 1.获取当前硬件整个屏幕  唯一父级   长子如父、父级在下、子级在上
     lv_obj_t *scr = lv_screen_active();

     // 2.创建一个按钮
     lv_obj_t *btn = lv_button_create(scr);
     lv_obj_set_style_bg_color(btn, lv_color_darken(lv_palette_main(LV_PALETTE_PINK), 50), LV_PART_MAIN);
     // 按钮在按下状态LV_PART_MAIN下是绿色的=>按下部件的时候 设置了一个部件的一种状态样式
     lv_obj_set_style_bg_color(btn, lv_color_lighten(lv_palette_main(LV_PALETTE_PURPLE), 50), LV_PART_MAIN | LV_STATE_PRESSED); // 释放状态
    static const lv_style_prop_t trans_props[] = {
        // 修改背景颜色和不透明度
        LV_STYLE_BG_OPA,
        LV_STYLE_BG_COLOR,
        0,
    };
    static lv_style_transition_dsc_t trans1;
    // 声明渐变动画的结构体 lv_anim_path_ease_out渐变的函数
    // 1）存贮过度效果结构体 2）存过渡效果的数组 3）实现渐变过渡的函数 4）动画持续时间 5）动画延迟时间 6）过度函数使用的参数 一般为NULL
    // lv_style_transition_dsc_init(&trans1, trans_props, lv_anim_path_ease_out, duration_ms, delay_ms);
    lv_style_transition_dsc_init(&trans1, trans_props, lv_anim_path_ease_out, 500, 10, NULL);

    static lv_style_t style1; // 初始化一个结构体
    lv_style_init(&style1);   // 调用官方初始化函数
    // 添加过渡效果到样式中
    lv_style_set_transition(&style1, &trans1);
    // 将样式应用到按钮上=》进入到默认状态的时候有默认效果
    lv_obj_add_style(btn, &style1, LV_PART_MAIN | LV_STATE_PRESSED); // 填LV_PART_MAIN即是默认状态，此时是按下渐变状态
  */

  /*  mylist组件=》自定义组件
    //通过Value——changed事件  和手动发送事件可以将多个回调函数结合起来
    // 事件
    lv_obj_t *scr = lv_screen_active();

    // 创建一个按钮
    lv_obj_t *btn1 = lv_button_create(scr);

    // 设置大小位置
    lv_obj_set_size(btn1, 40, 40);
    lv_obj_set_pos(btn1, 100, 100);

    // 添加点击事件
    lv_obj_add_event_cb(btn1, btn_callback, LV_EVENT_CLICKED, "Hello World"); // 最后一个参数为点击事件的转递参数
    // NULL处为点击事件的转递参数

    // 创建值发生变化的事件
    lv_obj_t *slider = lv_slider_create(scr);
    lv_obj_set_size(slider, 100, 10);
    lv_obj_set_pos(slider, 200, 200);

    // 添加值发生变化的回调
    lv_obj_add_event_cb(slider, slider_callback, LV_EVENT_VALUE_CHANGED, slider); // 最后一个参数为点击事件的转递参数 直接传递slider对象
    // LV_EVENT_VALUE_CHANGED还可以是 LV_EVENT_CLICKED  //到最后值触发回调

    //创建一个mylist
    mylist_t *mylist1 = lv_mylist_create(scr);

    mylist_t *mylist2 = lv_mylist_create(scr);
    lv_mylist_set_pos(mylist2, 100, 0);

  */

  /*
    //流式布局
    // 展示布局 弹性布局
    lv_obj_t *scr = lv_screen_active();

    // 创建一个屏幕
    lv_obj_t *obj1 = lv_obj_create(scr);

    // 设置为弹性布局的容器
    lv_obj_set_layout(obj1, LV_LAYOUT_FLEX);

    lv_obj_set_flex_flow(obj1, LV_FLEX_FLOW_ROW_WRAP); // 设置为横向布局，超出范围换行

    // 设置对齐方式
    // 第一个参数  整体结构  水平对齐方式（左对齐还是右对齐） 如果是列排布则为上对齐还是下对齐
    // 第二个参数  单个元素  水平对齐方式（左对齐还是右对齐） 如果是列排布则为上对齐还是下对齐
    // 第三个参数  轨道布局的起始位置  水平对齐方式（左对齐还是右对齐） 如果是列排布则为上对齐还是下对齐
    // LV_FLEX_ALIGN_START  左对齐
    // LV_FLEX_ALIGN_END  右对齐
    // LV_FLEX_ALIGN_CENTER  居中对齐
    // LV_FLEX_ALIGN_SPACE_EVENLY  平均分布 间距相等  放1参行与行之间的间距  放2参元素与元素
    lv_obj_set_flex_align(obj1, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_START);

    // 修改布局间隔
    //1.修改整体的内边距
    lv_obj_set_style_pad_all(obj1,0, LV_PART_MAIN);//此时无边距
    lv_obj_set_style_pad_row(obj1, 0, LV_PART_MAIN);//row column 为元素之间的间距
    lv_obj_set_style_pad_column(obj1, 0, LV_PART_MAIN);//此时列间距间距为10

        // for(int i = 0;i<20;i++){
        //   lv_obj_t *btn = lv_button_create(obj1);
        //   lv_obj_set_size(btn, (i+1)*2, (i+1)*2);
        // }

        // 不会换行 一直分 数字代表权重
        lv_obj_t *btn1 = lv_button_create(obj1);
    lv_obj_set_flex_grow(btn1, 1);

    lv_obj_t *btn2 = lv_button_create(obj1);
    lv_obj_set_flex_grow(btn2, 2);

    lv_obj_t *btn3 = lv_button_create(obj1);
    lv_obj_set_flex_grow(btn3, 1);
    //强制添加到新轨道 换行
    lv_obj_set_flex_in_new_track(btn3, true);//LV10
    // LV9 为 lv_obj_add_flag(btn3, LV_OBJ_FLAG_FLEX_IN_NEW_TRACK);
    */

  /*
      // 展示布局 网格布局
    lv_obj_t *scr = lv_screen_active();

    // 创建一个屏幕
    lv_obj_t *obj1 = lv_obj_create(scr);

    // 设置为弹性布局的容器
    lv_obj_set_layout(obj1, LV_LAYOUT_GRID);

    // 修改大小
    lv_obj_set_size(obj1, 300, 300);

    // 去除边距
    lv_obj_set_style_pad_all(obj1, 0, LV_PART_MAIN);

    // 设置网格布局的行列数
    // 最后一个参数定死
    // static int32_t column_dsc[] = {100, 400, LV_GRID_TEMPLATE_LAST};   // 100像素，400像素，最后一个参数表示结束
    // static int32_t row_dsc[] = {200, 200, 200, LV_GRID_TEMPLATE_LAST}; // 100像素，100像素，100像素，最后一个参数表示结束
    // 按照像素点不太优
    // static int32_t column_dsc[] = {LV_GRID_CONTENT, LV_GRID_CONTENT, LV_GRID_TEMPLATE_LAST};
    // static int32_t row_dsc[] = {LV_GRID_CONTENT, LV_GRID_CONTENT, LV_GRID_CONTENT, LV_GRID_TEMPLATE_LAST};
    // LV_GRID_CONTENT这一行（或这一列）的高度（或宽度）由该行列里的子组件内容决定

    // 按比例分配
    static int32_t column_dsc[] = {LV_GRID_FR(1), LV_GRID_FR(4), LV_GRID_TEMPLATE_LAST};
    static int32_t row_dsc[] = {LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};

    lv_obj_set_grid_dsc_array(obj1, column_dsc, row_dsc);

    // 设置网格是两列三行
    /**
     * @brief 放置按钮到网格布局中
     *
     * @param child 按钮对象
     * @param colum_align 列对齐方式
     * @param colum_pos 列索引_放到哪一列
     * @param colum_span 列跨度_占几列
     * @param row_align 行对齐方式
     * @param row_pos 行索引_放到哪行
     * @param row_span 行跨度_占几行
     *
    //
    // lv_obj_set_grid_dsc(child, colum_align, colum_pos, colum_span, row_align, row_pos, row_span, column_dsc, row_dsc);
    for (uint8_t i = 0; i < 2; i++)
    {
      lv_obj_t *btn = lv_button_create(obj1);
      lv_obj_set_grid_cell(btn, LV_GRID_ALIGN_START, i % 2, 1, LV_GRID_ALIGN_START, i / 2, 1);
    }

    //创建一个屏幕
    lv_obj_t *obj2 = lv_obj_create(scr);
    lv_obj_set_grid_cell(obj2, LV_GRID_ALIGN_STRETCH, 0, 2, LV_GRID_ALIGN_STRETCH, 1, 2); // LV_GRID_ALIGN_STRETCH可以拉伸填充整个网格
    // 将子网格设置为网格布局
    lv_obj_set_layout(obj2, LV_LAYOUT_GRID);
    //子网格的行列描述符如果使用NULL 会继承父类网络 列1：4 行1：1 继承父类4格
    lv_obj_set_grid_dsc_array(obj2, NULL, NULL);
    //修改行列边距
    lv_obj_set_style_pad_all(obj2, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_row(obj2, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_column(obj2, 0, LV_PART_MAIN);
    for (uint8_t i = 0; i < 4; i++)
    {
      lv_obj_t *btn = lv_button_create(obj2);
      lv_obj_set_grid_cell(btn, LV_GRID_ALIGN_START, i % 2, 1, LV_GRID_ALIGN_START, i / 2, 1);
    }
  */

  /*滚动基础
    // 滚动
    //  展示布局 网格布局
    lv_obj_t *scr = lv_screen_active();

    // 创建一个屏幕
    lv_obj_t *obj1 = lv_obj_create(scr);
    lv_obj_set_size(obj1, 200, 200);

    //关闭父屏幕的的滚动动量
    lv_obj_set_scroll_momentum(obj1, false);
    //关闭父屏幕的的弹性滚动
    lv_obj_set_scroll_elastic(obj1, false);


    lv_obj_t *obj2 = lv_obj_create(obj1);

    lv_obj_set_pos(obj2, 200, 200);
    //创建按钮
    lv_obj_t *btn1 = lv_button_create(obj2);
    lv_obj_set_pos(btn1, 500, 200);
    lv_obj_set_scroll_chain(btn1, false);//取消链式滚动

    //不显示滚动条 =》不影响滚动功能
    //lv_obj_set_scrollbar_mode(obj1, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_scrollbar_mode(obj1, LV_SCROLLBAR_MODE_AUTO);//自动显示滚动条

    //修改滚动条样式
    lv_obj_set_style_bg_color(obj1, lv_palette_main(LV_PALETTE_PINK), LV_PART_SCROLLBAR);

    //滚动事件

    //添加滚动结束的回调函数
    lv_obj_add_event_cb(obj1, scroll_callback, LV_EVENT_SCROLL_END, NULL);
  */


/*滚动吸附
  lv_obj_t *scr = lv_screen_active();
  // 创建一个屏幕
  lv_obj_t *obj1 = lv_obj_create(scr);
  // 设置位置大小
  lv_obj_set_size(obj1, 200, 200);
  lv_obj_set_pos(obj1, 60, 100);

  // 设置弹性布局
  lv_obj_set_layout(obj1, LV_LAYOUT_FLEX);
  // 水平布局不换行
  lv_obj_set_flex_flow(obj1, LV_FLEX_FLOW_ROW);

  for (uint8_t i = 0; i < 10; i++)
  {
    lv_obj_t *btn = lv_button_create(obj1);
    lv_obj_set_size(btn, 160, 160);
    // 添加吸附标签 添加到子组件 确保开启滚动效果
    // lv_obj_add_flag(btn, LV_OBJ_FLAG_SNAPPABLE);为lv9
    lv_obj_set_snappable(btn, true); // 重要 吸附效果
    // 设置父组件对其的位置
    lv_obj_set_scroll_snap_x(obj1, LV_SCROLL_SNAP_CENTER); // 中间对齐 注意对象不是按钮是父级obj1
    // 添加滚动一次的功能 =》添加到父级obj1的flag
    // 吸附可以直接添加到父组件，这样每个字组件都具有吸附
    lv_obj_set_scroll_one(obj1, true); // 对象也是父级
  }
*/

/*手动滚动
  //手动调用滚动函数 =》 手动滚动到指定位置会触发回调函数
  lv_obj_t *scr = lv_screen_active();
  // 创建一个屏幕
  lv_obj_t *obj1 = lv_obj_create(scr);
*/






}
