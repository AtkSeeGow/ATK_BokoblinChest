#include "LightController.h"

LightController::LightController(uint8_t minimumBrightness,
                                 uint8_t maximumBrightness,
                                 unsigned long updateIntervalMs,
                                 uint16_t maximumCurrentMilliamps)
    : minimumBrightness_(minimumBrightness),
      maximumBrightness_(maximumBrightness),
      updateIntervalMs_(updateIntervalMs),
      maximumCurrentMilliamps_(maximumCurrentMilliamps) {}

void LightController::begin() {
  FastLED.addLeds<WS2812B, kDataPin, GRB>(leds_, kLedCount);
  FastLED.setCorrection(TypicalLEDStrip);
  FastLED.setMaxPowerInVoltsAndMilliamps(5, maximumCurrentMilliamps_);
  showStandby();
}

void LightController::update() {
  if (!isAnimating_) {
    return;
  }

  const unsigned long now = millis();

  if (now - lastUpdateMs_ < updateIntervalMs_) {
    return;
  }

  lastUpdateMs_ = now;
  renderFrame();
}

void LightController::startAnimation() {
  if (isAnimating_) {
    return;
  }

  isAnimating_ = true;
  lastUpdateMs_ = millis();
  renderFrame();
}

void LightController::showStandby() {
  isAnimating_ = false;
  fill_rainbow(leds_, kLedCount, rainbowHue_, 48);
  FastLED.setBrightness(minimumBrightness_);
  FastLED.show();
}

void LightController::renderFrame() {
  fill_rainbow(leds_, kLedCount, rainbowHue_, 48);

  const uint8_t breathAmount = sin8(breathPhase_);
  const uint8_t brightness =
      minimumBrightness_ +
      scale8(breathAmount, maximumBrightness_ - minimumBrightness_);

  FastLED.setBrightness(brightness);
  FastLED.show();

  ++rainbowHue_;
  breathPhase_ += 2;
}
