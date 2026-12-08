#include "user_lottie.h"
void user_lottie_create(void){
    extern const uint8_t lv_example_lottie_approve[];
    extern const size_t lv_example_lottie_approve_size;
    //1.创建矢量动画
    lv_obj_t *lottie = lv_lottie_create(lv_screen_active());
    //2.设置动画失量的数据源
    //lv_lottie_set_src_data(lottie, lv_example_lottie_approve, lv_example_lottie_approve_size);
    // 绝对路径
    //lv_lottie_set_src_file(lottie, "D:/LottieFiles/Cat Movement.json");
    // 相对路径 是main.exe所在的路径,所以要把json文件放在main.exe同级目录下,否则找不到文件
    lv_lottie_set_src_file(lottie, "../lvgl/examples/widgets/lottie/Loader cat.json");

    //3.设置动画缓冲区
    static uint8_t buf[280 * 200 * 4]; // ARGB8888 premultiplied buffer
    lv_lottie_set_buffer(lottie, 280, 200, buf);
    //lv_anim_t * anim = lv_lottie_get_anim(lottie);//暂停

    lv_obj_center(lottie);
}
