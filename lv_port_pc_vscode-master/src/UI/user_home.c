#include "user_home.h"

lv_subject_t temp_subject; // 温度主题 需要设置全局变量

//(1)observer参数：同一个回调函数可以应用到多个观察者，通过第一个参数的地址来表示当前触发回调的是哪一个观察者
//(2)subject参数:添加观察者主题=》对应观察者的对象
void temp_obs_cb(lv_observer_t *observer, lv_subject_t *subject)
{
    // 注意pre_value、cur_value是float类型 所以要使用%.1f格式化输出
    float pre_value = lv_subject_get_previous_float(subject); // 获取上一个值
    float cur_value = lv_subject_get_float(subject);          // get_float可以直接获得当前的值
    printf("pre_value: %.1f; cur_value: %.1f\n", pre_value, cur_value);
}
// 按钮回调函数 按下之后加减温度值
void btn_add_cb(lv_event_t *e)
{
    lv_subject_t *subject = lv_event_get_user_data(e);
    // 获取当前的值 加1 然后设置给主题
    // 注意 这里是lv_subject_set_float 不是lv_subject_set_int 因为是float类型
    // lv_event_get_user_data(e) 获取按钮的user_data=》&temp_subject主题
    lv_subject_set_float(subject, lv_subject_get_float(subject) + 1.0f);
}

void btn_sub_cb(lv_event_t *e)
{
    // 获取当前的值 减1 然后设置给主题
    // 注意 这里是lv_subject_set_float 不是lv_subject_set_int 因为是float类型
    // lv_event_get_user_data(e) 获取按钮的user_data=》&temp_subject主题
    lv_subject_t *subject = lv_event_get_user_data(e);
    lv_subject_set_float(subject, lv_subject_get_float(subject) - 1.0f);
}

// 创建用于翻译数组
static const char *const languages[] = {"en", "cn", NULL}; // NULL不能删除
static const char *const tags[] = {"Obs", "Translation", NULL};
static const char *const translations[] = {
    "Obs", "观察者",
    "Translation", "翻译"};

// 下拉菜单回调函数 选择语言
void dropdown_cb(lv_event_t *e)
{
    // 1.获取下拉菜单组件
    lv_obj_t *dropdown = lv_event_get_user_data(e);
    // 2.获取当前选中的选项  值和下标都可以 这里使用值
    int32_t selected_index = lv_dropdown_get_selected(dropdown);
    // 3.根据选中的下标获取对应的语言
    // 此时selected_index是0或者1 对应languages数组的下标
    // 设置当前语言
    if (selected_index == 0)
    {
        lv_translation_set_language("en");
    }
    else
    {
        lv_translation_set_language("cn"); // 这里是cn_中文 但是在languages数组中是cn 所以这里要使用cn
        // 发送一个事件=》通知所有组件更新语言
    }
}
// 语言变更回调函数
void language_change_event_cb(lv_event_t *e)
{
    lv_obj_t *label = lv_event_get_target(e);
    const char *tag = lv_event_get_user_data(e);
    //变更语言
    lv_label_set_text(label, lv_tr(tag));
}

