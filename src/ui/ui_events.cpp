#include "ui/ui.h"
#include <Arduino.h>

void circular_swipe_event_cb(lv_event_t *e) {

  lv_dir_t dir = lv_indev_get_gesture_dir(lv_indev_active());
  lv_obj_t *current_scr = lv_screen_active();
  lv_obj_t *target_scr = NULL;
  lv_screen_load_anim_t anim;

  if (dir == LV_DIR_RIGHT || dir == LV_DIR_LEFT) {
    // Horizontal Rotation
    if (current_scr == settings_screen)
      return;

    anim = (dir == LV_DIR_LEFT) ? LV_SCREEN_LOAD_ANIM_MOVE_LEFT
                                : LV_SCREEN_LOAD_ANIM_MOVE_RIGHT;

    if (dir == LV_DIR_LEFT) {
    } else {
    }
  } else if (dir == LV_DIR_TOP || dir == LV_DIR_BOTTOM) {
    // Vertical Rotation
    if (current_scr != settings_screen) {
      last_horizontal_scr = current_scr;
      target_scr = settings_screen;
      anim = dir == LV_DIR_TOP ? LV_SCREEN_LOAD_ANIM_MOVE_TOP
                               : LV_SCREEN_LOAD_ANIM_MOVE_BOTTOM;
    } else {
      target_scr =
          (last_horizontal_scr) ? last_horizontal_scr : dashboard_screen;
      anim = dir == LV_DIR_TOP ? LV_SCREEN_LOAD_ANIM_MOVE_TOP
                               : LV_SCREEN_LOAD_ANIM_MOVE_BOTTOM;
    }
  }

  if (target_scr) {
    lv_screen_load_anim(target_scr, anim, 300, 0, false);
  }
}
