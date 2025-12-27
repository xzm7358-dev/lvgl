#include "../../lvgl.h"

void lv_example_carousel_1(void)
{
    lv_obj_t * carousel = lv_carousel_create(lv_screen_active());
    lv_obj_set_size(carousel, LV_PCT(100), LV_PCT(100));
    lv_obj_center(carousel);

    lv_obj_t * content = lv_carousel_get_content(carousel);
    lv_obj_set_style_pad_column(content, LV_DPX(12), 0);

    static const lv_color_t colors[] = {
        lv_palette_lighten(LV_PALETTE_BLUE, 2),
        lv_palette_lighten(LV_PALETTE_GREEN, 2),
        lv_palette_lighten(LV_PALETTE_ORANGE, 2),
    };

    for(uint32_t i = 0; i < 3; i++) {
        lv_obj_t * page = lv_carousel_add_item(carousel);
        lv_obj_set_style_bg_color(page, colors[i], 0);
        lv_obj_set_style_bg_opa(page, LV_OPA_COVER, 0);

        lv_obj_t * label = lv_label_create(page);
        lv_label_set_text_fmt(label, "Page %u", (unsigned)(i + 1));
        lv_obj_center(label);
    }

    lv_obj_t * indicator = lv_carousel_get_indicator(carousel);
    lv_obj_align(indicator, LV_ALIGN_BOTTOM_MID, 0, -LV_DPX(12));

    uint32_t dot_cnt = lv_obj_get_child_count(indicator);
    for(uint32_t i = 0; i < dot_cnt; i++) {
        lv_obj_t * dot = lv_obj_get_child(indicator, i);
        lv_obj_set_style_radius(dot, LV_RADIUS_CIRCLE, 0);
        lv_obj_set_style_bg_opa(dot, LV_OPA_COVER, 0);
        lv_obj_set_style_bg_color(dot, lv_palette_lighten(LV_PALETTE_GREY, 2), 0);
        lv_obj_set_style_bg_color(dot, lv_palette_main(LV_PALETTE_BLUE), LV_STATE_USER_1);
        lv_obj_set_style_width(dot, LV_DPX(8), 0);
        lv_obj_set_style_height(dot, LV_DPX(8), 0);
    }
}
