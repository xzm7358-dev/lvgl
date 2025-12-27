/**
 * @file lv_carousel.h
 *
 */

#ifndef LV_CAROUSEL_H
#define LV_CAROUSEL_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include "../../lv_conf_internal.h"

#if LV_USE_CAROUSEL

#include "../../core/lv_obj.h"

/*********************
 *      DEFINES
 *********************/

LV_ATTRIBUTE_EXTERN_DATA extern const lv_obj_class_t lv_carousel_class;
LV_ATTRIBUTE_EXTERN_DATA extern const lv_obj_class_t lv_carousel_content_class;
LV_ATTRIBUTE_EXTERN_DATA extern const lv_obj_class_t lv_carousel_indicator_class;
LV_ATTRIBUTE_EXTERN_DATA extern const lv_obj_class_t lv_carousel_dot_class;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * Create a carousel widget
 * @param parent    pointer to a parent widget
 * @return          the created carousel
 */
lv_obj_t * lv_carousel_create(lv_obj_t * parent);

/**
 * Add a page to the carousel
 * @param obj       pointer to a carousel widget
 * @return          the created page container
 */
lv_obj_t * lv_carousel_add_item(lv_obj_t * obj);

/**
 * Set the active page
 * @param obj       pointer to a carousel widget
 * @param idx       index of the page to activate
 * @param anim_en   LV_ANIM_ON/OFF
 */
void lv_carousel_set_active(lv_obj_t * obj, uint32_t idx, lv_anim_enable_t anim_en);

/**
 * Get the active page index
 * @param obj       pointer to a carousel widget
 * @return          zero based active page index
 */
uint32_t lv_carousel_get_active(lv_obj_t * obj);

/**
 * Get the number of pages
 * @param obj       pointer to a carousel widget
 * @return          page count
 */
uint32_t lv_carousel_get_item_count(lv_obj_t * obj);

/**
 * Get the content container
 * @param obj       pointer to a carousel widget
 * @return          the content container
 */
lv_obj_t * lv_carousel_get_content(lv_obj_t * obj);

/**
 * Get the indicator container
 * @param obj       pointer to a carousel widget
 * @return          the indicator container
 */
lv_obj_t * lv_carousel_get_indicator(lv_obj_t * obj);

/**
 * Show or hide the indicator
 * @param obj       pointer to a carousel widget
 * @param en        true: show indicator, false: hide indicator
 */
void lv_carousel_set_indicator_visible(lv_obj_t * obj, bool en);

/**
 * Get whether the indicator is visible
 * @param obj       pointer to a carousel widget
 * @return          true if indicator is visible
 */
bool lv_carousel_get_indicator_visible(lv_obj_t * obj);

/**********************
 *      MACROS
 **********************/

#endif /*LV_USE_CAROUSEL*/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LV_CAROUSEL_H*/
