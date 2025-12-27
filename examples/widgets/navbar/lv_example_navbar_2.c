#include "../../lv_examples.h"
#if LV_USE_NAVBAR && LV_BUILD_EXAMPLES

static void button_event_cb(lv_event_t * e)
{
    lv_obj_t * navbar = lv_event_get_current_target(e);
    lv_event_code_t code = lv_event_get_code(e);

    if(code == LV_EVENT_CLICKED) {
        LV_LOG_USER("Navbar button clicked");
    }
}

/**
 * Navbar with event handling and multiple buttons
 */
void lv_example_navbar_2(void)
{
    /* Create navbar */
    lv_obj_t * navbar = lv_navbar_create(lv_screen_active());
    lv_navbar_set_title(navbar, "Event Demo");

    /* Add left buttons with callbacks */
    lv_navbar_add_left_button(navbar, LV_SYMBOL_PREV, button_event_cb, NULL);
    lv_navbar_add_left_button(navbar, LV_SYMBOL_NEXT, button_event_cb, NULL);

    /* Add right buttons with callbacks */
    lv_navbar_add_right_button(navbar, LV_SYMBOL_HOME, button_event_cb, NULL);
    lv_navbar_add_right_button(navbar, LV_SYMBOL_SEARCH, button_event_cb, NULL);
    lv_navbar_add_right_button(navbar, LV_SYMBOL_SETTINGS, button_event_cb, NULL);
}

#endif
