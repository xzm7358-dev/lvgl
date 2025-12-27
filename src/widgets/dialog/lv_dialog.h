/**
 * @file lv_dialog.h
 *
 */

#ifndef LV_DIALOG_H
#define LV_DIALOG_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include "../../lv_conf_internal.h"

#if LV_USE_DIALOG

#include "../../core/lv_obj.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/
typedef enum {
    LV_DIALOG_BTN_ROLE_PRIMARY = 0,
    LV_DIALOG_BTN_ROLE_SECONDARY,
    LV_DIALOG_BTN_ROLE_OTHER,
} lv_dialog_btn_role_t;

LV_ATTRIBUTE_EXTERN_DATA extern const lv_obj_class_t lv_dialog_class;
LV_ATTRIBUTE_EXTERN_DATA extern const lv_obj_class_t lv_dialog_backdrop_class;
LV_ATTRIBUTE_EXTERN_DATA extern const lv_obj_class_t lv_dialog_header_class;
LV_ATTRIBUTE_EXTERN_DATA extern const lv_obj_class_t lv_dialog_content_class;
LV_ATTRIBUTE_EXTERN_DATA extern const lv_obj_class_t lv_dialog_footer_class;
LV_ATTRIBUTE_EXTERN_DATA extern const lv_obj_class_t lv_dialog_button_class;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * Create a dialog
 * @param parent    pointer to an object, it will be the parent of the new dialog
 *                  If NULL, the default display's top layer will be used and a backdrop will be created.
 * @return          the created dialog
 */
lv_obj_t * lv_dialog_create(lv_obj_t * parent);

/**
 * Add or update the title of a dialog
 * @param obj       pointer to a dialog
 * @param title     title text
 * @return          the title label object
 */
lv_obj_t * lv_dialog_add_title(lv_obj_t * obj, const char * title);

/**
 * Add a text label to the content area
 * @param obj       pointer to a dialog
 * @param text      text to add
 * @return          the created label
 */
lv_obj_t * lv_dialog_add_text(lv_obj_t * obj, const char * text);

/**
 * Add a footer button with a role
 * @param obj       pointer to a dialog
 * @param text      button text
 * @param role      button role (primary/secondary/other)
 * @return          the created button
 */
lv_obj_t * lv_dialog_add_button(lv_obj_t * obj, const char * text, lv_dialog_btn_role_t role);

/**
 * Set the role of a dialog footer button
 * @param btn       pointer to a dialog button
 * @param role      button role (primary/secondary/other)
 */
void lv_dialog_set_button_role(lv_obj_t * btn, lv_dialog_btn_role_t role);

/**
 * Get the role of a dialog footer button
 * @param btn       pointer to a dialog button
 * @return          the button role
 */
lv_dialog_btn_role_t lv_dialog_get_button_role(lv_obj_t * btn);

/**
 * Get the backdrop object (NULL if no backdrop was created)
 * @param obj       pointer to a dialog
 * @return          the backdrop object
 */
lv_obj_t * lv_dialog_get_backdrop(lv_obj_t * obj);

/**
 * Get the dialog header container
 * @param obj       pointer to a dialog
 * @return          the header object or NULL if not created
 */
lv_obj_t * lv_dialog_get_header(lv_obj_t * obj);

/**
 * Get the dialog content container
 * @param obj       pointer to a dialog
 * @return          the content object
 */
lv_obj_t * lv_dialog_get_content(lv_obj_t * obj);

/**
 * Get the dialog footer container
 * @param obj       pointer to a dialog
 * @return          the footer object or NULL if not created
 */
lv_obj_t * lv_dialog_get_footer(lv_obj_t * obj);

/**
 * Get the title label
 * @param obj       pointer to a dialog
 * @return          the title label or NULL if not created
 */
lv_obj_t * lv_dialog_get_title(lv_obj_t * obj);

/**
 * Enable or disable closing by clicking the backdrop
 * @param obj       pointer to a dialog
 * @param en        true: close on backdrop click, false: ignore backdrop clicks
 */
void lv_dialog_set_close_on_backdrop(lv_obj_t * obj, bool en);

/**
 * Get whether closing by clicking the backdrop is enabled
 * @param obj       pointer to a dialog
 * @return          true if close on backdrop click is enabled
 */
bool lv_dialog_get_close_on_backdrop(lv_obj_t * obj);

/**
 * Enable or disable closing with the ESC key
 * @param obj       pointer to a dialog
 * @param en        true: close on ESC, false: ignore ESC
 */
void lv_dialog_set_close_on_esc(lv_obj_t * obj, bool en);

/**
 * Get whether closing with the ESC key is enabled
 * @param obj       pointer to a dialog
 * @return          true if close on ESC is enabled
 */
bool lv_dialog_get_close_on_esc(lv_obj_t * obj);

/**
 * Close (delete) a dialog
 * @param obj       pointer to a dialog
 */
void lv_dialog_close(lv_obj_t * obj);

/**
 * Close (delete) a dialog asynchronously
 * @param obj       pointer to a dialog
 */
void lv_dialog_close_async(lv_obj_t * obj);

/**********************
 *      MACROS
 **********************/

#endif /*LV_USE_DIALOG*/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LV_DIALOG_H*/
