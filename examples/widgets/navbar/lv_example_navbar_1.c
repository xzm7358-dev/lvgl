#include "../../lv_examples.h"
#if LV_USE_NAVBAR && LV_BUILD_EXAMPLES

/**
 * Basic navbar with title and buttons
 */
void lv_example_navbar_1(void)
{
    /* Create navbar */
    lv_obj_t * navbar = lv_navbar_create(lv_screen_active());

    /* Set title */
    lv_navbar_set_title(navbar, "My App");

    /* Add left button (back) */
    lv_navbar_add_left_button(navbar, LV_SYMBOL_LEFT, NULL, NULL);

    /* Add right button (settings) */
    lv_navbar_add_right_button(navbar, LV_SYMBOL_SETTINGS, NULL, NULL);
}

#endif
