/**
 * @file lv_toast_private.h
 *
 */

#ifndef LV_TOAST_PRIVATE_H
#define LV_TOAST_PRIVATE_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#include "lv_toast.h"

#if LV_USE_TOAST
#include "../../core/lv_obj_private.h"
#include "../../misc/lv_timer.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

struct _lv_toast_t {
    lv_obj_t obj;
    lv_obj_t * icon;
    lv_obj_t * label;
    lv_timer_t * timer;
    lv_toast_type_t type;
    uint32_t timeout;
};

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**********************
 *      MACROS
 **********************/

#endif /*LV_USE_TOAST*/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LV_TOAST_PRIVATE_H*/
