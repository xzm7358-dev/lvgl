.. _lv_carousel:

======================
Carousel (lv_carousel)
======================


Overview
********

Carousel widgets show a sequence of full-width pages that can be swiped horizontally.
An indicator row of dots shows the number of pages and the active one.


.. _lv_carousel_parts_and_styles:

Parts and Styles
****************

The carousel is built from other Widgets, so you can check these Widgets' documentation for details.

- Main container: :ref:`base_widget` (class ``lv_carousel``)
- Content container: :ref:`base_widget` (class ``lv_carousel_content``)
- Indicator container: :ref:`base_widget` (class ``lv_carousel_indicator``)
- Indicator dots: :ref:`base_widget` (class ``lv_carousel_dot``)

The active dot uses :cpp:enumerator:`LV_STATE_USER_1` for styling.


.. _lv_carousel_usage:

Usage
*****

Create a carousel
-----------------

:cpp:expr:`lv_carousel_create(parent)` creates a carousel.

Add pages
---------

:cpp:expr:`lv_carousel_add_item(carousel)` adds a page and returns the page container.
Create the content of each page on the returned object.

Change the active page
----------------------

:cpp:expr:`lv_carousel_set_active(carousel, idx, anim_en)` scrolls to the requested page.

Indicator control
-----------------

Use :cpp:expr:`lv_carousel_get_indicator(carousel)` to align or style the indicator container.
Use :cpp:expr:`lv_carousel_set_indicator_visible(carousel, en)` to show or hide it.


.. _lv_carousel_events:

Events
******

- :cpp:enumerator:`LV_EVENT_VALUE_CHANGED` is sent when the active page changes.

.. admonition::  Further Reading

    Learn more about :ref:`lv_obj_events` emitted by all Widgets.

    Learn more about :ref:`events`.


.. _lv_carousel_keys:

Keys
****

No *Keys* are processed by Carousel Widgets.

.. admonition::  Further Reading

    Learn more about :ref:`indev_keys`.


.. _lv_carousel_example:

Examples
********

.. include:: /examples/widgets/carousel/index.rst


.. _lv_carousel_api:

API
***
