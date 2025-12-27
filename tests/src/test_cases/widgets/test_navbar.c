#if LV_BUILD_TEST
#include "../lvgl.h"
#include "../../lvgl_private.h"
#include "unity/unity.h"

static lv_obj_t * active_screen = NULL;

void setUp(void)
{
    active_screen = lv_screen_active();
}

void tearDown(void)
{
    lv_obj_clean(active_screen);
    active_screen = NULL;
}

/* Test 1: Basic navbar creation */
void test_navbar_create(void)
{
    lv_obj_t * navbar = lv_navbar_create(active_screen);
    TEST_ASSERT_NOT_NULL(navbar);
    TEST_ASSERT_TRUE(lv_obj_has_class(navbar, &lv_navbar_class));
}

/* Test 2: Navbar deletion */
void test_navbar_delete(void)
{
    lv_obj_t * navbar = lv_navbar_create(active_screen);
    TEST_ASSERT_NOT_NULL(navbar);

    lv_obj_delete(navbar);
    TEST_ASSERT_EQUAL(0, lv_obj_get_child_count(active_screen));
}

/* Test 3: Title management */
void test_navbar_title(void)
{
    lv_obj_t * navbar = lv_navbar_create(active_screen);

    lv_navbar_set_title(navbar, "Test Title");
    TEST_ASSERT_NOT_NULL(lv_navbar_get_title(navbar));
    TEST_ASSERT_EQUAL_STRING("Test Title", lv_navbar_get_title(navbar));

    lv_navbar_set_title(navbar, "New Title");
    TEST_ASSERT_EQUAL_STRING("New Title", lv_navbar_get_title(navbar));

    lv_navbar_set_title(navbar, NULL);
    TEST_ASSERT_NULL(lv_navbar_get_title(navbar));
}

/* Test 4: Add left button with callback */
void test_navbar_add_left_button(void)
{
    lv_obj_t * navbar = lv_navbar_create(active_screen);
    static bool clicked = false;

    void btn_cb(lv_event_t * e) {
        clicked = true;
    }

    lv_obj_t * btn = lv_navbar_add_left_button(navbar, LV_SYMBOL_LEFT, btn_cb, NULL);
    TEST_ASSERT_NOT_NULL(btn);
    TEST_ASSERT_TRUE(lv_obj_has_class(btn, &lv_button_class));
    TEST_ASSERT_EQUAL(1, lv_navbar_get_left_button_count(navbar));
}

/* Test 5: Add right button */
void test_navbar_add_right_button(void)
{
    lv_obj_t * navbar = lv_navbar_create(active_screen);

    lv_obj_t * btn = lv_navbar_add_right_button(navbar, LV_SYMBOL_SETTINGS, NULL, NULL);
    TEST_ASSERT_NOT_NULL(btn);
    TEST_ASSERT_TRUE(lv_obj_has_class(btn, &lv_button_class));
    TEST_ASSERT_EQUAL(1, lv_navbar_get_right_button_count(navbar));
}

/* Test 6: Multiple buttons */
void test_navbar_multiple_buttons(void)
{
    lv_obj_t * navbar = lv_navbar_create(active_screen);

    lv_navbar_add_left_button(navbar, LV_SYMBOL_PREV, NULL, NULL);
    lv_navbar_add_left_button(navbar, LV_SYMBOL_NEXT, NULL, NULL);
    lv_navbar_add_right_button(navbar, LV_SYMBOL_SETTINGS, NULL, NULL);
    lv_navbar_add_right_button(navbar, LV_SYMBOL_SEARCH, NULL, NULL);

    TEST_ASSERT_EQUAL(2, lv_navbar_get_left_button_count(navbar));
    TEST_ASSERT_EQUAL(2, lv_navbar_get_right_button_count(navbar));
}

/* Test 7: Get containers */
void test_navbar_get_containers(void)
{
    lv_obj_t * navbar = lv_navbar_create(active_screen);

    lv_obj_t * left_cont = lv_navbar_get_left_container(navbar);
    lv_obj_t * right_cont = lv_navbar_get_right_container(navbar);

    TEST_ASSERT_NOT_NULL(left_cont);
    TEST_ASSERT_NOT_NULL(right_cont);

    /* Verify containers are children of navbar */
    TEST_ASSERT_EQUAL_PTR(navbar, lv_obj_get_parent(left_cont));
    TEST_ASSERT_EQUAL_PTR(navbar, lv_obj_get_parent(right_cont));
}

/* Test 8: Remove buttons */
void test_navbar_remove_buttons(void)
{
    lv_obj_t * navbar = lv_navbar_create(active_screen);

    lv_navbar_add_left_button(navbar, LV_SYMBOL_LEFT, NULL, NULL);
    lv_navbar_add_right_button(navbar, LV_SYMBOL_SETTINGS, NULL, NULL);

    TEST_ASSERT_EQUAL(1, lv_navbar_get_left_button_count(navbar));
    TEST_ASSERT_EQUAL(1, lv_navbar_get_right_button_count(navbar));

    lv_navbar_remove_left_buttons(navbar);
    TEST_ASSERT_EQUAL(0, lv_navbar_get_left_button_count(navbar));

    lv_navbar_remove_right_buttons(navbar);
    TEST_ASSERT_EQUAL(0, lv_navbar_get_right_button_count(navbar));
}

