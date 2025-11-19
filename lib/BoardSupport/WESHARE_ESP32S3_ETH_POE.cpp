#include "WESHARE_ESP32S3_ETH_POE.hpp"
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

static Adafruit_NeoPixel strip(1, BOARD::cfg.rgb_led, NEO_GRB + NEO_KHZ800);

void led_init_heartbeat() {
  strip.begin();
  strip.clear();
  strip.show();
}

void led_show_color(uint8_t r, uint8_t g, uint8_t b) {
  strip.setBrightness(10);
  strip.setPixelColor(0, strip.Color(r, g, b));
  strip.show();
}

void led_update_heartbeat() {

  static bool onoff = false;
  onoff = !onoff;
  onoff ? led_show_color(0, 255, 0) : led_show_color(0, 0, 0);
  LOG_DEBUG(SYS_TAG, "Heartbeat LED " << (onoff ? "ON" : "OFF"));
}

void init_board() {
  Serial.begin(115200);
  delay(1000);
  LOG_INFO(SYS_TAG,"init board\r\n");
}