void user_home_create(void) // 观察者+翻译
{
    // 开启静态翻译功能
    lv_translation_add_static(languages, tags, translations);
    // 设置默认语言为en
    lv_translation_set_language("en");

    // 1.创建一个标签视图
    lv_obj_t *tabview = lv_tabview_create(lv_screen_active());
    // 1.1设置标签视图样式、
    // 填满整个屏幕
    lv_obj_set_size(tabview, LV_PCT(100), LV_PCT(100));
    // 1.2创建一个标签页
    lv_obj_t *obs_table = lv_tabview_add_tab(tabview, lv_tr("Obs"));                 // 观察者标签页
    lv_obj_t *translation_table = lv_tabview_add_tab(tabview, lv_tr("Translation")); // 翻译标签页
    lv_obj_set_style_text_font(lv_tabview_get_tab_bar(tabview), &noto_sans_sc_16, LV_PART_ITEMS);

    // 1.2添加接收翻译修改的回调事件
    // 1）获取tabview的tab_bar组件
    lv_obj_t *tab_bar = lv_tabview_get_tab_bar(tabview);
    //2)循环调用多个按钮
    for (uint32_t i = 0; i < 2; i++)
    {
        // 获取tab_bar的子组件=》按钮
        lv_obj_t *btn = lv_obj_get_child(tab_bar, i);
        // 获取按钮的子组件=》标签
        lv_obj_t *label = lv_obj_get_child(btn, 0); //只有一个 调0即可
        //添加语言变更的回调事件
        lv_obj_add_event_cb(label, language_change_event_cb, LV_EVENT_TRANSLATION_LANGUAGE_CHANGED, (void *)tags[i]);
        // user_data传递标签的tag 要求类型是(void *)tags[i] 当前所处标签
    }

    // 2.添加对应组件到obs页面
    // 2.1外部参数的观察者模式
    // 2.1.1初始化一个主题 选择正确的类型和初始值
    // lv_subject_init_X() 要给&temp_subject选择合适类型
    // X对应类型
    lv_subject_init_float(&temp_subject, 10.0f);
    // 还需要观察者能改变主题的值=》需要创建两个按钮 一个加 一个减
    // 2.1.2添加外部观察者
    lv_observer_t *obs_cb = lv_subject_add_observer(&temp_subject, temp_obs_cb, NULL);
    // 最后是userdata 不想要直接传递obs_table 所以传递NULL
    // obs_cb正好是lv_observer_t *observer观察者类型

    // 2.2创建按钮=》调整温度
    lv_obj_t *btn_add = lv_btn_create(obs_table);
    lv_obj_t *btn_sub = lv_btn_create(obs_table);
    lv_obj_set_size(btn_add, 50, 50);
    lv_obj_set_size(btn_sub, 50, 50);
    lv_obj_align(btn_add, LV_ALIGN_CENTER, -50, 0);
    lv_obj_align(btn_sub, LV_ALIGN_CENTER, 50, 0);
    // 按钮回调函数 user_data需要填主题&temp_subject
    lv_obj_add_event_cb(btn_add, btn_add_cb, LV_EVENT_CLICKED, &temp_subject);
    lv_obj_add_event_cb(btn_sub, btn_sub_cb, LV_EVENT_CLICKED, &temp_subject);

    // 2.2.1 创建标签=> 显示加减号
    //+
    lv_obj_t *label_add = lv_label_create(btn_add);
    // LV_SYMBOL_PLUS 是加号的图标 类型为char
    lv_label_set_text(label_add, LV_SYMBOL_PLUS);
    lv_obj_align(label_add, LV_ALIGN_CENTER, 0, 0);
    //-
    lv_obj_t *label_sub = lv_label_create(btn_sub);
    // LV_SYMBOL_MINUS 是减号的图标 类型为char
    lv_label_set_text(label_sub, LV_SYMBOL_MINUS);
    lv_obj_align(label_sub, LV_ALIGN_CENTER, 0, 0);

    // 2.3 创建标签=》 显示温度值
    lv_obj_t *label_temp = lv_label_create(obs_table); // 创建在整个页面当中
    lv_obj_set_style_text_font(label_temp, &noto_sans_sc_16, LV_PART_MAIN);
    // lv_label_set_text_fmt(label_temp, "%.1f", lv_subject_get_float(&temp_subject));此时没有绑定主题 所以显示的是初始值
    // 需要使用观察者绑定组件的方式=》同步修改温度的值
    lv_label_bind_text(label_temp, &temp_subject, "temp:%.1f");
    lv_obj_align(label_temp, LV_ALIGN_TOP_MID, 0, 125);

    // 2.4 创建滑块=》实现双向绑定
    lv_obj_t *slider = lv_slider_create(obs_table);
    lv_obj_set_size(slider, 200, 20);
    lv_obj_align(slider, LV_ALIGN_BOTTOM_MID, 0, -50);
    lv_slider_set_range(slider, -100, 100);
    // 直接绑定温度的值 实现双向绑定
    lv_slider_bind_value(slider, &temp_subject);

    // 3.在翻译页面添加组件切换语言  下拉菜单 添加列表和回调函数
    lv_obj_t *dropdown = lv_dropdown_create(translation_table);

    lv_dropdown_set_options(dropdown, "en\n" // 第一是默认语言
                                      "cn_中文");

    // 添加回调函数
    lv_obj_add_event_cb(dropdown, dropdown_cb, LV_EVENT_VALUE_CHANGED, dropdown); // user_data传递dropdown对象本身
}