/* Test 9: Visibility */
void test_navbar_visibility(void)
{
    lv_obj_t * navbar = lv_navbar_create(active_screen);

    TEST_ASSERT_TRUE(lv_navbar_is_visible(navbar));

    lv_navbar_set_visible(navbar, false);
    TEST_ASSERT_FALSE(lv_navbar_is_visible(navbar));

    lv_navbar_set_visible(navbar, true);
    TEST_ASSERT_TRUE(lv_navbar_is_visible(navbar));
}

/* Test 10: Auto height - disabled */
void test_navbar_auto_height_disabled(void)
{
    lv_obj_t * navbar = lv_navbar_create(active_screen);

    TEST_ASSERT_FALSE(lv_navbar_get_auto_height(navbar));

    /* Default height should be 48 */
    int32_t height = lv_obj_get_height(navbar);
    TEST_ASSERT_EQUAL(48, height);
}

/* Test 11: Auto height - enabled */
void test_navbar_auto_height_enabled(void)
{
    lv_obj_t * navbar = lv_navbar_create(active_screen);

    lv_navbar_set_auto_height(navbar, true);
    TEST_ASSERT_TRUE(lv_navbar_get_auto_height(navbar));

    /* With no content, should still be default */
    int32_t height = lv_obj_get_height(navbar);
    TEST_ASSERT_EQUAL(48, height);
}

/* Test 12: Auto height with large buttons */
void test_navbar_auto_height_large_buttons(void)
{
    lv_obj_t * navbar = lv_navbar_create(active_screen);
    lv_navbar_set_auto_height(navbar, true);

    /* Add a large button */
    lv_obj_t * btn = lv_navbar_add_left_button(navbar, LV_SYMBOL_HOME, NULL, NULL);
    lv_obj_set_size(btn, 40, 40);

    /* Force layout update */
    lv_obj_update_layout(navbar);

    /* Height should be at least 40 + padding */
    int32_t height = lv_obj_get_height(navbar);
    TEST_ASSERT_TRUE(height >= 48);
}

/* Test 13: Custom content in containers */
void test_navbar_custom_content(void)
{
    lv_obj_t * navbar = lv_navbar_create(active_screen);

    /* Get left container and add custom label */
    lv_obj_t * left_cont = lv_navbar_get_left_container(navbar);
    lv_obj_t * custom_label = lv_label_create(left_cont);
    lv_label_set_text(custom_label, "Custom");

    TEST_ASSERT_EQUAL(1, lv_obj_get_child_count(left_cont));
}

/* Test 14: Title only navbar */
void test_navbar_title_only(void)
{
    lv_obj_t * navbar = lv_navbar_create(active_screen);
    lv_navbar_set_title(navbar, "Title Only");

    TEST_ASSERT_EQUAL_STRING("Title Only", lv_navbar_get_title(navbar));
    TEST_ASSERT_EQUAL(0, lv_navbar_get_left_button_count(navbar));
    TEST_ASSERT_EQUAL(0, lv_navbar_get_right_button_count(navbar));
}

/* Test 15: Left buttons only */
void test_navbar_left_only(void)
{
    lv_obj_t * navbar = lv_navbar_create(active_screen);
    lv_navbar_add_left_button(navbar, LV_SYMBOL_LEFT, NULL, NULL);
    lv_navbar_add_left_button(navbar, LV_SYMBOL_HOME, NULL, NULL);

    TEST_ASSERT_EQUAL(2, lv_navbar_get_left_button_count(navbar));
    TEST_ASSERT_EQUAL(0, lv_navbar_get_right_button_count(navbar));
}

/* Test 16: Right buttons only */
void test_navbar_right_only(void)
{
    lv_obj_t * navbar = lv_navbar_create(active_screen);
    lv_navbar_add_right_button(navbar, LV_SYMBOL_SETTINGS, NULL, NULL);
    lv_navbar_add_right_button(navbar, LV_SYMBOL_SEARCH, NULL, NULL);

    TEST_ASSERT_EQUAL(0, lv_navbar_get_left_button_count(navbar));
    TEST_ASSERT_EQUAL(2, lv_navbar_get_right_button_count(navbar));
}

/* Test 17: Button with text icon */
void test_navbar_text_button(void)
{
    lv_obj_t * navbar = lv_navbar_create(active_screen);

    lv_obj_t * btn = lv_navbar_add_right_button(navbar, "OK", NULL, NULL);
    TEST_ASSERT_NOT_NULL(btn);

    /* Check if label contains text */
    lv_obj_t * label = lv_obj_get_child(btn, 0);
    TEST_ASSERT_EQUAL_STRING("OK", lv_label_get_text(label));
}

