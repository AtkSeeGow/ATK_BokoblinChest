#pragma once

#include <Arduino.h>

class PowerManager {
 public:
  void sleepUntilReedSwitchChanges(uint8_t expectedState);
};
