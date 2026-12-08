#include "user_pinyin_keyboard.h"
void user_pinyin_keyboard_create(void)
{
    // 1.创建拼音键盘组件
    lv_obj_t *pinyin = lv_ime_pinyin_create(lv_screen_active());
    // 1.1设置拼音键盘的字体
    lv_obj_set_style_text_font(pinyin, &lv_font_source_han_sans_sc_16_cjk, 0);
    // 1.2TODO 可以自定义拼音拼写出来的字
    // 不显示字体 编码集不对  需要utf-8编码
    // 显示方块 当前使用字体不存在这个字
    // 直接崩溃 字典不完整 缺少基础单个字母
    // static const lv_pinyin_dict_t lv_ime_pinyin_def_dict[] = {
    //     {"a", "啊"},
    //     {"ai", "愛"},
    //     {"an", "安暗案"},
    //     {"ba", "吧把爸八"},
    //     {"bai", "百白敗"},
    //     {"ban", "半般辦"},
    //     {"bang", "旁"},
    //     {"bao", "保薄包報"},
    //     {"bei", "被背悲北杯備"},
    //     {"ben", "本"},
    //     {"bi", "必比避鼻彼筆秘閉"},
    //     {"bian", "便邊變変辺"},
    //     {"biao", "表標"},
    //     {"bie", "別"},
    //     {"bing", "病並氷"},
    //     {"bo", "波薄泊"},
    //     {NULL, NULL}
    // };
    // lv_ime_pinyin_set_dict(pinyin, lv_ime_pinyin_def_dict);

    // 2.创建文本区域 显示拼音拼写出来的字
    lv_obj_t *textarea = lv_textarea_create(lv_screen_active());
    lv_obj_set_style_text_font(textarea, &lv_font_source_han_sans_sc_16_cjk, 0);
    // 2.1设置为单行模式
    lv_textarea_set_one_line(textarea, true);
    // 3.创建键盘
    lv_obj_t *keyboard = lv_keyboard_create(lv_screen_active());
    // 4.设置拼音模块的键盘和文本区域 嵌套套娃
    lv_ime_pinyin_set_keyboard(pinyin, keyboard);
    lv_keyboard_set_textarea(keyboard, textarea); // 文本区
    // 5.修改控制板格式
    // 先获取当前控制板
    lv_obj_t *cand_panel = lv_ime_pinyin_get_cand_panel(pinyin);
    // 修改大小
    lv_obj_set_size(cand_panel, LV_PCT(50), LV_PCT(10));
    // 居中对齐
    lv_obj_align_to(cand_panel, keyboard, LV_ALIGN_OUT_TOP_MID, 0, 0);
}
