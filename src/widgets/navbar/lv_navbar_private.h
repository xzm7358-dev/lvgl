/**
 * @file lv_navbar_private.h
 *
 */

#ifndef LV_NAVBAR_PRIVATE_H
#define LV_NAVBAR_PRIVATE_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include "lv_navbar.h"
#include "../../core/lv_obj_private.h"

#if LV_USE_NAVBAR != 0

/**********************
 *      TYPEDEFS
 **********************/

/**
 * Data of navbar object
 */
struct _lv_navbar_t {
    lv_obj_t obj;                    /* Base object */
    char * title;                    /* Navbar title */
    bool title_static;               /* True if title is static */
    lv_obj_t * left_cont;            /* Left button container */
    lv_obj_t * right_cont;           /* Right button container */
    lv_obj_t * title_label;          /* Title label */
    uint8_t left_btn_count;          /* Left button count */
    uint8_t right_btn_count;         /* Right button count */
    bool auto_height;                /* Auto height mode */
};

#endif /* LV_USE_NAVBAR != 0 */

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LV_NAVBAR_PRIVATE_H*/
