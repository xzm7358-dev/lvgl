#include "../../lv_examples.h"
#if LV_USE_DIALOG && LV_BUILD_EXAMPLES && LV_USE_BUTTON && LV_USE_TEXTAREA

typedef struct {
    lv_obj_t * dialog;
    lv_obj_t * input;
    lv_obj_t * error;
    lv_obj_t * primary_btn;
    lv_obj_t * primary_label;
    lv_obj_t * secondary_btn;
} dialog_ctx_t;

static dialog_ctx_t dialog_ctx;

static void dialog_update_state(dialog_ctx_t * ctx)
{
    const char * text = lv_textarea_get_text(ctx->input);
    const bool valid = text && text[0] != '\0';

    if(valid) {
        lv_obj_add_flag(ctx->error, LV_OBJ_FLAG_HIDDEN);
        lv_obj_clear_state(ctx->primary_btn, LV_STATE_DISABLED);
    }
    else {
        lv_obj_remove_flag(ctx->error, LV_OBJ_FLAG_HIDDEN);
        lv_obj_add_state(ctx->primary_btn, LV_STATE_DISABLED);
    }
}

static void dialog_input_event_cb(lv_event_t * e)
{
    dialog_ctx_t * ctx = lv_event_get_user_data(e);
    dialog_update_state(ctx);
}

static void dialog_delete_event_cb(lv_event_t * e)
{
    dialog_ctx_t * ctx = lv_event_get_user_data(e);
    ctx->dialog = NULL;
}

static void dialog_cancel_event_cb(lv_event_t * e)
{
    dialog_ctx_t * ctx = lv_event_get_user_data(e);
    if(ctx->dialog && lv_obj_is_valid(ctx->dialog)) {
        lv_dialog_close(ctx->dialog);
    }
}

static void dialog_submit_done_cb(lv_timer_t * timer)
{
    dialog_ctx_t * ctx = lv_timer_get_user_data(timer);
    lv_timer_delete(timer);

    if(ctx->dialog && lv_obj_is_valid(ctx->dialog)) {
        lv_dialog_close(ctx->dialog);
    }
}

static void dialog_submit_event_cb(lv_event_t * e)
{
    dialog_ctx_t * ctx = lv_event_get_user_data(e);
    if(lv_obj_has_state(ctx->primary_btn, LV_STATE_DISABLED)) return;

    lv_obj_add_state(ctx->primary_btn, LV_STATE_DISABLED);
    lv_obj_add_state(ctx->secondary_btn, LV_STATE_DISABLED);
    lv_label_set_text(ctx->primary_label, "Saving...");

    lv_timer_create(dialog_submit_done_cb, 1200, ctx);
}

static void open_dialog_event_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    if(dialog_ctx.dialog && lv_obj_is_valid(dialog_ctx.dialog)) return;

    lv_obj_t * dialog = lv_dialog_create(NULL);
    dialog_ctx.dialog = dialog;
    lv_dialog_set_close_on_backdrop(dialog, false);

    lv_dialog_add_title(dialog, "Create tag");

    lv_obj_t * content = lv_dialog_get_content(dialog);
    lv_obj_t * label = lv_label_create(content);
    lv_label_set_text(label, "Name");

    dialog_ctx.input = lv_textarea_create(content);
    lv_textarea_set_one_line(dialog_ctx.input, true);
    lv_textarea_set_placeholder_text(dialog_ctx.input, "e.g. urgent");
    lv_obj_set_width(dialog_ctx.input, LV_PCT(100));
    lv_obj_add_flag(dialog_ctx.input, LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_obj_add_event_cb(dialog_ctx.input, dialog_input_event_cb, LV_EVENT_VALUE_CHANGED, &dialog_ctx);

    dialog_ctx.error = lv_label_create(content);
    lv_label_set_text(dialog_ctx.error, "Name is required");
    lv_obj_set_style_text_color(dialog_ctx.error, lv_palette_main(LV_PALETTE_RED), 0);

    dialog_ctx.secondary_btn = lv_dialog_add_button(dialog, "Cancel", LV_DIALOG_BTN_ROLE_SECONDARY);
    dialog_ctx.primary_btn = lv_dialog_add_button(dialog, "Create", LV_DIALOG_BTN_ROLE_PRIMARY);
    dialog_ctx.primary_label = lv_obj_get_child(dialog_ctx.primary_btn, 0);

    lv_obj_add_event_cb(dialog_ctx.secondary_btn, dialog_cancel_event_cb, LV_EVENT_CLICKED, &dialog_ctx);
    lv_obj_add_event_cb(dialog_ctx.primary_btn, dialog_submit_event_cb, LV_EVENT_CLICKED, &dialog_ctx);
    lv_obj_add_event_cb(dialog, dialog_delete_event_cb, LV_EVENT_DELETE, &dialog_ctx);

    dialog_update_state(&dialog_ctx);
}

void lv_example_dialog_1(void)
{
    lv_obj_t * btn = lv_button_create(lv_screen_active());
    lv_obj_center(btn);
    lv_obj_add_event_cb(btn, open_dialog_event_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t * label = lv_label_create(btn);
    lv_label_set_text(label, "Open dialog");
    lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);
}

#endif
