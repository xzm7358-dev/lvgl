/**
 * @file lv_dialog.c
 *
 */

/*********************
 *      INCLUDES
 *********************/
#include "lv_dialog_private.h"
#include "../../core/lv_obj_class_private.h"
#include "../../core/lv_obj_private.h"
#include "../../core/lv_group.h"
#include "../../display/lv_display.h"
#include "../../layouts/flex/lv_flex.h"
#include "../../misc/lv_assert.h"
#include "../label/lv_label.h"

#if LV_USE_DIALOG

#if LV_USE_LABEL == 0
#error "lv_dialog: lv_label is required. Enable it in lv_conf.h (LV_USE_LABEL 1)"
#endif

#if LV_USE_FLEX == 0
#error "lv_dialog: lv_flex is required. Enable it in lv_conf.h (LV_USE_FLEX 1)"
#endif

/*********************
 *      DEFINES
 *********************/
#define LV_DIALOG_FLAG_AUTO_PARENT  LV_OBJ_FLAG_WIDGET_1
#define MY_CLASS (&lv_dialog_class)

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void dialog_backdrop_event_cb(lv_event_t * e);
static void dialog_key_event_cb(lv_event_t * e);
static void dialog_size_changed_event_cb(lv_event_t * e);
static void dialog_apply_button_role(lv_obj_t * btn, lv_dialog_btn_role_t role);

/**********************
 *  STATIC VARIABLES
 **********************/
const lv_obj_class_t lv_dialog_class = {
    .base_class = &lv_obj_class,
    .width_def = LV_DPI_DEF * 2,
    .height_def = LV_SIZE_CONTENT,
    .instance_size = sizeof(lv_dialog_t),
    .name = "lv_dialog",
};

const lv_obj_class_t lv_dialog_backdrop_class = {
    .base_class = &lv_obj_class,
    .width_def = LV_PCT(100),
    .height_def = LV_PCT(100),
    .instance_size = sizeof(lv_obj_t),
    .name = "lv_dialog_backdrop",
};

const lv_obj_class_t lv_dialog_header_class = {
    .base_class = &lv_obj_class,
    .width_def = LV_PCT(100),
    .height_def = LV_SIZE_CONTENT,
    .instance_size = sizeof(lv_obj_t),
    .name = "lv_dialog_header",
};

const lv_obj_class_t lv_dialog_content_class = {
    .base_class = &lv_obj_class,
    .width_def = LV_PCT(100),
    .height_def = LV_SIZE_CONTENT,
    .instance_size = sizeof(lv_obj_t),
    .name = "lv_dialog_content",
};

const lv_obj_class_t lv_dialog_footer_class = {
    .base_class = &lv_obj_class,
    .width_def = LV_PCT(100),
    .height_def = LV_SIZE_CONTENT,
    .instance_size = sizeof(lv_obj_t),
    .name = "lv_dialog_footer",
};

