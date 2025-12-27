.. _lv_navbar:

====================
Navigation Bar (lv_navbar)
====================

Overview
********

The Navigation Bar widget provides a standard navigation bar for applications, typically positioned at the top of the screen. It includes:

- **Title display**: Central title text
- **Left actions**: Back button, menu, or other left-side actions
- **Right actions**: Settings, search, or other right-side actions
- **Flexible content**: Support for custom widgets in button containers
- **Auto height**: Optional automatic height adjustment based on content

The Navigation Bar is ideal for:
- Mobile application headers
- Desktop application toolbars
- Page navigation controls
- Action button containers

.. _lv_navbar_parts_and_styles:

Parts and Styles
****************

**Main Navbar** (``lv_navbar_t``)
  - :cpp:enumerator:`LV_PART_MAIN` - The background of the navbar
  - Uses Flex Row layout with space-between alignment
  - Default style: Primary color background, white text

**Left Container** (internal)
  - :cpp:enumerator:`LV_PART_ITEMS` - Left button container
  - Flex Row layout with 4px gap
  - Transparent background

**Title Label** (internal)
  - :cpp:enumerator:`LV_PART_ITEMS` - Title text label
  - Center aligned, grows to fill available space

**Right Container** (internal)
  - :cpp:enumerator:`LV_PART_ITEMS` - Right button container
  - Flex Row layout with 4px gap
  - Transparent background

.. _lv_navbar_usage:

Usage
*****

Creating a Navbar
-----------------

.. code-block:: c

    lv_obj_t * navbar = lv_navbar_create(parent);
    lv_navbar_set_title(navbar, "My App");

Setting the Title
-----------------

.. code-block:: c

    lv_navbar_set_title(navbar, "Page Title");
    const char * title = lv_navbar_get_title(navbar);

Adding Buttons
--------------

**Convenient API:**

.. code-block:: c

    /* Left button with callback */
    lv_navbar_add_left_button(navbar, LV_SYMBOL_LEFT, my_callback, NULL);

    /* Right button without callback */
    lv_navbar_add_right_button(navbar, LV_SYMBOL_SETTINGS, NULL, NULL);

**Custom content:**

.. code-block:: c

    /* Get container and add custom widgets */
    lv_obj_t * left_cont = lv_navbar_get_left_container(navbar);
    lv_obj_t * custom_btn = lv_button_create(left_cont);
    /* ... customize button ... */

Removing Buttons
----------------

.. code-block:: c

    lv_navbar_remove_left_buttons(navbar);
    lv_navbar_remove_right_buttons(navbar);

Button Count
------------

.. code-block:: c

    uint32_t left_count = lv_navbar_get_left_button_count(navbar);
    uint32_t right_count = lv_navbar_get_right_button_count(navbar);

Visibility Control
------------------

.. code-block:: c

    lv_navbar_set_visible(navbar, false);  /* Hide */
    bool is_visible = lv_navbar_is_visible(navbar);

Auto Height Mode
----------------

By default, the navbar has a fixed height of 48px. With auto height enabled, it adjusts based on content:

.. code-block:: c

    lv_navbar_set_auto_height(navbar, true);
    bool auto_height = lv_navbar_get_auto_height(navbar);

Event Handling
--------------

Buttons can have individual callbacks:

.. code-block:: c

    static void button_cb(lv_event_t * e)
    {
        LV_LOG_USER("Button clicked");
    }

    lv_navbar_add_left_button(navbar, LV_SYMBOL_LEFT, button_cb, NULL);

.. _lv_navbar_examples:

Examples
********

.. include:: /examples/widgets/navbar/index.rst

.. _lv_navbar_api:

API
***

.. doxygenfile:: lv_navbar.h
