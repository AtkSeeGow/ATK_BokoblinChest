#pragma once

#include <Arduino.h>

class ChestSwitch {
 public:
  enum class Event : uint8_t {
    kNone,
    kOpened,
    kClosed,
  };

  ChestSwitch(uint8_t pin,
              unsigned long debounceMs,
              uint8_t openState = HIGH);

  void begin();
  Event update();
  bool isOpen() const;
  bool isDebouncing() const;
  uint8_t stableState() const;

 private:
  const uint8_t pin_;
  const unsigned long debounceMs_;
  const uint8_t openState_;
  uint8_t lastRawState_ = HIGH;
  uint8_t stableState_ = HIGH;
  unsigned long lastChangeMs_ = 0;
};
