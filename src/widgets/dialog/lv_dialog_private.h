/**
 * @file lv_dialog_private.h
 *
 */

#ifndef LV_DIALOG_PRIVATE_H
#define LV_DIALOG_PRIVATE_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#include "lv_dialog.h"

#if LV_USE_DIALOG
#include "../../core/lv_obj_private.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

struct _lv_dialog_t {
    lv_obj_t obj;
    lv_obj_t * backdrop;
    lv_obj_t * header;
    lv_obj_t * title;
    lv_obj_t * content;
    lv_obj_t * footer;
    bool close_on_backdrop : 1;
    bool close_on_esc : 1;
};

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**********************
 *      MACROS
 **********************/

#endif /*LV_USE_DIALOG*/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LV_DIALOG_PRIVATE_H*/
