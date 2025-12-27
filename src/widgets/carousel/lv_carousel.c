/**
 * @file lv_carousel.c
 *
 */

/*********************
 *      INCLUDES
 *********************/
#include "lv_carousel_private.h"
#include "../../core/lv_obj_class_private.h"
#include "../../core/lv_obj_private.h"
#include "../../indev/lv_indev_private.h"
#include "../../layouts/flex/lv_flex.h"
#include "../../misc/lv_assert.h"

#if LV_USE_CAROUSEL

#if LV_USE_FLEX == 0
#error "lv_carousel: lv_flex is required. Enable it in lv_conf.h (LV_USE_FLEX 1)"
#endif

/*********************
 *      DEFINES
 *********************/
#define MY_CLASS (&lv_carousel_class)
#define LV_CAROUSEL_DOT_DEF_SIZE (LV_DPI_DEF / 20)

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void lv_carousel_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void lv_carousel_event(const lv_obj_class_t * class_p, lv_event_t * e);
static void carousel_content_event_cb(lv_event_t * e);
static void carousel_dot_event_cb(lv_event_t * e);
static void carousel_sync_items(lv_obj_t * obj);
static void carousel_rebuild_dots(lv_obj_t * obj);
static void carousel_update_dots(lv_carousel_t * carousel);
static void carousel_update_indicator_visibility(lv_carousel_t * carousel);
static void carousel_set_active_internal(lv_obj_t * obj, uint32_t idx, lv_anim_enable_t anim_en, bool send_event);
static uint32_t carousel_get_item_count(const lv_carousel_t * carousel);
static int32_t carousel_get_step(lv_obj_t * content);
static uint32_t carousel_get_index_from_scroll(lv_obj_t * obj);

/**********************
 *  STATIC VARIABLES
 **********************/

const lv_obj_class_t lv_carousel_class = {
    .constructor_cb = lv_carousel_constructor,
    .event_cb = lv_carousel_event,
    .width_def = LV_PCT(100),
    .height_def = LV_PCT(100),
    .instance_size = sizeof(lv_carousel_t),
    .base_class = &lv_obj_class,
    .name = "lv_carousel",
};

const lv_obj_class_t lv_carousel_content_class = {
    .base_class = &lv_obj_class,
    .width_def = LV_PCT(100),
    .height_def = LV_PCT(100),
    .instance_size = sizeof(lv_obj_t),
    .name = "lv_carousel_content",
};

const lv_obj_class_t lv_carousel_indicator_class = {
    .base_class = &lv_obj_class,
    .width_def = LV_SIZE_CONTENT,
    .height_def = LV_SIZE_CONTENT,
    .instance_size = sizeof(lv_obj_t),
    .name = "lv_carousel_indicator",
};

const lv_obj_class_t lv_carousel_dot_class = {
    .base_class = &lv_obj_class,
    .width_def = LV_CAROUSEL_DOT_DEF_SIZE,
    .height_def = LV_CAROUSEL_DOT_DEF_SIZE,
    .instance_size = sizeof(lv_obj_t),
    .name = "lv_carousel_dot",
};

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * lv_carousel_create(lv_obj_t * parent)
{
    LV_LOG_INFO("begin");
    lv_obj_t * obj = lv_obj_class_create_obj(MY_CLASS, parent);
    lv_obj_class_init_obj(obj);
    return obj;
}

lv_obj_t * lv_carousel_add_item(lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);

    lv_carousel_t * carousel = (lv_carousel_t *)obj;
    lv_obj_t * content = carousel->content;
    if(content == NULL) return NULL;

    lv_obj_t * page = lv_obj_create(content);
    LV_ASSERT_MALLOC(page);
    if(page == NULL) return NULL;

    lv_obj_set_size(page, LV_PCT(100), LV_PCT(100));

    carousel_sync_items(obj);
    carousel_set_active_internal(obj, carousel->active_id, LV_ANIM_OFF, false);

    return page;
}

void lv_carousel_set_active(lv_obj_t * obj, uint32_t idx, lv_anim_enable_t anim_en)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    carousel_set_active_internal(obj, idx, anim_en, false);
}

uint32_t lv_carousel_get_active(lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_carousel_t * carousel = (lv_carousel_t *)obj;
    return carousel->active_id;
}

uint32_t lv_carousel_get_item_count(lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_carousel_t * carousel = (lv_carousel_t *)obj;
    return carousel_get_item_count(carousel);
}

lv_obj_t * lv_carousel_get_content(lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_carousel_t * carousel = (lv_carousel_t *)obj;
    return carousel->content;
}

lv_obj_t * lv_carousel_get_indicator(lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_carousel_t * carousel = (lv_carousel_t *)obj;
    return carousel->indicator;
}

void lv_carousel_set_indicator_visible(lv_obj_t * obj, bool en)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_carousel_t * carousel = (lv_carousel_t *)obj;
    carousel->indicator_visible = en;
    carousel_update_indicator_visibility(carousel);
}

