/**
 * @file lv_navbar.h
 *
 */

#ifndef LV_NAVBAR_H
#define LV_NAVBAR_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include "../../lv_conf_internal.h"

#if LV_USE_NAVBAR != 0

#include "../../core/lv_obj.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/* Forward declarations */
struct _lv_navbar_t;
typedef struct _lv_navbar_t lv_navbar_t;

LV_ATTRIBUTE_EXTERN_DATA extern const lv_obj_class_t lv_navbar_class;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * Create a navbar object
 * @param parent    pointer to an object, it will be the parent of the new navbar
 * @return          pointer to the created navbar
 */
lv_obj_t * lv_navbar_create(lv_obj_t * parent);

/**
 * Set the title of the navbar
 * @param obj       pointer to a navbar object
 * @param title     pointer to the title text (NULL to clear)
 */
void lv_navbar_set_title(lv_obj_t * obj, const char * title);

/**
 * Get the title of the navbar
 * @param obj       pointer to a navbar object
 * @return          pointer to the title string
 */
const char * lv_navbar_get_title(const lv_obj_t * obj);

/**
 * Add a button to the left side of navbar
 * @param obj       pointer to a navbar object
 * @param icon      pointer to the icon symbol (LV_SYMBOL_*) or text
 * @param callback  the callback when button is clicked (can be NULL)
 * @param user_data user data to pass to callback
 * @return          pointer to the created button
 */
lv_obj_t * lv_navbar_add_left_button(lv_obj_t * obj, const char * icon, lv_event_cb_t callback, void * user_data);

/**
 * Add a button to the right side of navbar
 * @param obj       pointer to a navbar object
 * @param icon      pointer to the icon symbol (LV_SYMBOL_*) or text
 * @param callback  the callback when button is clicked (can be NULL)
 * @param user_data user data to pass to callback
 * @return          pointer to the created button
 */
lv_obj_t * lv_navbar_add_right_button(lv_obj_t * obj, const char * icon, lv_event_cb_t callback, void * user_data);

/**
 * Get the left button container
 * @param obj       pointer to a navbar object
 * @return          pointer to the left container
 */
lv_obj_t * lv_navbar_get_left_container(lv_obj_t * obj);

/**
 * Get the right button container
 * @param obj       pointer to a navbar object
 * @return          pointer to the right container
 */
lv_obj_t * lv_navbar_get_right_container(lv_obj_t * obj);

/**
 * Remove all buttons from the left side
 * @param obj       pointer to a navbar object
 */
void lv_navbar_remove_left_buttons(lv_obj_t * obj);

/**
 * Remove all buttons from the right side
 * @param obj       pointer to a navbar object
 */
void lv_navbar_remove_right_buttons(lv_obj_t * obj);

/**
 * Get the count of left buttons
 * @param obj       pointer to a navbar object
 * @return          number of left buttons
 */
uint32_t lv_navbar_get_left_button_count(const lv_obj_t * obj);

/**
 * Get the count of right buttons
 * @param obj       pointer to a navbar object
 * @return          number of right buttons
 */
uint32_t lv_navbar_get_right_button_count(const lv_obj_t * obj);

/**
 * Set navbar visibility
 * @param obj       pointer to a navbar object
 * @param visible   true to show, false to hide
 */
void lv_navbar_set_visible(lv_obj_t * obj, bool visible);

/**
 * Check if navbar is visible
 * @param obj       pointer to a navbar object
 * @return          true if visible
 */
bool lv_navbar_is_visible(const lv_obj_t * obj);

/**
 * Set auto height mode
 * @param obj         pointer to a navbar object
 * @param auto_height true to enable auto height
 */
void lv_navbar_set_auto_height(lv_obj_t * obj, bool auto_height);

/**
 * Get auto height mode
 * @param obj       pointer to a navbar object
 * @return          true if auto height is enabled
 */
bool lv_navbar_get_auto_height(const lv_obj_t * obj);

/**********************
 *      MACROS
 **********************/

#endif /*LV_USE_NAVBAR*/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LV_NAVBAR_H*/
