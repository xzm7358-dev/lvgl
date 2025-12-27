.. _lv_dialog:

=================
Dialog (lv_dialog)
=================


Overview
********

Dialog widgets show a centered, modal overlay that requires the user to take action
or complete a small, focused input. A backdrop dims the rest of the UI and blocks
interaction behind the dialog.


.. _lv_dialog_parts_and_styles:

Parts and Styles
****************

The dialog is built from other Widgets, so you can check these Widgets' documentation for details.

- Backdrop: :ref:`base_widget` (class ``lv_dialog_backdrop``)
- Main container: :ref:`base_widget` (class ``lv_dialog``)
- Header: :ref:`base_widget` (class ``lv_dialog_header``)
- Content: :ref:`base_widget` (class ``lv_dialog_content``)
- Footer: :ref:`base_widget` (class ``lv_dialog_footer``)
- Buttons: :ref:`base_widget` (class ``lv_dialog_button``)

Button roles map to user states for styling:

- Primary: :cpp:enumerator:`LV_STATE_USER_1`
- Secondary: :cpp:enumerator:`LV_STATE_USER_2`


.. _lv_dialog_usage:

Usage
*****

Create a dialog
--------------

:cpp:expr:`lv_dialog_create(parent)` creates a dialog.
If ``parent`` is ``NULL`` the default display's top layer will be used and a backdrop
is created.

Add title, text, and buttons
----------------------------

- :cpp:expr:`lv_dialog_add_title(dialog, "Title")` adds or updates the header title.
- :cpp:expr:`lv_dialog_add_text(dialog, "Text")` adds a label into the content area.
- :cpp:expr:`lv_dialog_add_button(dialog, "OK", LV_DIALOG_BTN_ROLE_PRIMARY)` adds a footer button.

Close behavior
--------------

By default, dialogs can be closed by clicking the backdrop or pressing the ESC key.
Disable these behaviors for destructive actions or required inputs:

- :cpp:expr:`lv_dialog_set_close_on_backdrop(dialog, false)`
- :cpp:expr:`lv_dialog_set_close_on_esc(dialog, false)`


.. _lv_dialog_events:

Events
******

No special events are sent by Dialog Widgets.

.. admonition::  Further Reading

    Learn more about :ref:`lv_obj_events` emitted by all Widgets.

    Learn more about :ref:`events`.


.. _lv_dialog_keys:

Keys
****

The ESC key can close the dialog if enabled. See :ref:`lv_dialog_usage`.

.. admonition::  Further Reading

    Learn more about :ref:`indev_keys`.


.. _lv_dialog_example:

Examples
********

.. include:: /examples/widgets/dialog/index.rst


.. _lv_dialog_api:

API
***
