#include "ui/screens/dashboard_screen.hpp"

#include <stdio.h>

lv_obj_t *temp_value_label;
lv_obj_t *hum_value_label;

lv_obj_t *dashboard_screen_create(void) {
  styles_init();

  lv_obj_t *dashboard_scr = lv_obj_create(NULL);
  lv_obj_add_style(dashboard_scr, &style_screen, 0);

  /* Title */
  lv_obj_t *title = lv_label_create(dashboard_scr);
  lv_label_set_text(title, "Dashboard Screen");
  lv_obj_add_style(title, &style_title, 0);
  lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 16);

  /* Temperature card */
  lv_obj_t *temp_card = lv_obj_create(dashboard_scr);
  lv_obj_add_style(temp_card, &style_card, 0);
  lv_obj_set_size(temp_card, 200, 120);
  lv_obj_align(temp_card, LV_ALIGN_CENTER, 0, -60);

  lv_obj_t *temp_title = lv_label_create(temp_card);
  lv_label_set_text(temp_title, "Temperature");
  lv_obj_add_style(temp_title, &style_title, 0);
  lv_obj_align(temp_title, LV_ALIGN_TOP_LEFT, 0, 0);

  temp_value_label = lv_label_create(temp_card);
  lv_label_set_text(temp_value_label, "20°C");
  lv_obj_add_style(temp_value_label, &style_value, 0);
  lv_obj_align(temp_value_label, LV_ALIGN_BOTTOM_LEFT, 0, 0);

  /* Humidity card */
  lv_obj_t *hum_card = lv_obj_create(dashboard_scr);
  lv_obj_add_style(hum_card, &style_card, 0);
  lv_obj_set_size(hum_card, 200, 120);
  lv_obj_align(hum_card, LV_ALIGN_CENTER, 0, 80);

  lv_obj_t *hum_title = lv_label_create(hum_card);
  lv_label_set_text(hum_title, "Humidity");
  lv_obj_add_style(hum_title, &style_title, 0);
  lv_obj_align(hum_title, LV_ALIGN_TOP_LEFT, 0, 0);

  hum_value_label = lv_label_create(hum_card);
  lv_label_set_text(hum_value_label, "69%");
  lv_obj_add_style(hum_value_label, &style_value, 0);
  lv_obj_align(hum_value_label, LV_ALIGN_BOTTOM_LEFT, 0, 0);

  /* Swipe to conditions */
  lv_obj_add_event_cb(dashboard_scr, circular_swipe_event_cb, LV_EVENT_GESTURE,
                      NULL);

  return dashboard_scr;
}

void dashboard_screen_update(int temperature, int humidity) {
  lv_label_set_text_fmt(temp_value_label, "%d°C", temperature);
  lv_label_set_text_fmt(hum_value_label, "%d%%", humidity);
}