bool lv_carousel_get_indicator_visible(lv_obj_t * obj)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_carousel_t * carousel = (lv_carousel_t *)obj;
    return carousel->indicator_visible;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void lv_carousel_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);

    lv_carousel_t * carousel = (lv_carousel_t *)obj;
    carousel->content = NULL;
    carousel->indicator = NULL;
    carousel->active_id = 0;
    carousel->item_cnt = 0;
    carousel->indicator_visible = true;

    lv_obj_set_size(obj, LV_PCT(100), LV_PCT(100));
    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);

    carousel->content = lv_obj_class_create_obj(&lv_carousel_content_class, obj);
    LV_ASSERT_MALLOC(carousel->content);
    if(carousel->content) {
        lv_obj_class_init_obj(carousel->content);
        lv_obj_set_size(carousel->content, LV_PCT(100), LV_PCT(100));
        lv_obj_set_flex_flow(carousel->content, LV_FLEX_FLOW_ROW);
        lv_obj_set_scroll_dir(carousel->content, LV_DIR_HOR);
        lv_obj_set_scroll_snap_x(carousel->content, LV_SCROLL_SNAP_CENTER);
        lv_obj_set_scroll_snap_y(carousel->content, LV_SCROLL_SNAP_NONE);
        lv_obj_add_flag(carousel->content, LV_OBJ_FLAG_SCROLL_ONE);
        lv_obj_set_scrollbar_mode(carousel->content, LV_SCROLLBAR_MODE_OFF);
        lv_obj_remove_flag(carousel->content, LV_OBJ_FLAG_SCROLL_ON_FOCUS);
        lv_obj_add_event_cb(carousel->content, carousel_content_event_cb, LV_EVENT_LAYOUT_CHANGED, obj);
        lv_obj_add_event_cb(carousel->content, carousel_content_event_cb, LV_EVENT_CHILD_CHANGED, obj);
        lv_obj_add_event_cb(carousel->content, carousel_content_event_cb, LV_EVENT_SCROLL_END, obj);
    }

    carousel->indicator = lv_obj_class_create_obj(&lv_carousel_indicator_class, obj);
    LV_ASSERT_MALLOC(carousel->indicator);
    if(carousel->indicator) {
        lv_obj_class_init_obj(carousel->indicator);
        lv_obj_set_flex_flow(carousel->indicator, LV_FLEX_FLOW_ROW);
        lv_obj_set_size(carousel->indicator, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
        lv_obj_remove_flag(carousel->indicator, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_align(carousel->indicator, LV_ALIGN_BOTTOM_MID, 0, -LV_DPX(8));
    }
}

static void lv_carousel_event(const lv_obj_class_t * class_p, lv_event_t * e)
{
    LV_UNUSED(class_p);
    lv_result_t res = lv_obj_event_base(&lv_carousel_class, e);
    if(res != LV_RESULT_OK) return;

    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * target = lv_event_get_current_target(e);

    if(code == LV_EVENT_SIZE_CHANGED) {
        lv_carousel_t * carousel = (lv_carousel_t *)target;
        carousel_set_active_internal(target, carousel->active_id, LV_ANIM_OFF, false);
    }
}

static void carousel_content_event_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj = lv_event_get_user_data(e);
    lv_carousel_t * carousel = (lv_carousel_t *)obj;

    if(code == LV_EVENT_LAYOUT_CHANGED || code == LV_EVENT_CHILD_CHANGED) {
        carousel_sync_items(obj);
        carousel_set_active_internal(obj, carousel->active_id, LV_ANIM_OFF, false);
    }
    else if(code == LV_EVENT_SCROLL_END) {
        lv_indev_t * indev = lv_indev_active();
        if(indev && indev->state == LV_INDEV_STATE_PRESSED) {
            return;
        }

        if(carousel->item_cnt == 0) return;

        uint32_t prev_idx = carousel->active_id;
        uint32_t idx = carousel_get_index_from_scroll(obj);

        if(lv_indev_active()) {
            carousel_set_active_internal(obj, idx, LV_ANIM_ON, false);
        }
        else {
            carousel_set_active_internal(obj, idx, LV_ANIM_OFF, false);
        }

        if(prev_idx != idx) {
            lv_obj_send_event(obj, LV_EVENT_VALUE_CHANGED, NULL);
        }
    }
}

static void carousel_dot_event_cb(lv_event_t * e)
{
    lv_obj_t * dot = lv_event_get_current_target(e);
    lv_obj_t * obj = lv_event_get_user_data(e);
    lv_carousel_t * carousel = (lv_carousel_t *)obj;

    if(dot == NULL || carousel == NULL) return;

    uint32_t idx = (uint32_t)lv_obj_get_index(dot);
    if(idx >= carousel->item_cnt) return;

    uint32_t prev_idx = carousel->active_id;
    carousel_set_active_internal(obj, idx, LV_ANIM_ON, false);

    if(prev_idx != idx) {
        lv_obj_send_event(obj, LV_EVENT_VALUE_CHANGED, NULL);
    }
}

