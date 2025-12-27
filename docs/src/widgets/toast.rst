.. _lv_toast:

================
Toast (lv_toast)
================


Overview
********

Toast widgets show short, lightweight messages that do not interrupt the user flow.
They are typically used for confirmations, non-blocking errors, or background status.
Toasts auto close after a short timeout (2 to 4 seconds is typical).


.. _lv_toast_parts_and_styles:

Parts and Styles
****************

The toast is built from other Widgets, so you can check these Widgets' documentation for details.

- Main container: :ref:`base_widget`
- Icon: :ref:`lv_label` (class ``lv_toast_icon``)
- Text: :ref:`lv_label` (class ``lv_toast_text``)


.. _lv_toast_usage:

Usage
*****

Create a toast
-------------

:cpp:expr:`lv_toast_create(parent)` creates a toast.
If ``parent`` is ``NULL`` the default display's top layer will be used.

The default auto close timeout can be configured with :c:macro:`LV_TOAST_DEFAULT_TIMEOUT`.
Use :cpp:expr:`lv_toast_set_timeout(toast, 0)` to keep a toast open.


Quick show helper
-----------------

:cpp:expr:`lv_toast_show(parent, text, type, timeout)` creates or reuses a toast on the given parent,
updates its content, and restarts the timeout. This helps avoid stacking too many toasts.

Set an icon
-----------

Use :cpp:expr:`lv_toast_set_icon(toast, icon_text)` to show an icon. Pass ``NULL`` or an empty string
to hide it. Symbols like :c:macro:`LV_SYMBOL_OK` work well here.


Types
-----

Toasts support these types:

- :cpp:enumerator:`LV_TOAST_TYPE_INFO`
- :cpp:enumerator:`LV_TOAST_TYPE_SUCCESS`
- :cpp:enumerator:`LV_TOAST_TYPE_WARNING`
- :cpp:enumerator:`LV_TOAST_TYPE_ERROR`

Each type maps to a user state for styling:

- Info: :cpp:enumerator:`LV_STATE_USER_1`
- Success: :cpp:enumerator:`LV_STATE_USER_2`
- Warning: :cpp:enumerator:`LV_STATE_USER_3`
- Error: :cpp:enumerator:`LV_STATE_USER_4`


.. _lv_toast_events:

Events
******

No special events are sent by Toast Widgets.

.. admonition::  Further Reading

    Learn more about :ref:`lv_obj_events` emitted by all Widgets.

    Learn more about :ref:`events`.


.. _lv_toast_keys:

Keys
****

No *Keys* are processed by Toast Widgets.

.. admonition::  Further Reading

    Learn more about :ref:`indev_keys`.


.. _lv_toast_example:

Examples
********

.. include:: /examples/widgets/toast/index.rst


.. _lv_toast_api:

API
***
