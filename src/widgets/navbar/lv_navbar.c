/**
 * @file lv_navbar.c
 *
 */

/*********************
 *      INCLUDES
 *********************/
#include "lv_navbar_private.h"
#include "../../core/lv_obj_class_private.h"

#if LV_USE_NAVBAR

#include "../../misc/lv_assert.h"
#include "../../core/lv_obj_private.h"
#include "../../stdlib/lv_string.h"
#include "../../stdlib/lv_sprintf.h"
#include "../../misc/lv_event.h"
#include "../../layouts/lv_layout.h"
#include "../../layouts/flex/lv_flex.h"
#include "../label/lv_label.h"
#include "../button/lv_button.h"

/*********************
 *      DEFINES
 *********************/
#define MY_CLASS (&lv_navbar_class)

#define LV_NAVBAR_DEFAULT_HEIGHT 48
#define LV_NAVBAR_PADDING 8
#define LV_NAVBAR_BUTTON_GAP 4

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void lv_navbar_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void lv_navbar_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void lv_navbar_event(const lv_obj_class_t * class_p, lv_event_t * e);
static void update_navbar_layout(lv_obj_t * obj);
static void update_auto_height(lv_obj_t * obj);

/**********************
 *  STATIC VARIABLES
 **********************/
const lv_obj_class_t lv_navbar_class = {
    .constructor_cb = lv_navbar_constructor,
    .destructor_cb = lv_navbar_destructor,
    .event_cb = lv_navbar_event,
    .width_def = LV_PCT(100),
    .height_def = LV_NAVBAR_DEFAULT_HEIGHT,
    .instance_size = sizeof(lv_navbar_t),
    .base_class = &lv_obj_class,
    .name = "lv_navbar",
};

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * lv_navbar_create(lv_obj_t * parent)
{
    LV_LOG_INFO("begin");
    lv_obj_t * obj = lv_obj_class_create_obj(MY_CLASS, parent);
    lv_obj_class_init_obj(obj);
    return obj;
}

void lv_navbar_set_title(lv_obj_t * obj, const char * title)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_navbar_t * navbar = (lv_navbar_t *)obj;

    /* Free old title if it was dynamically allocated */
    if(navbar->title && !navbar->title_static) {
        lv_free(navbar->title);
        navbar->title = NULL;
    }

    if(title == NULL) {
        navbar->title = NULL;
        navbar->title_static = false;
    }
    else {
        size_t len = lv_strlen(title);
        char * new_title = lv_malloc(len + 1);
        if(new_title == NULL) {
            LV_LOG_WARN("Failed to allocate memory for title");
            navbar->title = NULL;
            navbar->title_static = false;
            if(navbar->title_label) {
                lv_obj_add_flag(navbar->title_label, LV_OBJ_FLAG_HIDDEN);
            }
            update_navbar_layout(obj);
            return;
        }
        lv_strcpy(new_title, title);
        navbar->title = new_title;
        navbar->title_static = false;
    }

    /* Update label */
    if(navbar->title_label) {
        if(title) {
            lv_label_set_text(navbar->title_label, title);
            lv_obj_remove_flag(navbar->title_label, LV_OBJ_FLAG_HIDDEN);
        }
        else {
            lv_obj_add_flag(navbar->title_label, LV_OBJ_FLAG_HIDDEN);
        }
    }

    update_navbar_layout(obj);
}

const char * lv_navbar_get_title(const lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_navbar_t * navbar = (lv_navbar_t *)obj;
    return navbar->title;
}

lv_obj_t * lv_navbar_add_left_button(lv_obj_t * obj, const char * icon, lv_event_cb_t callback, void * user_data)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_navbar_t * navbar = (lv_navbar_t *)obj;

    if(!navbar->left_cont) return NULL;

    /* Create button */
    lv_obj_t * btn = lv_button_create(navbar->left_cont);
    if(!btn) return NULL;

    lv_obj_set_size(btn, 36, 36);
    lv_obj_remove_flag(btn, LV_OBJ_FLAG_SCROLLABLE);

    /* Add label with icon/text */
    lv_obj_t * label = lv_label_create(btn);
    if(label && icon) {
        lv_label_set_text(label, icon);
    }
    if(label) {
        lv_obj_center(label);
    }

    /* Add event callback */
    if(callback) {
        lv_obj_add_event_cb(btn, callback, LV_EVENT_CLICKED, user_data);
    }

    navbar->left_btn_count++;
    update_navbar_layout(obj);

    return btn;
}

