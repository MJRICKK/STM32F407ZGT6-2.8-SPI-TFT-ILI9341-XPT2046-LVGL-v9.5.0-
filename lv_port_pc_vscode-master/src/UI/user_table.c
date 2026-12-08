#include "user_table.h"

void value_changed_cb(lv_event_t * e)
{
    //获取当前表格
    lv_obj_t * table = lv_event_get_target(e);
    //获取当前选中的行列和值
    // uint16_t row = lv_table_get_pressed_row(table);
    // uint16_t col = lv_table_get_pressed_col(table);
    uint32_t row;
    uint32_t col;
    //获取当前选中的行列和值
    lv_table_get_selected_cell(table, &row, &col);
    printf("Selected cell: row=%d, col=%d\n", row, col);
    //根据行列获取单元格的值
    const char * value = lv_table_get_cell_value(table, row, col);
    printf("Selected cell value: %s\n", value);
}
void user_table_create(void){
    lv_obj_t * table = lv_table_create(lv_screen_active());
    /*Fill the first column*/
    lv_table_set_cell_value(table, 0, 0, "Name");
    lv_table_set_cell_value(table, 1, 0, "Apple");
    lv_table_set_cell_value(table, 2, 0, "Banana");
    lv_table_set_cell_value(table, 3, 0, "Lemon");
    lv_table_set_cell_value(table, 4, 0, "Grape");
    lv_table_set_cell_value(table, 5, 0, "Melon");
    lv_table_set_cell_value(table, 6, 0, "Peach");
    lv_table_set_cell_value(table, 7, 0, "Nuts");

    /*Fill the second column*/
    lv_table_set_cell_value(table, 0, 1, "Price");
    lv_table_set_cell_value(table, 1, 1, "$7");
    lv_table_set_cell_value(table, 2, 1, "$4");
    lv_table_set_cell_value(table, 3, 1, "$6");
    lv_table_set_cell_value(table, 4, 1, "$2");
    lv_table_set_cell_value(table, 5, 1, "$5");
    lv_table_set_cell_value(table, 6, 1, "$1");
    lv_table_set_cell_value(table, 7, 1, "$9");

    /*Set a smaller height to the table. It'll make it scrollable*/
    lv_obj_set_height(table, 200);
    lv_obj_center(table);

    // value changed_cb
    lv_obj_add_event_cb(table, value_changed_cb, LV_EVENT_VALUE_CHANGED, NULL);
}
