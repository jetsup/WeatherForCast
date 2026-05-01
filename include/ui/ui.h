#ifndef UI_H
#define UI_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

// ====================== SCREENS ======================
// Dashboard screen
extern lv_obj_t *dashboard_screen;
lv_obj_t *dashboard_screen_create(void);
void dashboard_screen_update(int tempVal, int humVal);

// Settings screen
extern lv_obj_t *settings_screen;
lv_obj_t *settings_screen_create(void);

// Track Screens
extern lv_obj_t *last_vertical_scr;
extern lv_obj_t *last_horizontal_scr;

// ====================== SCREEN UTILS ======================
void ui_init(void);
// Use a helper to handle the loading logic safely
void ui_load_screen_safe(lv_obj_t **target_scr_ptr,
                         lv_obj_t *(*create_func)(void),
                         lv_screen_load_anim_t anim);

// ====================== EVENTS ======================
void circular_swipe_event_cb(lv_event_t *e);

#ifdef __cplusplus
}
#endif
#endif // UI_H