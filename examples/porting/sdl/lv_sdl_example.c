#include "../../lv_examples.h"

#if LV_USE_SDL && LV_USE_TOAST && LV_BUILD_EXAMPLES

int main(void)
{
    lv_init();

    lv_display_t * disp = lv_sdl_window_create(800, 480);
    if(disp == NULL) return 1;

    lv_sdl_window_set_title(disp, "LVGL Toast Example");
    lv_sdl_window_set_resizeable(disp, true);

    lv_indev_t * mouse = lv_sdl_mouse_create();
    lv_indev_t * wheel = lv_sdl_mousewheel_create();
    lv_indev_t * keyboard = lv_sdl_keyboard_create();
    LV_UNUSED(mouse);
    LV_UNUSED(wheel);
    LV_UNUSED(keyboard);

    lv_example_toast_1();

    while(1) {
        lv_timer_handler();
        lv_delay_ms(5);
    }
}

#else

int main(void)
{
    return 0;
}

#endif