static void carousel_sync_items(lv_obj_t * obj)
{
    lv_carousel_t * carousel = (lv_carousel_t *)obj;
    uint32_t cnt = carousel_get_item_count(carousel);

    if(cnt != carousel->item_cnt) {
        carousel->item_cnt = cnt;
        if(cnt == 0) {
            carousel->active_id = 0;
        }
        else if(carousel->active_id >= cnt) {
            carousel->active_id = cnt - 1;
        }
        carousel_rebuild_dots(obj);
    }
    else {
        carousel_update_dots(carousel);
    }

    carousel_update_indicator_visibility(carousel);
}

static void carousel_rebuild_dots(lv_obj_t * obj)
{
    lv_carousel_t * carousel = (lv_carousel_t *)obj;
    if(carousel->indicator == NULL) return;

    lv_obj_clean(carousel->indicator);

    for(uint32_t i = 0; i < carousel->item_cnt; i++) {
        lv_obj_t * dot = lv_obj_class_create_obj(&lv_carousel_dot_class, carousel->indicator);
        LV_ASSERT_MALLOC(dot);
        if(dot == NULL) continue;
        lv_obj_class_init_obj(dot);
        lv_obj_add_flag(dot, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_remove_flag(dot, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_add_event_cb(dot, carousel_dot_event_cb, LV_EVENT_CLICKED, obj);
    }

    carousel_update_dots(carousel);
}

static void carousel_update_dots(lv_carousel_t * carousel)
{
    if(carousel->indicator == NULL) return;

    uint32_t cnt = lv_obj_get_child_count(carousel->indicator);
    for(uint32_t i = 0; i < cnt; i++) {
        lv_obj_t * dot = lv_obj_get_child(carousel->indicator, i);
        if(dot == NULL) continue;
        lv_obj_set_state(dot, LV_STATE_USER_1, i == carousel->active_id);
    }
}

static void carousel_update_indicator_visibility(lv_carousel_t * carousel)
{
    if(carousel->indicator == NULL) return;

    bool hide = !carousel->indicator_visible || carousel->item_cnt == 0;
    lv_obj_set_flag(carousel->indicator, LV_OBJ_FLAG_HIDDEN, hide);
}

static void carousel_set_active_internal(lv_obj_t * obj, uint32_t idx, lv_anim_enable_t anim_en, bool send_event)
{
    lv_carousel_t * carousel = (lv_carousel_t *)obj;
    uint32_t cnt = carousel_get_item_count(carousel);
    if(cnt == 0) return;

    if(idx >= cnt) idx = cnt - 1;

    bool changed = carousel->active_id != idx;
    carousel->active_id = idx;

    if(carousel->content) {
        lv_obj_update_layout(obj);
        int32_t step = carousel_get_step(carousel->content);
        int32_t x = step * (int32_t)idx;
        if(lv_obj_get_style_base_dir(obj, LV_PART_MAIN) == LV_BASE_DIR_RTL) {
            x = -x;
        }
        lv_obj_scroll_to_x(carousel->content, x, anim_en);
    }

    carousel_update_dots(carousel);

    if(send_event && changed) {
        lv_obj_send_event(obj, LV_EVENT_VALUE_CHANGED, NULL);
    }
}

static uint32_t carousel_get_item_count(const lv_carousel_t * carousel)
{
    if(carousel == NULL || carousel->content == NULL) return 0;
    return lv_obj_get_child_count(carousel->content);
}

static int32_t carousel_get_step(lv_obj_t * content)
{
    int32_t gap = lv_obj_get_style_pad_column(content, LV_PART_MAIN);
    int32_t w = lv_obj_get_content_width(content);
    return w + gap;
}

static uint32_t carousel_get_index_from_scroll(lv_obj_t * obj)
{
    lv_carousel_t * carousel = (lv_carousel_t *)obj;
    lv_obj_t * content = carousel->content;
    if(content == NULL || carousel->item_cnt == 0) return 0;

    lv_point_t p;
    lv_obj_get_scroll_end(content, &p);

    int32_t step = carousel_get_step(content);
    if(step <= 0) return 0;

    int32_t x = p.x;
    if(lv_obj_get_style_base_dir(obj, LV_PART_MAIN) == LV_BASE_DIR_RTL) {
        x = -x;
    }

    int32_t idx = (x + step / 2) / step;
    if(idx < 0) idx = 0;
    if(idx >= (int32_t)carousel->item_cnt) idx = (int32_t)carousel->item_cnt - 1;

    return (uint32_t)idx;
}

#endif /*LV_USE_CAROUSEL*/
