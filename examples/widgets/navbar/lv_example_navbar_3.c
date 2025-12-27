#include "../../lv_examples.h"
#if LV_USE_NAVBAR && LV_BUILD_EXAMPLES

/**
 * Navbar with custom content and auto height
 */
void lv_example_navbar_3(void)
{
    /* Create navbar */
    lv_obj_t * navbar = lv_navbar_create(lv_screen_active());
    lv_navbar_set_title(navbar, "Custom Content");

    /* Enable auto height */
    lv_navbar_set_auto_height(navbar, true);

    /* Add standard buttons */
    lv_navbar_add_left_button(navbar, LV_SYMBOL_LEFT, NULL, NULL);
    lv_navbar_add_right_button(navbar, LV_SYMBOL_SETTINGS, NULL, NULL);

    /* Get left container and add custom label */
    lv_obj_t * left_cont = lv_navbar_get_left_container(navbar);
    lv_obj_t * custom_label = lv_label_create(left_cont);
    lv_label_set_text(custom_label, "Custom");
    lv_obj_set_style_text_color(custom_label, lv_palette_lighten(LV_PALETTE_PRIMARY, 3), 0);

    /* Get right container and add custom button */
    lv_obj_t * right_cont = lv_navbar_get_right_container(navbar);
    lv_obj_t * custom_btn = lv_button_create(right_cont);
    lv_obj_set_size(custom_btn, 36, 36);
    lv_obj_t * btn_label = lv_label_create(custom_btn);
    lv_label_set_text(btn_label, "+");
    lv_obj_center(btn_label);
}

#endif
