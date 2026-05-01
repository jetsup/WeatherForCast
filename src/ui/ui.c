#include "ui/ui.h"

lv_obj_t *dashboard_screen;
lv_obj_t *settings_screen;
lv_obj_t *last_vertical_scr;
lv_obj_t *last_horizontal_scr;

// ====================== SCREEN UTILS ======================
void ui_init(void) {
  dashboard_screen = dashboard_screen_create();
  settings_screen = settings_screen_create();
  last_vertical_scr = NULL;
  last_horizontal_scr = dashboard_screen;

  lv_screen_load(dashboard_screen);
}

void ui_load_screen_safe(lv_obj_t **target_scr_ptr,
                         lv_obj_t *(*create_func)(void),
                         lv_screen_load_anim_t anim) {
  lv_obj_t *new_scr = create_func();

  // Load the new screen and delete the OLD one automatically from memory
  lv_screen_load_anim(new_scr, anim, 300, 0, true);

  // Update your global pointer to the newly created screen
  *target_scr_ptr = new_scr;
}
