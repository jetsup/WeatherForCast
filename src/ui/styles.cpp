#include <ui/styles.h>

bool ui_style_initialized = false;


lv_style_t style_screen;
lv_style_t style_card;
lv_style_t style_title;
lv_style_t style_value;
lv_style_t style_unit;

void styles_init(void) {
  if (ui_style_initialized)
    return;

  lv_style_init(&style_screen);
  lv_style_set_bg_color(&style_screen, lv_color_hex(0x101820));
  lv_style_set_bg_opa(&style_screen, LV_OPA_COVER);

  lv_style_init(&style_card);
  lv_style_set_bg_color(&style_card, lv_color_hex(0x1E2A38));
  lv_style_set_radius(&style_card, 16);
  lv_style_set_pad_all(&style_card, 20);

  lv_style_init(&style_title);
  lv_style_set_text_color(&style_title, lv_color_hex(0xAAB6C3));
  lv_style_set_text_font(&style_title, &lv_font_montserrat_14);

  lv_style_init(&style_value);
  lv_style_set_text_color(&style_value, lv_color_white());
  lv_style_set_text_font(&style_value, &lv_font_montserrat_32);

  lv_style_init(&style_unit);
  lv_style_set_text_color(&style_unit, lv_color_hex(0x7FDBFF));
  lv_style_set_text_font(&style_unit, &lv_font_montserrat_16);

  ui_style_initialized = true;
}
