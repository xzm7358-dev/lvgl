/**
 * @file lv_toast.c
 *
 */

/*********************
 *      INCLUDES
 *********************/
#include "lv_toast_private.h"
#include "../../core/lv_obj_class_private.h"
#include "../../display/lv_display.h"
#include "../../layouts/flex/lv_flex.h"
#include "../label/lv_label.h"
#include "../../misc/lv_assert.h"

#if LV_USE_TOAST

#if LV_USE_LABEL == 0
#error "lv_toast: lv_label is required. Enable it in lv_conf.h (LV_USE_LABEL 1)"
#endif

/*********************
 *      DEFINES
 *********************/
#define MY_CLASS (&lv_toast_class)

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void lv_toast_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void lv_toast_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void toast_timeout_cb(lv_timer_t * timer);
static lv_state_t toast_type_to_state(lv_toast_type_t type);
static void toast_restart_timer(lv_toast_t * toast);
static void toast_remove_duplicates(lv_obj_t * parent, lv_obj_t * keep);

/**********************
 *  STATIC VARIABLES
 **********************/
const lv_obj_class_t lv_toast_class = {
    .base_class = &lv_obj_class,
    .constructor_cb = lv_toast_constructor,
    .destructor_cb = lv_toast_destructor,
    .width_def = LV_DPI_DEF * 2,
    .height_def = LV_SIZE_CONTENT,
    .instance_size = sizeof(lv_toast_t),
    .name = "lv_toast",
};

const lv_obj_class_t lv_toast_icon_class = {
    .base_class = &lv_label_class,
    .width_def = LV_SIZE_CONTENT,
    .height_def = LV_SIZE_CONTENT,
    .name = "lv_toast_icon",
};

const lv_obj_class_t lv_toast_text_class = {
    .base_class = &lv_label_class,
    .width_def = LV_SIZE_CONTENT,
    .height_def = LV_SIZE_CONTENT,
    .name = "lv_toast_text",
};

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * lv_toast_create(lv_obj_t * parent)
{
    LV_LOG_INFO("begin");
    if(parent == NULL) parent = lv_layer_top();

    lv_obj_t * obj = lv_obj_class_create_obj(MY_CLASS, parent);
    LV_ASSERT_MALLOC(obj);
    if(obj == NULL) return NULL;
    lv_obj_class_init_obj(obj);
    return obj;
}

lv_obj_t * lv_toast_show(lv_obj_t * parent, const char * text, lv_toast_type_t type, uint32_t timeout)
{
    if(parent == NULL) parent = lv_layer_top();

    lv_obj_t * toast = lv_obj_get_child_by_type(parent, 0, MY_CLASS);
    if(toast == NULL) {
        toast = lv_toast_create(parent);
        if(toast == NULL) return NULL;
    }

    toast_remove_duplicates(parent, toast);

    lv_obj_move_to_index(toast, (int32_t)lv_obj_get_child_count(parent) - 1);

    lv_toast_set_text(toast, text);
    lv_toast_set_type(toast, type);
    lv_toast_set_timeout(toast, timeout);
    lv_obj_remove_flag(toast, LV_OBJ_FLAG_HIDDEN);

    return toast;
}

void lv_toast_set_text(lv_obj_t * obj, const char * text)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_toast_t * toast = (lv_toast_t *)obj;
    if(toast->label == NULL) return;
    lv_label_set_text(toast->label, text != NULL ? text : "");
}

const char * lv_toast_get_text(lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_toast_t * toast = (lv_toast_t *)obj;
    if(toast->label == NULL) return "";
    return lv_label_get_text(toast->label);
}

void lv_toast_set_icon(lv_obj_t * obj, const char * icon)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_toast_t * toast = (lv_toast_t *)obj;
    if(toast->icon == NULL) return;

    if(icon && icon[0] != '\0') {
        lv_label_set_text(toast->icon, icon);
        lv_obj_remove_flag(toast->icon, LV_OBJ_FLAG_HIDDEN);
    }
    else {
        lv_label_set_text(toast->icon, "");
        lv_obj_add_flag(toast->icon, LV_OBJ_FLAG_HIDDEN);
    }
}

const char * lv_toast_get_icon(lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_toast_t * toast = (lv_toast_t *)obj;
    if(toast->icon == NULL) return "";
    return lv_label_get_text(toast->icon);
}

void lv_toast_set_type(lv_obj_t * obj, lv_toast_type_t type)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_toast_t * toast = (lv_toast_t *)obj;

    if(toast->type == type) return;

    lv_obj_remove_state(obj, LV_STATE_USER_1 | LV_STATE_USER_2 | LV_STATE_USER_3 | LV_STATE_USER_4);
    lv_obj_add_state(obj, toast_type_to_state(type));
    toast->type = type;
}

lv_toast_type_t lv_toast_get_type(lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_toast_t * toast = (lv_toast_t *)obj;
    return toast->type;
}

