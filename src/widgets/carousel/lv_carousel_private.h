/**
 * @file lv_carousel_private.h
 *
 */

#ifndef LV_CAROUSEL_PRIVATE_H
#define LV_CAROUSEL_PRIVATE_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#include "lv_carousel.h"

#if LV_USE_CAROUSEL
#include "../../core/lv_obj_private.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

struct _lv_carousel_t {
    lv_obj_t obj;
    lv_obj_t * content;
    lv_obj_t * indicator;
    uint32_t active_id;
    uint32_t item_cnt;
    bool indicator_visible;
};

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**********************
 *      MACROS
 **********************/

#endif /*LV_USE_CAROUSEL*/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LV_CAROUSEL_PRIVATE_H*/