const lv_obj_class_t lv_dialog_button_class = {
    .base_class = &lv_obj_class,
    .width_def = LV_SIZE_CONTENT,
    .height_def = LV_SIZE_CONTENT,
    .instance_size = sizeof(lv_obj_t),
    .group_def = LV_OBJ_CLASS_GROUP_DEF_TRUE,
    .name = "lv_dialog_button",
};

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * lv_dialog_create(lv_obj_t * parent)
{
    LV_LOG_INFO("begin");
    bool auto_parent = false;
    lv_obj_t * backdrop = NULL;

    if(parent == NULL) {
        auto_parent = true;
        backdrop = lv_obj_class_create_obj(&lv_dialog_backdrop_class, lv_layer_top());
        LV_ASSERT_MALLOC(backdrop);
        if(backdrop == NULL) return NULL;
        lv_obj_class_init_obj(backdrop);
        lv_obj_remove_flag(backdrop, LV_OBJ_FLAG_IGNORE_LAYOUT | LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_set_size(backdrop, LV_PCT(100), LV_PCT(100));
        lv_obj_add_flag(backdrop, LV_OBJ_FLAG_CLICKABLE);
        parent = backdrop;
    }

    lv_obj_t * obj = lv_obj_class_create_obj(MY_CLASS, parent);
    LV_ASSERT_MALLOC(obj);
    if(obj == NULL) {
        if(backdrop) lv_obj_delete(backdrop);
        return NULL;
    }
    lv_obj_class_init_obj(obj);

    lv_dialog_t * dialog = (lv_dialog_t *)obj;
    dialog->backdrop = backdrop;
    dialog->close_on_backdrop = true;
    dialog->close_on_esc = true;

    if(auto_parent) lv_obj_add_flag(obj, LV_DIALOG_FLAG_AUTO_PARENT);

    lv_obj_set_flex_flow(obj, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(obj, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
    lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE);

    dialog->content = lv_obj_class_create_obj(&lv_dialog_content_class, obj);
    LV_ASSERT_MALLOC(dialog->content);
    if(dialog->content == NULL) {
        if(auto_parent) lv_obj_delete(backdrop);
        else lv_obj_delete(obj);
        return NULL;
    }
    lv_obj_class_init_obj(dialog->content);
    lv_obj_set_flex_flow(dialog->content, LV_FLEX_FLOW_COLUMN);
    lv_obj_add_flag(dialog->content, LV_OBJ_FLAG_EVENT_BUBBLE);

    lv_obj_add_event_cb(obj, dialog_key_event_cb, LV_EVENT_KEY, NULL);
    lv_obj_add_event_cb(obj, dialog_size_changed_event_cb, LV_EVENT_SIZE_CHANGED, NULL);

    if(backdrop) {
        lv_obj_add_event_cb(backdrop, dialog_backdrop_event_cb, LV_EVENT_CLICKED, obj);
    }

    lv_obj_center(obj);

    if(dialog->close_on_esc) {
        lv_group_t * def_group = lv_group_get_default();
        if(def_group && lv_obj_get_group(obj) == NULL) {
            lv_group_add_obj(def_group, obj);
        }
        if(lv_obj_get_group(obj)) {
            lv_group_focus_obj(obj);
        }
    }

    return obj;
}

lv_obj_t * lv_dialog_add_title(lv_obj_t * obj, const char * title)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_dialog_t * dialog = (lv_dialog_t *)obj;

    if(dialog->header == NULL) {
        dialog->header = lv_obj_class_create_obj(&lv_dialog_header_class, obj);
        LV_ASSERT_MALLOC(dialog->header);
        if(dialog->header == NULL) return NULL;
        lv_obj_class_init_obj(dialog->header);

        lv_obj_set_flex_flow(dialog->header, LV_FLEX_FLOW_ROW);
        lv_obj_set_flex_align(dialog->header, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
        lv_obj_remove_flag(dialog->header, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_move_to_index(dialog->header, 0);
    }

    if(dialog->title == NULL) {
        dialog->title = lv_label_create(dialog->header);
        lv_obj_set_flex_grow(dialog->title, 1);
    }

    lv_label_set_text(dialog->title, title != NULL ? title : "");

    return dialog->title;
}

lv_obj_t * lv_dialog_add_text(lv_obj_t * obj, const char * text)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_dialog_t * dialog = (lv_dialog_t *)obj;

    lv_obj_t * label = lv_label_create(dialog->content);
    lv_label_set_text(label, text != NULL ? text : "");
    lv_obj_set_width(label, lv_pct(100));

    return label;
}

lv_obj_t * lv_dialog_add_button(lv_obj_t * obj, const char * text, lv_dialog_btn_role_t role)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_dialog_t * dialog = (lv_dialog_t *)obj;

    if(dialog->footer == NULL) {
        dialog->footer = lv_obj_class_create_obj(&lv_dialog_footer_class, obj);
        LV_ASSERT_MALLOC(dialog->footer);
        if(dialog->footer == NULL) return NULL;
        lv_obj_class_init_obj(dialog->footer);

        lv_obj_set_flex_flow(dialog->footer, LV_FLEX_FLOW_ROW);
        lv_obj_set_flex_align(dialog->footer, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
        lv_obj_remove_flag(dialog->footer, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_add_flag(dialog->footer, LV_OBJ_FLAG_EVENT_BUBBLE);
    }

    lv_obj_t * btn = lv_obj_class_create_obj(&lv_dialog_button_class, dialog->footer);
    LV_ASSERT_MALLOC(btn);
    if(btn == NULL) return NULL;
    lv_obj_class_init_obj(btn);
    lv_obj_remove_flag(btn, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(btn, LV_OBJ_FLAG_EVENT_BUBBLE);

    dialog_apply_button_role(btn, role);

    if(text) {
        lv_obj_t * label = lv_label_create(btn);
        lv_label_set_text(label, text);
        lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);
    }

    return btn;
}

void lv_dialog_set_button_role(lv_obj_t * btn, lv_dialog_btn_role_t role)
{
    LV_ASSERT_OBJ(btn, &lv_dialog_button_class);
    dialog_apply_button_role(btn, role);
}

lv_dialog_btn_role_t lv_dialog_get_button_role(lv_obj_t * btn)
{
    LV_ASSERT_OBJ(btn, &lv_dialog_button_class);
    if(lv_obj_has_state(btn, LV_STATE_USER_1)) return LV_DIALOG_BTN_ROLE_PRIMARY;
    if(lv_obj_has_state(btn, LV_STATE_USER_2)) return LV_DIALOG_BTN_ROLE_SECONDARY;
    return LV_DIALOG_BTN_ROLE_OTHER;
}

lv_obj_t * lv_dialog_get_backdrop(lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_dialog_t * dialog = (lv_dialog_t *)obj;
    return dialog->backdrop;
}

lv_obj_t * lv_dialog_get_header(lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_dialog_t * dialog = (lv_dialog_t *)obj;
    return dialog->header;
}

lv_obj_t * lv_dialog_get_content(lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_dialog_t * dialog = (lv_dialog_t *)obj;
    return dialog->content;
}

lv_obj_t * lv_dialog_get_footer(lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_dialog_t * dialog = (lv_dialog_t *)obj;
    return dialog->footer;
}

lv_obj_t * lv_dialog_get_title(lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_dialog_t * dialog = (lv_dialog_t *)obj;
    return dialog->title;
}

void lv_dialog_set_close_on_backdrop(lv_obj_t * obj, bool en)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_dialog_t * dialog = (lv_dialog_t *)obj;
    dialog->close_on_backdrop = en ? 1 : 0;
}

bool lv_dialog_get_close_on_backdrop(lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_dialog_t * dialog = (lv_dialog_t *)obj;
    return dialog->close_on_backdrop;
}

void lv_dialog_set_close_on_esc(lv_obj_t * obj, bool en)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_dialog_t * dialog = (lv_dialog_t *)obj;
    dialog->close_on_esc = en ? 1 : 0;
    if(en) {
        lv_group_t * def_group = lv_group_get_default();
        if(def_group && lv_obj_get_group(obj) == NULL) {
            lv_group_add_obj(def_group, obj);
        }
    }
}

bool lv_dialog_get_close_on_esc(lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_dialog_t * dialog = (lv_dialog_t *)obj;
    return dialog->close_on_esc;
}

void lv_dialog_close(lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    if(lv_obj_has_flag(obj, LV_DIALOG_FLAG_AUTO_PARENT)) lv_obj_delete(lv_obj_get_parent(obj));
    else lv_obj_delete(obj);
}

void lv_dialog_close_async(lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    if(lv_obj_has_flag(obj, LV_DIALOG_FLAG_AUTO_PARENT)) lv_obj_delete_async(lv_obj_get_parent(obj));
    else lv_obj_delete_async(obj);
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void dialog_backdrop_event_cb(lv_event_t * e)
{
    lv_obj_t * dialog = lv_event_get_user_data(e);
    if(dialog == NULL) return;
    if(!lv_obj_is_valid(dialog)) return;

    lv_dialog_t * dialog_dsc = (lv_dialog_t *)dialog;
    if(dialog_dsc->close_on_backdrop) {
        lv_dialog_close(dialog);
    }
}

static void dialog_key_event_cb(lv_event_t * e)
{
    lv_obj_t * obj = lv_event_get_current_target(e);
    lv_dialog_t * dialog = (lv_dialog_t *)obj;

    if(!dialog->close_on_esc) return;

    uint32_t key = lv_event_get_key(e);
    if(key == LV_KEY_ESC) {
        lv_dialog_close(obj);
    }
}

static void dialog_size_changed_event_cb(lv_event_t * e)
{
    lv_obj_t * dialog = lv_event_get_target(e);
    lv_obj_t * content = lv_dialog_get_content(dialog);
    bool is_height_content = (lv_obj_get_style_height(dialog, LV_PART_MAIN) == LV_SIZE_CONTENT);
    lv_obj_set_flex_grow(content, !is_height_content);
}

static void dialog_apply_button_role(lv_obj_t * btn, lv_dialog_btn_role_t role)
{
    lv_obj_remove_state(btn, LV_STATE_USER_1 | LV_STATE_USER_2);
    if(role == LV_DIALOG_BTN_ROLE_PRIMARY) {
        lv_obj_add_state(btn, LV_STATE_USER_1);
    }
    else if(role == LV_DIALOG_BTN_ROLE_SECONDARY) {
        lv_obj_add_state(btn, LV_STATE_USER_2);
    }
}

#endif /*LV_USE_DIALOG*/
