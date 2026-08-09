#pragma once

#include <Arduino.h>
#include <FastLED.h>

class LightController {
 public:
  LightController(uint8_t minimumBrightness,
                  uint8_t maximumBrightness,
                  unsigned long updateIntervalMs,
                  uint16_t maximumCurrentMilliamps);

  void begin();
  void update();
  void startAnimation();
  void showStandby();

 private:
  static constexpr uint8_t kDataPin = A3;
  static constexpr uint8_t kLedCount = 4;

  CRGB leds_[kLedCount];
  const uint8_t minimumBrightness_;
  const uint8_t maximumBrightness_;
  const unsigned long updateIntervalMs_;
  const uint16_t maximumCurrentMilliamps_;
  uint8_t rainbowHue_ = 0;
  uint8_t breathPhase_ = 0;
  unsigned long lastUpdateMs_ = 0;
  bool isAnimating_ = false;

  void renderFrame();
};