lv_obj_t * lv_navbar_add_right_button(lv_obj_t * obj, const char * icon, lv_event_cb_t callback, void * user_data)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_navbar_t * navbar = (lv_navbar_t *)obj;

    if(!navbar->right_cont) return NULL;

    /* Create button */
    lv_obj_t * btn = lv_button_create(navbar->right_cont);
    if(!btn) return NULL;

    lv_obj_set_size(btn, 36, 36);
    lv_obj_remove_flag(btn, LV_OBJ_FLAG_SCROLLABLE);

    /* Add label with icon/text */
    lv_obj_t * label = lv_label_create(btn);
    if(label && icon) {
        lv_label_set_text(label, icon);
    }
    if(label) {
        lv_obj_center(label);
    }

    /* Add event callback */
    if(callback) {
        lv_obj_add_event_cb(btn, callback, LV_EVENT_CLICKED, user_data);
    }

    navbar->right_btn_count++;
    update_navbar_layout(obj);

    return btn;
}

lv_obj_t * lv_navbar_get_left_container(lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_navbar_t * navbar = (lv_navbar_t *)obj;
    return navbar->left_cont;
}

lv_obj_t * lv_navbar_get_right_container(lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_navbar_t * navbar = (lv_navbar_t *)obj;
    return navbar->right_cont;
}

void lv_navbar_remove_left_buttons(lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_navbar_t * navbar = (lv_navbar_t *)obj;

    if(navbar->left_cont) {
        lv_obj_clean(navbar->left_cont);
        navbar->left_btn_count = 0;
        update_navbar_layout(obj);
    }
}

void lv_navbar_remove_right_buttons(lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_navbar_t * navbar = (lv_navbar_t *)obj;

    if(navbar->right_cont) {
        lv_obj_clean(navbar->right_cont);
        navbar->right_btn_count = 0;
        update_navbar_layout(obj);
    }
}

uint32_t lv_navbar_get_left_button_count(const lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_navbar_t * navbar = (lv_navbar_t *)obj;
    return navbar->left_btn_count;
}

uint32_t lv_navbar_get_right_button_count(const lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_navbar_t * navbar = (lv_navbar_t *)obj;
    return navbar->right_btn_count;
}

void lv_navbar_set_visible(lv_obj_t * obj, bool visible)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);

    if(visible) {
        lv_obj_remove_flag(obj, LV_OBJ_FLAG_HIDDEN);
    }
    else {
        lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
    }
}

bool lv_navbar_is_visible(const lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    return !lv_obj_has_flag(obj, LV_OBJ_FLAG_HIDDEN);
}

void lv_navbar_set_auto_height(lv_obj_t * obj, bool auto_height)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_navbar_t * navbar = (lv_navbar_t *)obj;

    if(navbar->auto_height == auto_height) return;

    navbar->auto_height = auto_height;
    update_auto_height(obj);
}

