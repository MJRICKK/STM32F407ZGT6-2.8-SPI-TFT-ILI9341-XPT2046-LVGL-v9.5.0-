#include "user_image.h"
void user_image_create(void){
    lv_obj_t *img = lv_img_create(lv_screen_active());
    // 路径问题
    // 1）#define LV_USE_FS_STDIO 1 A：默认流经为main.exe执行路径
    // lv_img_set_src(img, "A:../q5.jpg");
    // 2）#define LV_USE_FS_WIN32 1 B：默认流经为"C:/Users/garne/Desktop/LVGLPrj/lv_port_pc_vscode-master/lv_port_pc_vscode-master"
    lv_img_set_src(img, "B://q5.jpg");
    lv_obj_align(img, LV_ALIGN_CENTER, 0, 0);
    #define LV_USE_FS_FATFS 1 //C：默认流经为SD卡根目录
}

void user_gif_create(void){
    lv_obj_t *img;
    img = lv_gif_create(lv_screen_active());
   //lv_gif_set_color_format(img, LV_COLOR_FORMAT_ARGB8888);
    lv_gif_set_src(img, "B//q3.gif");
    lv_obj_align(img, LV_ALIGN_CENTER, 20, 0);
}
