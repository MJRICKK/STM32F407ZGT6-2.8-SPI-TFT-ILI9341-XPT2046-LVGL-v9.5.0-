#include "myui.h"
#include <time.h>

static lv_obj_t *clock_time_label;
static lv_obj_t *clock_date_label;

static void apply_glass_style(lv_obj_t *obj, int32_t radius, lv_opa_t background_opacity)
{
    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_radius(obj, radius, LV_PART_MAIN);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0xBFE1FF), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(obj, background_opacity, LV_PART_MAIN);
    lv_obj_set_style_bg_grad_color(obj, lv_color_hex(0x174A7E), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_dir(obj, LV_GRAD_DIR_VER, LV_PART_MAIN);
    lv_obj_set_style_bg_grad_opa(obj, LV_OPA_40, LV_PART_MAIN);
    lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN);
    lv_obj_set_style_border_color(obj, lv_color_white(), LV_PART_MAIN);
    lv_obj_set_style_border_opa(obj, LV_OPA_30, LV_PART_MAIN);
    lv_obj_set_style_pad_all(obj, 0, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(obj, 26, LV_PART_MAIN);
    lv_obj_set_style_shadow_spread(obj, 2, LV_PART_MAIN);
    lv_obj_set_style_shadow_offset_y(obj, 12, LV_PART_MAIN);
    lv_obj_set_style_shadow_color(obj, lv_color_hex(0x00162B), LV_PART_MAIN);
    lv_obj_set_style_shadow_opa(obj, LV_OPA_30, LV_PART_MAIN);

    // LVGL 9 的模糊绘制会处理卡片后面的背景，形成毛玻璃效果。
    lv_obj_set_style_blur_radius(obj, 16, LV_PART_MAIN);
    lv_obj_set_style_blur_backdrop(obj, true, LV_PART_MAIN);
    lv_obj_set_style_blur_quality(obj, LV_BLUR_QUALITY_SPEED, LV_PART_MAIN);

    lv_obj_t *highlight = lv_obj_create(obj);
    lv_obj_set_size(highlight, LV_PCT(52), 2);
    lv_obj_align(highlight, LV_ALIGN_TOP_MID, 0, 10);
    lv_obj_set_style_radius(highlight, LV_RADIUS_CIRCLE, LV_PART_MAIN);
    lv_obj_set_style_bg_color(highlight, lv_color_white(), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(highlight, LV_OPA_30, LV_PART_MAIN);
    lv_obj_set_style_border_width(highlight, 0, LV_PART_MAIN);
    lv_obj_remove_flag(highlight, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_remove_flag(highlight, LV_OBJ_FLAG_CLICKABLE);
}

static void create_background_glow(lv_obj_t *parent,
                                   int32_t x,
                                   int32_t y,
                                   int32_t size,
                                   lv_color_t color,
                                   lv_opa_t opacity)
{
    lv_obj_t *glow = lv_obj_create(parent);
    lv_obj_set_pos(glow, x, y);
    lv_obj_set_size(glow, size, size);
    lv_obj_set_style_radius(glow, LV_RADIUS_CIRCLE, LV_PART_MAIN);
    lv_obj_set_style_bg_color(glow, color, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(glow, opacity, LV_PART_MAIN);
    lv_obj_set_style_border_width(glow, 0, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(glow, size / 3, LV_PART_MAIN);
    lv_obj_set_style_shadow_color(glow, color, LV_PART_MAIN);
    lv_obj_set_style_shadow_opa(glow, opacity, LV_PART_MAIN);
    lv_obj_set_style_blur_radius(glow, size / 4, LV_PART_MAIN);
    lv_obj_remove_flag(glow, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_remove_flag(glow, LV_OBJ_FLAG_CLICKABLE);
}

static lv_obj_t *create_weather_card(lv_obj_t *parent, int32_t width, int32_t height)
{
    lv_obj_t *card = lv_obj_create(parent);
    lv_obj_set_size(card, width, height);
    apply_glass_style(card, 22, LV_OPA_20);
    lv_obj_align(card, LV_ALIGN_LEFT_MID, 0, 0);

    lv_obj_t *title = lv_label_create(card);
    lv_label_set_text(title, "WEATHER");
    lv_obj_set_style_text_font(title, &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_style_text_color(title, lv_color_hex(0x9FC3E8), LV_PART_MAIN);
    lv_obj_align(title, LV_ALIGN_TOP_LEFT, 12, 16);

    lv_obj_t *value = lv_label_create(card);
    lv_label_set_text(value, "CLEAR");
    lv_obj_set_style_text_font(value, &lv_font_montserrat_20, LV_PART_MAIN);
    lv_obj_set_style_text_color(value, lv_color_white(), LV_PART_MAIN);
    lv_obj_align(value, LV_ALIGN_BOTTOM_LEFT, 12, -14);

    lv_obj_t *sun = lv_obj_create(card);
    lv_obj_set_size(sun, 24, 24);
    lv_obj_align(sun, LV_ALIGN_TOP_RIGHT, -12, 16);
    lv_obj_set_style_radius(sun, LV_RADIUS_CIRCLE, LV_PART_MAIN);
    lv_obj_set_style_bg_color(sun, lv_color_hex(0xFFD166), LV_PART_MAIN);
    lv_obj_set_style_border_width(sun, 0, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(sun, 18, LV_PART_MAIN);
    lv_obj_set_style_shadow_color(sun, lv_color_hex(0xFFC857), LV_PART_MAIN);
    lv_obj_set_style_shadow_opa(sun, LV_OPA_40, LV_PART_MAIN);
    lv_obj_remove_flag(sun, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_remove_flag(sun, LV_OBJ_FLAG_CLICKABLE);

    return card;
}

static lv_obj_t *create_parameter_card(lv_obj_t *parent,
                                       int32_t width,
                                       int32_t height,
                                       const char *title_text,
                                       const char *value_text,
                                       lv_color_t accent_color)
{
    lv_obj_t *card = lv_obj_create(parent);
    lv_obj_set_size(card, width, height);
    apply_glass_style(card, 22, LV_OPA_20);

    lv_obj_t *accent = lv_obj_create(card);
    lv_obj_set_size(accent, 3, 18);
    lv_obj_align(accent, LV_ALIGN_TOP_LEFT, 12, 16);
    lv_obj_set_style_radius(accent, LV_RADIUS_CIRCLE, LV_PART_MAIN);
    lv_obj_set_style_bg_color(accent, accent_color, LV_PART_MAIN);
    lv_obj_set_style_border_width(accent, 0, LV_PART_MAIN);
    lv_obj_remove_flag(accent, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_remove_flag(accent, LV_OBJ_FLAG_CLICKABLE);

    lv_obj_t *title = lv_label_create(card);
    lv_label_set_text(title, title_text);
    lv_obj_set_style_text_font(title, &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_set_style_text_color(title, lv_color_hex(0x9FC3E8), LV_PART_MAIN);
    lv_obj_align(title, LV_ALIGN_TOP_LEFT, 21, 19);

    lv_obj_t *value = lv_label_create(card);
    lv_label_set_text(value, value_text);
    lv_obj_set_style_text_font(value, &lv_font_montserrat_20, LV_PART_MAIN);
    lv_obj_set_style_text_color(value, lv_color_white(), LV_PART_MAIN);
    lv_obj_align(value, LV_ALIGN_BOTTOM_LEFT, 12, -14);

    return card;
}

static void clock_update(void) // 时钟更新
{
    time_t now = time(NULL);
    struct tm *local_time = localtime(&now);

    if (local_time == NULL)
    {
        return;
    }

    // 处理时会释放标签之前动态分配的文本、生成新文本，并标记标签需要刷新显示。
    lv_label_set_text_fmt(clock_time_label, "%02d:%02d:%02d",
                          local_time->tm_hour,
                          local_time->tm_min,
                          local_time->tm_sec);
    lv_label_set_text_fmt(clock_date_label, "%04d-%02d-%02d  %s",
                          local_time->tm_year + 1900,
                          local_time->tm_mon + 1,
                          local_time->tm_mday,
                          local_time->tm_wday == 0   ? "Sunday"
                          : local_time->tm_wday == 1 ? "Monday"
                          : local_time->tm_wday == 2 ? "Tuesday"
                          : local_time->tm_wday == 3 ? "Wednesday"
                          : local_time->tm_wday == 4 ? "Thursday"
                          : local_time->tm_wday == 5 ? "Friday"
                                                     : "Saturday");
}

static void clock_timer_cb(lv_timer_t *timer) // 时钟定时器回调函数
{
    LV_UNUSED(timer);
    clock_update();
}

static void create_clock(lv_obj_t *parent,
                         int32_t clock_width,
                         int32_t clock_height,
                         int32_t clock_y)
{
    // 1.创建一个时钟卡片
    lv_obj_t *clock_card = lv_obj_create(parent);
    // 2.设置时钟大小样式
    lv_obj_set_size(clock_card, clock_width, clock_height);
    lv_obj_align(clock_card, LV_ALIGN_TOP_MID, 0, clock_y);
    apply_glass_style(clock_card, 28, LV_OPA_30);

    lv_obj_t *title = lv_label_create(clock_card);
    lv_label_set_text(title, "LOCAL TIME");
    lv_obj_set_style_text_color(title, lv_color_hex(0xA9C8EA), LV_PART_MAIN);
    lv_obj_set_style_text_font(title, &lv_font_montserrat_14, LV_PART_MAIN);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 30);

    clock_time_label = lv_label_create(clock_card);
    lv_obj_set_width(clock_time_label, LV_PCT(100));
    lv_label_set_long_mode(clock_time_label, LV_LABEL_LONG_MODE_CLIP);
    lv_obj_set_style_text_align(clock_time_label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_text_color(clock_time_label, lv_color_white(), LV_PART_MAIN);
    lv_obj_set_style_text_font(clock_time_label, &lv_font_montserrat_48, LV_PART_MAIN);
    lv_obj_align(clock_time_label, LV_ALIGN_CENTER, 0, -8);

    clock_date_label = lv_label_create(clock_card);
    lv_obj_set_style_text_color(clock_date_label, lv_color_hex(0xC4D8ED), LV_PART_MAIN);
    lv_obj_set_style_text_font(clock_date_label, &lv_font_montserrat_14, LV_PART_MAIN);
    lv_obj_align(clock_date_label, LV_ALIGN_BOTTOM_MID, 0, -30);

    clock_update(); // 实现实时更新
    lv_timer_create(clock_timer_cb, 1000, NULL);
}

void myui_create(void)
{
    lv_obj_t *screen = lv_screen_active();
    lv_display_t *display = lv_obj_get_display(screen);
    int32_t screen_width = lv_display_get_horizontal_resolution(display);
    int32_t screen_height = lv_display_get_vertical_resolution(display);

    lv_obj_remove_flag(screen, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_pad_all(screen, 0, LV_PART_MAIN);
    lv_obj_set_style_bg_color(screen, lv_color_hex(0x061A2E), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_color(screen, lv_color_hex(0x0B3154), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_dir(screen, LV_GRAD_DIR_VER, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, LV_PART_MAIN);

    // 彩色光斑会被玻璃卡片模糊，增强液态玻璃的层次感。
    create_background_glow(screen, -100, -130, 260, lv_color_hex(0x2477FF), LV_OPA_30);
    create_background_glow(screen, 190, 300, 220, lv_color_hex(0x00C2D1), LV_OPA_20);

    int32_t margin = screen_width * 5 / 100;
    int32_t content_width = screen_width - margin * 2;
    int32_t clock_y = screen_height * 10 / 100;
    int32_t clock_height = screen_height * 56 / 100;
    int32_t info_y = clock_y + clock_height + screen_height * 3 / 100;
    int32_t info_height = screen_height * 19 / 100;

    lv_obj_t *location = lv_label_create(screen);
    lv_label_set_text(location, "SHANGHAI");
    lv_obj_set_style_text_color(location, lv_color_hex(0xA9C8EA), LV_PART_MAIN);
    lv_obj_set_style_text_font(location, &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_align(location, LV_ALIGN_TOP_LEFT, margin, screen_height * 4 / 100);

    lv_obj_t *status = lv_label_create(screen);
    lv_label_set_text(status, LV_SYMBOL_OK "  LIVE");
    lv_obj_set_style_text_color(status, lv_color_hex(0x8FE3B0), LV_PART_MAIN);
    lv_obj_set_style_text_font(status, &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_align(status, LV_ALIGN_TOP_RIGHT, -margin, screen_height * 4 / 100);

    create_clock(screen, content_width, clock_height, clock_y);

    lv_obj_t *info_row = lv_obj_create(screen);
    lv_obj_set_size(info_row, content_width, info_height);
    lv_obj_align(info_row, LV_ALIGN_TOP_MID, 0, info_y);
    lv_obj_set_style_bg_opa(info_row, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(info_row, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(info_row, 0, LV_PART_MAIN);
    lv_obj_remove_flag(info_row, LV_OBJ_FLAG_SCROLLABLE);

    int32_t gap = 8;
    int32_t weather_width = content_width * 39 / 100;
    int32_t parameter_width = (content_width - weather_width - gap * 2) / 2;

    create_weather_card(info_row, weather_width, info_height);

    lv_obj_t *temperature = create_parameter_card(info_row,
                                                  parameter_width,
                                                  info_height,
                                                  "TEMP",
                                                  "24°C",
                                                  lv_color_hex(0xF39C55));
    lv_obj_align(temperature, LV_ALIGN_LEFT_MID, weather_width + gap, 0);

    lv_obj_t *humidity = create_parameter_card(info_row,
                                               parameter_width,
                                               info_height,
                                               "HUMIDITY",
                                               "58%",
                                               lv_color_hex(0x53BDEB));
    lv_obj_align(humidity, LV_ALIGN_RIGHT_MID, 0, 0);
}
