#include "ui/screens/settings_screen.hpp"


lv_obj_t *settings_screen_create(void) {
  settings_screen = lv_obj_create(NULL);
  lv_obj_add_style(settings_screen, &style_screen, 0);

  /* Title */
  lv_obj_t *title = lv_label_create(settings_screen);
  lv_label_set_text(title, "System Settings");
  lv_obj_add_style(title, &style_title, 0);
  lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 15);

  /* Container for settings */
  lv_obj_t *cont = lv_obj_create(settings_screen);
  lv_obj_set_size(cont, 230, 280);
  lv_obj_align(cont, LV_ALIGN_CENTER, 0, 15);
  lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_COLUMN);
  lv_obj_add_style(cont, &style_card, 0); // Reuse your card style

  /* Brightness Slider */
  lv_obj_t *br_label = lv_label_create(cont);
  lv_label_set_text(br_label, "Brightness");
  lv_obj_set_style_text_color(br_label, lv_color_hex(0xFFFFFF), 0);

  lv_obj_t *slider = lv_slider_create(cont);
  lv_obj_set_width(slider, lv_pct(100));
  lv_slider_set_range(slider, 10, 255);

  /* Theme Toggle */
  lv_obj_t *theme_cont = lv_obj_create(cont);
  lv_obj_set_size(theme_cont, lv_pct(100), 35);
  lv_obj_set_flex_flow(theme_cont, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(theme_cont, LV_FLEX_ALIGN_SPACE_BETWEEN,
                        LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_remove_flag(theme_cont, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_style_pad_all(theme_cont, 0, 0);
  lv_obj_set_style_border_width(theme_cont, 0, 0);
  lv_obj_set_style_bg_opa(theme_cont, 0, 0);

  lv_obj_t *theme_label = lv_label_create(theme_cont);
  lv_label_set_text(theme_label, "Dark Mode");
  lv_obj_set_style_text_color(theme_label, lv_color_hex(0xFFFFFF), 0);

  lv_obj_t *sw = lv_switch_create(theme_cont);
  lv_obj_set_height(sw, lv_pct(50));

  /* WiFi Button */
  lv_obj_t *wifi_btn = lv_button_create(cont);
  lv_obj_set_width(wifi_btn, lv_pct(100));
  lv_obj_t *btn_lbl = lv_label_create(wifi_btn);
  lv_label_set_text(btn_lbl, "Setup WiFi Network");
  lv_obj_center(btn_lbl);

  /* Circular Swipe */
  lv_obj_add_event_cb(settings_screen, circular_swipe_event_cb,
                      LV_EVENT_GESTURE, NULL);

  return settings_screen;
}
