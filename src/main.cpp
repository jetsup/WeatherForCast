#include "display.hpp"
#include <Arduino.h>

#include "ui/ui.h"

unsigned long now_millis = 0;
unsigned long previous_update_time = 0;
unsigned long previous_serial_update_time = 0;

volatile int current_temperature = 0;
volatile int current_humidity = 0;

SemaphoreHandle_t lvgl_mutex;

LGFX tft;

// Task Handles
TaskHandle_t lvglTaskHandle = NULL;
TaskHandle_t appTaskHandle = NULL;

void lvglTask(void *pvParameters) {
  while (1) {
    if (xSemaphoreTake(lvgl_mutex, portMAX_DELAY) == pdTRUE) {
      tft.updateTouch();
      dashboard_screen_update(current_temperature, current_humidity);
      lv_timer_handler();
      xSemaphoreGive(lvgl_mutex);
    }
    vTaskDelay(pdMS_TO_TICKS(5));
  }
}

void appTask(void *pvParameters) {
  while (1) {
    now_millis = millis();

    if (now_millis - previous_serial_update_time > 2000) {
      current_temperature = random(20, 30);
      current_humidity = random(40, 60);

      Serial.printf("Temp: %d, Hum: %d\n", current_temperature,
                    current_humidity);
      previous_serial_update_time = now_millis;
    }

    vTaskDelay(pdMS_TO_TICKS(10));
  }
}

void my_disp_flush(lv_display_t *display, const lv_area_t *area,
                   unsigned char *data) {
  uint32_t w = lv_area_get_width(area);
  uint32_t h = lv_area_get_height(area);
  tft.pushImageDMA(area->x1, area->y1, w, h, (uint16_t *)data);
  lv_display_flush_ready(display);
}

void my_touchpad_read(lv_indev_t *indev_driver, lv_indev_data_t *data) {
  uint16_t x, y;
  if (tft.getFirstTouch(&x, &y)) {
    data->state = LV_INDEV_STATE_PRESSED;
    data->point.x = x;
    data->point.y = y;
    // Optional debug:
    // Serial.printf("LVGL Touch X: %d, Y: %d\n", x, y);
  } else {
    data->state = LV_INDEV_STATE_RELEASED;
  }
  data->continue_reading = false;
}

uint32_t my_tick(void) { return millis(); }

void setup() {
  Serial.begin(115200);
  Serial.println("Starting...");

  tft.init();
  tft.setBrightness(255);

  lv_init();
  lv_tick_set_cb(my_tick);

  lv_display_t *disp = lv_display_create(SCREEN_WIDTH, SCREEN_HEIGHT);
  lv_display_set_color_format(disp, LV_COLOR_FORMAT_RGB565_SWAPPED);
  lv_display_set_flush_cb(disp, my_disp_flush);

  uint8_t *buf1 = (uint8_t *)heap_caps_malloc(LV_BUFFER_SIZE, MALLOC_CAP_DMA);
  uint8_t *buf2 = (uint8_t *)heap_caps_malloc(LV_BUFFER_SIZE, MALLOC_CAP_DMA);
  lv_display_set_buffers(disp, buf1, buf2, LV_BUFFER_SIZE,
                         LV_DISPLAY_RENDER_MODE_PARTIAL);

  lv_indev_t *indev = lv_indev_create();
  lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
  lv_indev_set_read_cb(indev, my_touchpad_read);

  ui_init();

  lv_obj_t *scr = lv_screen_active();
  lv_obj_add_flag(scr, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_add_flag(dashboard_screen, LV_OBJ_FLAG_SCROLLABLE);

  lvgl_mutex = xSemaphoreCreateMutex();

  xTaskCreatePinnedToCore(lvglTask, "lvglTask", 8192, NULL, 3, &lvglTaskHandle,
                          1);
  xTaskCreatePinnedToCore(appTask, "appTask", 8192, NULL, 1, &appTaskHandle, 0);
}

void loop() { vTaskDelete(NULL); }