bool lv_navbar_get_auto_height(const lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_navbar_t * navbar = (lv_navbar_t *)obj;
    return navbar->auto_height;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void lv_navbar_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    LV_TRACE_OBJ_CREATE("begin");

    lv_navbar_t * navbar = (lv_navbar_t *)obj;

    /* Initialize widget data */
    navbar->title = NULL;
    navbar->title_static = false;
    navbar->left_btn_count = 0;
    navbar->right_btn_count = 0;
    navbar->auto_height = false;

    /* Set up main container layout - Flex Row with space between */
    lv_obj_set_flex_flow(obj, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(obj, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_all(obj, LV_NAVBAR_PADDING, 0);
    lv_obj_set_style_pad_gap(obj, LV_NAVBAR_BUTTON_GAP, 0);

    /* Default styling */
    lv_obj_set_style_bg_color(obj, lv_palette_main(LV_PALETTE_PRIMARY), 0);
    lv_obj_set_style_text_color(obj, lv_color_white(), 0);
    lv_obj_set_style_radius(obj, 0, 0);

    /* Create left button container */
    navbar->left_cont = lv_obj_create(obj);
    lv_obj_set_flex_flow(navbar->left_cont, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_gap(navbar->left_cont, LV_NAVBAR_BUTTON_GAP, 0);
    lv_obj_remove_flag(navbar->left_cont, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_remove_flag(navbar->left_cont, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_opa(navbar->left_cont, LV_OPA_TRANSPARENT, 0);
    lv_obj_set_style_border_width(navbar->left_cont, 0, 0);
    lv_obj_set_style_pad_all(navbar->left_cont, 0, 0);

    /* Create title label */
    navbar->title_label = lv_label_create(obj);
    lv_obj_set_flex_grow(navbar->title_label, 1);
    lv_obj_set_style_text_align(navbar->title_label, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_add_flag(navbar->title_label, LV_OBJ_FLAG_HIDDEN);

    /* Create right button container */
    navbar->right_cont = lv_obj_create(obj);
    lv_obj_set_flex_flow(navbar->right_cont, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_gap(navbar->right_cont, LV_NAVBAR_BUTTON_GAP, 0);
    lv_obj_remove_flag(navbar->right_cont, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_remove_flag(navbar->right_cont, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_opa(navbar->right_cont, LV_OPA_TRANSPARENT, 0);
    lv_obj_set_style_border_width(navbar->right_cont, 0, 0);
    lv_obj_set_style_pad_all(navbar->right_cont, 0, 0);

    LV_TRACE_OBJ_CREATE("finished");
}

static void lv_navbar_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    lv_navbar_t * navbar = (lv_navbar_t *)obj;

    /* Free title if dynamically allocated */
    if(navbar->title && !navbar->title_static) {
        lv_free(navbar->title);
    }
}

static void lv_navbar_event(const lv_obj_class_t * class_p, lv_event_t * e)
{
    LV_UNUSED(class_p);

    lv_result_t res;
    res = lv_obj_event_base(MY_CLASS, e);
    if(res != LV_RESULT_OK) return;

    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj = lv_event_get_current_target(e);
    lv_navbar_t * navbar = (lv_navbar_t *)obj;

    if(code == LV_EVENT_SIZE_CHANGED) {
        if(navbar->auto_height) {
            update_auto_height(obj);
        }
    }
    else if(code == LV_EVENT_STYLE_CHANGED) {
        update_navbar_layout(obj);
    }
}

static void update_navbar_layout(lv_obj_t * obj)
{
    lv_navbar_t * navbar = (lv_navbar_t *)obj;

    /* Update auto height if enabled */
    if(navbar->auto_height) {
        update_auto_height(obj);
    }
}

static void update_auto_height(lv_obj_t * obj)
{
    lv_navbar_t * navbar = (lv_navbar_t *)obj;

    if(!navbar->auto_height) {
        lv_obj_set_height(obj, LV_NAVBAR_DEFAULT_HEIGHT);
        return;
    }

    /* Calculate required height based on content */
    int32_t max_height = LV_NAVBAR_DEFAULT_HEIGHT;

    /* Check left container height */
    if(navbar->left_cont && lv_obj_get_child_count(navbar->left_cont) > 0) {
        lv_obj_update_layout(navbar->left_cont);
        int32_t left_h = lv_obj_get_height(navbar->left_cont);
        if(left_h > max_height) max_height = left_h;
    }

    /* Check right container height */
    if(navbar->right_cont && lv_obj_get_child_count(navbar->right_cont) > 0) {
        lv_obj_update_layout(navbar->right_cont);
        int32_t right_h = lv_obj_get_height(navbar->right_cont);
        if(right_h > max_height) max_height = right_h;
    }

    /* Check title label height */
    if(navbar->title_label && !lv_obj_has_flag(navbar->title_label, LV_OBJ_FLAG_HIDDEN)) {
        lv_obj_update_layout(navbar->title_label);
        int32_t title_h = lv_obj_get_height(navbar->title_label);
        if(title_h > max_height) max_height = title_h;
    }

    /* Add padding */
    max_height += LV_NAVBAR_PADDING * 2;

    lv_obj_set_height(obj, max_height);
}

#endif /*LV_USE_NAVBAR*/
