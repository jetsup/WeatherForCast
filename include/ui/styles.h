#ifndef STYLE_H
#define STYLE_H

#include "ui/ui.h"
#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

extern bool ui_style_initialized;

extern lv_style_t style_screen;
extern lv_style_t style_card;
extern lv_style_t style_title;
extern lv_style_t style_value;
extern lv_style_t style_unit;

void styles_init(void);

#ifdef __cplusplus
}
#endif

#endif // STYLE_H