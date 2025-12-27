#include "../../lv_examples.h"
#if LV_USE_TOAST && LV_BUILD_EXAMPLES

typedef struct {
    lv_toast_type_t type;
    const char * text;
    const char * label;
} toast_btn_dsc_t;

static void toast_btn_event_cb(lv_event_t * e)
{
    const toast_btn_dsc_t * dsc = lv_event_get_user_data(e);
    lv_toast_show(NULL, dsc->text, dsc->type, LV_TOAST_DEFAULT_TIMEOUT);
}

void lv_example_toast_1(void)
{
    static const toast_btn_dsc_t buttons[] = {
        {LV_TOAST_TYPE_SUCCESS, "Saved successfully", "Success"},
        {LV_TOAST_TYPE_INFO, "Copied to clipboard", "Info"},
        {LV_TOAST_TYPE_WARNING, "Network is unstable", "Warning"},
        {LV_TOAST_TYPE_ERROR, "Something went wrong", "Error"},
    };

    lv_obj_t * cont = lv_obj_create(lv_screen_active());
    lv_obj_set_width(cont, LV_PCT(100));
    lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(cont, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_all(cont, 16, 0);

    for(uint32_t i = 0; i < (sizeof(buttons) / sizeof(buttons[0])); i++) {
        lv_obj_t * btn = lv_button_create(cont);
        lv_obj_add_event_cb(btn, toast_btn_event_cb, LV_EVENT_CLICKED, (void *)&buttons[i]);
        lv_obj_t * label = lv_label_create(btn);
        lv_label_set_text(label, buttons[i].label);
    }
}

#endif
