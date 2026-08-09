#pragma once

#include "ChestSwitch.h"
#include "LightController.h"
#include "Logger.h"
#include "PowerManager.h"
#include "SoundPlayer.h"

class ChestController {
 public:
  ChestController(ChestSwitch& chestSwitch,
                  SoundPlayer& soundPlayer,
                  LightController& lights,
                  PowerManager& powerManager,
                  Logger& logger);

  void begin();
  void update();

 private:
  ChestSwitch& chestSwitch_;
  SoundPlayer& soundPlayer_;
  LightController& lights_;
  PowerManager& powerManager_;
  Logger& logger_;
  bool isReady_ = false;
};
