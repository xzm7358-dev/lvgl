/**
 * @file lv_toast.h
 *
 */

#ifndef LV_TOAST_H
#define LV_TOAST_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include "../../lv_conf_internal.h"

#if LV_USE_TOAST

#include "../../core/lv_obj.h"

/*********************
 *      DEFINES
 *********************/
#ifndef LV_TOAST_DEFAULT_TIMEOUT
#define LV_TOAST_DEFAULT_TIMEOUT 3000
#endif

/**********************
 *      TYPEDEFS
 **********************/
typedef enum {
    LV_TOAST_TYPE_INFO = 0,
    LV_TOAST_TYPE_SUCCESS,
    LV_TOAST_TYPE_WARNING,
    LV_TOAST_TYPE_ERROR,
} lv_toast_type_t;

LV_ATTRIBUTE_EXTERN_DATA extern const lv_obj_class_t lv_toast_class;
LV_ATTRIBUTE_EXTERN_DATA extern const lv_obj_class_t lv_toast_icon_class;
LV_ATTRIBUTE_EXTERN_DATA extern const lv_obj_class_t lv_toast_text_class;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * Create a toast widget
 * @param parent    pointer to an object, it will be the parent of the new toast
 * @return          the created toast
 */
lv_obj_t * lv_toast_create(lv_obj_t * parent);

/**
 * Create or reuse a toast on the given parent and show it.
 * If parent is NULL, the default display's top layer will be used.
 * @param parent    pointer to an object, it will be the parent of the toast
 * @param text      text to show
 * @param type      toast type
 * @param timeout   auto close timeout in milliseconds. 0 disables auto close.
 * @return          the shown toast
 */
lv_obj_t * lv_toast_show(lv_obj_t * parent, const char * text, lv_toast_type_t type, uint32_t timeout);

/**
 * Set the toast text
 * @param obj       pointer to a toast
 * @param text      text to show
 */
void lv_toast_set_text(lv_obj_t * obj, const char * text);

/**
 * Get the toast text
 * @param obj       pointer to a toast
 * @return          the current text
 */
const char * lv_toast_get_text(lv_obj_t * obj);

/**
 * Set the toast icon text (e.g. LV_SYMBOL_OK)
 * @param obj       pointer to a toast
 * @param icon      icon text to show, or NULL/empty to hide the icon
 */
void lv_toast_set_icon(lv_obj_t * obj, const char * icon);

/**
 * Get the toast icon text
 * @param obj       pointer to a toast
 * @return          the icon text
 */
const char * lv_toast_get_icon(lv_obj_t * obj);

/**
 * Set the toast type
 * @param obj       pointer to a toast
 * @param type      toast type
 */
void lv_toast_set_type(lv_obj_t * obj, lv_toast_type_t type);

/**
 * Get the toast type
 * @param obj       pointer to a toast
 * @return          the toast type
 */
lv_toast_type_t lv_toast_get_type(lv_obj_t * obj);

/**
 * Set the toast auto close timeout
 * @param obj       pointer to a toast
 * @param timeout   auto close timeout in milliseconds. 0 disables auto close.
 */
void lv_toast_set_timeout(lv_obj_t * obj, uint32_t timeout);

/**
 * Get the toast auto close timeout
 * @param obj       pointer to a toast
 * @return          auto close timeout in milliseconds
 */
uint32_t lv_toast_get_timeout(lv_obj_t * obj);

/**
 * Close (delete) a toast
 * @param obj       pointer to a toast
 */
void lv_toast_close(lv_obj_t * obj);

/**********************
 *      MACROS
 **********************/

#endif /*LV_USE_TOAST*/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LV_TOAST_H*/