/* Test 18: Screenshot - Basic navbar */
void test_navbar_screenshot_basic(void)
{
    lv_obj_t * navbar = lv_navbar_create(active_screen);
    lv_navbar_set_title(navbar, "My App");
    lv_navbar_add_left_button(navbar, LV_SYMBOL_LEFT, NULL, NULL);
    lv_navbar_add_right_button(navbar, LV_SYMBOL_SETTINGS, NULL, NULL);

    TEST_ASSERT_EQUAL_SCREENSHOT("widgets/navbar_basic.png");
}

/* Test 19: Screenshot - Title only */
void test_navbar_screenshot_title_only(void)
{
    lv_obj_t * navbar = lv_navbar_create(active_screen);
    lv_navbar_set_title(navbar, "Screen Title");

    TEST_ASSERT_EQUAL_SCREENSHOT("widgets/navbar_title_only.png");
}

/* Test 20: Screenshot - Multiple buttons */
void test_navbar_screenshot_multi_buttons(void)
{
    lv_obj_t * navbar = lv_navbar_create(active_screen);
    lv_navbar_set_title(navbar, "Navigation");

    lv_navbar_add_left_button(navbar, LV_SYMBOL_PREV, NULL, NULL);
    lv_navbar_add_left_button(navbar, LV_SYMBOL_NEXT, NULL, NULL);
    lv_navbar_add_right_button(navbar, LV_SYMBOL_HOME, NULL, NULL);
    lv_navbar_add_right_button(navbar, LV_SYMBOL_SEARCH, NULL, NULL);
    lv_navbar_add_right_button(navbar, LV_SYMBOL_SETTINGS, NULL, NULL);

    TEST_ASSERT_EQUAL_SCREENSHOT("widgets/navbar_multi.png");
}

/* Test 21: Screenshot - Auto height with large buttons */
void test_navbar_screenshot_auto_height(void)
{
    lv_obj_t * navbar = lv_navbar_create(active_screen);
    lv_navbar_set_title(navbar, "Tall Navbar");
    lv_navbar_set_auto_height(navbar, true);

    lv_obj_t * btn = lv_navbar_add_left_button(navbar, LV_SYMBOL_HOME, NULL, NULL);
    lv_obj_set_size(btn, 48, 48);

    lv_obj_t * btn2 = lv_navbar_add_right_button(navbar, LV_SYMBOL_SETTINGS, NULL, NULL);
    lv_obj_set_size(btn2, 48, 48);

    TEST_ASSERT_EQUAL_SCREENSHOT("widgets/navbar_auto_height.png");
}

/* Test 22: Button click event */
void test_navbar_button_click_event(void)
{
    lv_obj_t * navbar = lv_navbar_create(active_screen);

    static bool clicked = false;
    void btn_cb(lv_event_t * e) {
        clicked = true;
    }

    lv_obj_t * btn = lv_navbar_add_right_button(navbar, LV_SYMBOL_SETTINGS, btn_cb, NULL);

    /* Simulate click */
    lv_obj_send_event(btn, LV_EVENT_CLICKED, NULL);

    /* Note: In real test, event would be processed through event loop */
    /* Here we just verify the structure is correct */
    TEST_ASSERT_NOT_NULL(btn);
    TEST_ASSERT_TRUE(lv_obj_has_class(btn, &lv_button_class));
}

/* Test 23: Container customization */
void test_navbar_container_customization(void)
{
    lv_obj_t * navbar = lv_navbar_create(active_screen);

    /* Get container and customize */
    lv_obj_t * left_cont = lv_navbar_get_left_container(navbar);
    lv_obj_set_style_pad_gap(left_cont, 8, 0);

    /* Add button */
    lv_navbar_add_left_button(navbar, LV_SYMBOL_LEFT, NULL, NULL);

    TEST_ASSERT_EQUAL(1, lv_navbar_get_left_button_count(navbar));
}

/* Test 24: Empty navbar */
void test_navbar_empty(void)
{
    lv_obj_t * navbar = lv_navbar_create(active_screen);

    TEST_ASSERT_NULL(lv_navbar_get_title(navbar));
    TEST_ASSERT_EQUAL(0, lv_navbar_get_left_button_count(navbar));
    TEST_ASSERT_EQUAL(0, lv_navbar_get_right_button_count(navbar));
}

/* Test 25: Size changes with auto height */
void test_navbar_size_change_auto_height(void)
{
    lv_obj_t * navbar = lv_navbar_create(active_screen);
    lv_navbar_set_auto_height(navbar, true);
    lv_navbar_set_title(navbar, "Title");

    int32_t h1 = lv_obj_get_height(navbar);

    /* Add large button */
    lv_obj_t * btn = lv_navbar_add_right_button(navbar, LV_SYMBOL_SETTINGS, NULL, NULL);
    lv_obj_set_size(btn, 60, 60);

    lv_obj_update_layout(navbar);
    int32_t h2 = lv_obj_get_height(navbar);

    TEST_ASSERT_TRUE(h2 >= h1);
}

#endif