void lv_toast_set_timeout(lv_obj_t * obj, uint32_t timeout)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_toast_t * toast = (lv_toast_t *)obj;

    toast->timeout = timeout;
    toast_restart_timer(toast);
}

uint32_t lv_toast_get_timeout(lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_toast_t * toast = (lv_toast_t *)obj;
    return toast->timeout;
}

void lv_toast_close(lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_obj_delete(obj);
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void lv_toast_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    LV_TRACE_OBJ_CREATE("begin");

    lv_toast_t * toast = (lv_toast_t *)obj;

    lv_obj_add_flag(obj, LV_OBJ_FLAG_FLOATING | LV_OBJ_FLAG_STATE_TRICKLE);
    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_CLICK_FOCUSABLE | LV_OBJ_FLAG_PRESS_LOCK |
                       LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_SCROLL_ELASTIC | LV_OBJ_FLAG_SCROLL_MOMENTUM |
                       LV_OBJ_FLAG_SCROLL_CHAIN | LV_OBJ_FLAG_SCROLL_WITH_ARROW | LV_OBJ_FLAG_SCROLL_ON_FOCUS |
                       LV_OBJ_FLAG_GESTURE_BUBBLE | LV_OBJ_FLAG_SNAPPABLE);

    lv_obj_set_flex_flow(obj, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(obj, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_max_width(obj, LV_PCT(100), 0);
    lv_obj_align(obj, LV_ALIGN_BOTTOM_MID, 0, -LV_DPX(24));

    toast->icon = lv_obj_class_create_obj(&lv_toast_icon_class, obj);
    LV_ASSERT_MALLOC(toast->icon);
    if(toast->icon) {
        lv_obj_class_init_obj(toast->icon);
        lv_label_set_text(toast->icon, "");
        lv_obj_add_flag(toast->icon, LV_OBJ_FLAG_HIDDEN);
        lv_obj_remove_flag(toast->icon, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    }

    toast->label = lv_obj_class_create_obj(&lv_toast_text_class, obj);
    LV_ASSERT_MALLOC(toast->label);
    if(toast->label) {
        lv_obj_class_init_obj(toast->label);
        lv_label_set_long_mode(toast->label, LV_LABEL_LONG_MODE_WRAP);
        lv_label_set_text(toast->label, "");
        lv_obj_set_flex_grow(toast->label, 1);
        lv_obj_remove_flag(toast->label, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    }

    toast->type = LV_TOAST_TYPE_INFO;
    lv_obj_add_state(obj, toast_type_to_state(toast->type));

    toast->timeout = LV_TOAST_DEFAULT_TIMEOUT;
    toast_restart_timer(toast);

    LV_TRACE_OBJ_CREATE("finished");
}

static void lv_toast_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    lv_toast_t * toast = (lv_toast_t *)obj;

    if(toast->timer) {
        lv_timer_delete(toast->timer);
        toast->timer = NULL;
    }
}

static void toast_timeout_cb(lv_timer_t * timer)
{
    lv_obj_t * obj = lv_timer_get_user_data(timer);
    if(obj == NULL) {
        lv_timer_delete(timer);
        return;
    }

    if(!lv_obj_is_valid(obj)) {
        lv_timer_delete(timer);
        return;
    }

    lv_toast_t * toast = (lv_toast_t *)obj;
    toast->timer = NULL;
    lv_timer_delete(timer);
    lv_obj_delete(obj);
}

static lv_state_t toast_type_to_state(lv_toast_type_t type)
{
    switch(type) {
        case LV_TOAST_TYPE_SUCCESS:
            return LV_STATE_USER_2;
        case LV_TOAST_TYPE_WARNING:
            return LV_STATE_USER_3;
        case LV_TOAST_TYPE_ERROR:
            return LV_STATE_USER_4;
        case LV_TOAST_TYPE_INFO:
        default:
            return LV_STATE_USER_1;
    }
}

static void toast_restart_timer(lv_toast_t * toast)
{
    if(toast->timeout == 0) {
        if(toast->timer) {
            lv_timer_delete(toast->timer);
            toast->timer = NULL;
        }
        return;
    }

    if(toast->timer == NULL) {
        toast->timer = lv_timer_create(toast_timeout_cb, toast->timeout, toast);
        if(toast->timer == NULL) return;
        lv_timer_set_repeat_count(toast->timer, 1);
    }
    else {
        lv_timer_set_period(toast->timer, toast->timeout);
        lv_timer_reset(toast->timer);
        lv_timer_set_repeat_count(toast->timer, 1);
    }
}

static void toast_remove_duplicates(lv_obj_t * parent, lv_obj_t * keep)
{
    uint32_t count = lv_obj_get_child_count_by_type(parent, MY_CLASS);
    while(count--) {
        lv_obj_t * child = lv_obj_get_child_by_type(parent, (int32_t)count, MY_CLASS);
        if(child != keep) {
            lv_obj_delete(child);
        }
    }
}

#endif /*LV_USE_TOAST*/
