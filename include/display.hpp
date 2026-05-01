#pragma once

#include "Arduino_GFX_Library.h"
#include "drivers/bus/esp_panel_bus_i2c.hpp"
#include "drivers/touch/esp_panel_touch_chsc6540.hpp"
#include <Arduino.h>
#include <vector>

#define SCREEN_WIDTH 240
#define SCREEN_HEIGHT 320

#define LV_BUFFER_SIZE (SCREEN_WIDTH * SCREEN_HEIGHT * 2)

#define LCD_DC 41
#define LCD_CS 42
#define LCD_SCK 40
#define LCD_MOSI 45
#define LCD_MISO -1
#define LCD_RST 39
#define LCD_BL 13

#define LCD_IM0 47
#define LCD_IM1 48

/* ================= Touch config (CHSC6540) ================= */
#define TOUCH_NAME CHSC6540
#define TOUCH_ADDRESS 0
#define TOUCH_WIDTH 240
#define TOUCH_HEIGHT 320
#define TOUCH_I2C_FREQ_HZ (400 * 1000)
#define TOUCH_SDA 1
#define TOUCH_SCL 3
#define TOUCH_SDA_PULLUP 1
#define TOUCH_SCL_PULLUP 1
#define TOUCH_RST_IO -1
#define TOUCH_RST_ACTIVE_LEVEL 1
#define TOUCH_INT_IO -1
#define TOUCH_READ_PERIOD_MS 30
#define TOUCH_ENABLE_INTERRUPT_CALLBACK 1
#define TOUCH_ENABLE_CREATE_WITH_CONFIG 0

#define _EXAMPLE_TOUCH_CLASS(name, ...) Touch##name(__VA_ARGS__)
#define EXAMPLE_TOUCH_CLASS(name, ...) _EXAMPLE_TOUCH_CLASS(name, ##__VA_ARGS__)

using namespace esp_panel::drivers;

class LGFX {
public:
  /* ===== Display ===== */
  Arduino_DataBus *bus = new Arduino_ESP32SPIDMA(LCD_DC, LCD_CS, LCD_SCK,
                                                 LCD_MOSI, LCD_MISO, SPI2_HOST);

  Arduino_GFX *gfx =
      new Arduino_ST7789(bus, LCD_RST, 4 /* rotation */, false /* IPS */,
                         SCREEN_WIDTH, SCREEN_HEIGHT);

  /* ===== Touch ===== */
  Touch *touch = nullptr;

  LGFX() {}

  void init() {
    /* LCD IM0/IM1 */
    pinMode(LCD_IM0, OUTPUT);
    digitalWrite(LCD_IM0, LOW);
    pinMode(LCD_IM1, OUTPUT);
    digitalWrite(LCD_IM1, HIGH);

    ledcAttach(LCD_BL, 12000, 8);

    gfx->begin();

    /* ===== Touch setup ===== */
    setupTouch();

    Serial.println("Reading touch points and buttons...");
  }

  void setBrightness(uint8_t brightness) { ledcWrite(LCD_BL, brightness); }

  void pushImageDMA(int32_t x, int32_t y, int32_t w, int32_t h,
                    uint16_t *data) {
    int size = w * h;
    for (int i = 0; i < size; i++) {
      uint16_t r = data[i] & 0b0001111100000000;
      uint16_t g = data[i] & 0b1110000000000111;
      uint16_t b = data[i] & 0b0000000011111000;
      data[i] = g | (r >> 5) | (b << 5);
    }
    gfx->draw16bitBeRGBBitmap(x, y, data, w, h);
  }

  /* ===== Touch polling ===== */
  void updateTouch() {
    if (touch)
      touch->readRawData(-1, -1, TOUCH_READ_PERIOD_MS);
  }

  void printTouchPoints() {
    if (!touch)
      return;

    std::vector<TouchPoint> points;
    touch->getPoints(points);

    std::vector<TouchButton> buttons;
    touch->getButtons(buttons);
    for (size_t i = 0; i < buttons.size(); i++) {
      Serial.printf("Touch button(%d): %d\n", i, buttons[i].second);
    }
  }

  // Get the first active touch point (for LVGL)
  bool getFirstTouch(uint16_t *x, uint16_t *y) {
    if (!touch)
      return false;

    std::vector<TouchPoint> points;
    touch->getPoints(points);

    if (points.empty())
      return false;

    *x = points[0].x;
    *y = points[0].y;
    return true;
  }

private:
  /* ===== Internal Touch Setup ===== */
  void setupTouch() {
#if TOUCH_ENABLE_CREATE_WITH_CONFIG
    touch = createTouchWithConfig();
#else
    touch = createTouchWithoutConfig();
#endif

#if !TOUCH_ENABLE_CREATE_WITH_CONFIG
    auto bus_i2c = static_cast<BusI2C *>(touch->getBus());
    bus_i2c->configI2C_FreqHz(TOUCH_I2C_FREQ_HZ);
    bus_i2c->configI2C_PullupEnable(TOUCH_SDA_PULLUP, TOUCH_SCL_PULLUP);
    touch->configResetActiveLevel(TOUCH_RST_ACTIVE_LEVEL);
#endif

    assert(touch->begin());

#if TOUCH_ENABLE_INTERRUPT_CALLBACK
    if (touch->isInterruptEnabled()) {
      touch->attachInterruptCallback([](void *) -> bool {
        esp_rom_printf("Touch interrupt callback\n");
        return false;
      });
    }
#endif
  }

  Touch *createTouchWithoutConfig() {
    BusI2C *bus =
        new BusI2C(TOUCH_SCL, TOUCH_SDA,
                   (BusI2C::ControlPanelFullConfig)
                       ESP_PANEL_TOUCH_I2C_CONTROL_PANEL_CONFIG(TOUCH_NAME));
    return new EXAMPLE_TOUCH_CLASS(TOUCH_NAME, bus, TOUCH_WIDTH, TOUCH_HEIGHT,
                                   TOUCH_RST_IO, TOUCH_INT_IO);
  }

  Touch *createTouchWithConfig() {
    BusI2C::Config bus_cfg = {
        .host = BusI2C::HostPartialConfig{.sda_io_num = TOUCH_SDA,
                                          .scl_io_num = TOUCH_SCL,
                                          .sda_pullup_en = TOUCH_SDA_PULLUP,
                                          .scl_pullup_en = TOUCH_SCL_PULLUP,
                                          .clk_speed = TOUCH_I2C_FREQ_HZ},
        .control_panel = (BusI2C::ControlPanelFullConfig)
            ESP_PANEL_TOUCH_I2C_CONTROL_PANEL_CONFIG(TOUCH_NAME)};
    Touch::Config touch_cfg = {.device = Touch::DevicePartialConfig{
                                   .x_max = TOUCH_WIDTH,
                                   .y_max = TOUCH_HEIGHT,
                                   .rst_gpio_num = TOUCH_RST_IO,
                                   .int_gpio_num = TOUCH_INT_IO,
                                   .levels_reset = TOUCH_RST_ACTIVE_LEVEL}};
    return new EXAMPLE_TOUCH_CLASS(TOUCH_NAME, bus_cfg, touch_cfg);
  }
};
