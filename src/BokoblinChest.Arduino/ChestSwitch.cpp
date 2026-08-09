#include "ChestSwitch.h"

ChestSwitch::ChestSwitch(uint8_t pin,
                         unsigned long debounceMs,
                         uint8_t openState)
    : pin_(pin), debounceMs_(debounceMs), openState_(openState) {}

void ChestSwitch::begin() {
  pinMode(pin_, INPUT_PULLUP);

  lastRawState_ = digitalRead(pin_);
  stableState_ = lastRawState_;
  lastChangeMs_ = millis();
}

ChestSwitch::Event ChestSwitch::update() {
  const uint8_t rawState = digitalRead(pin_);
  const unsigned long now = millis();

  if (rawState != lastRawState_) {
    lastRawState_ = rawState;
    lastChangeMs_ = now;
  }

  if (rawState == stableState_ || now - lastChangeMs_ < debounceMs_) {
    return Event::kNone;
  }

  stableState_ = rawState;
  return isOpen() ? Event::kOpened : Event::kClosed;
}

bool ChestSwitch::isOpen() const {
  return stableState_ == openState_;
}

bool ChestSwitch::isDebouncing() const {
  return lastRawState_ != stableState_;
}

uint8_t ChestSwitch::stableState() const {
  return stableState_;
}
