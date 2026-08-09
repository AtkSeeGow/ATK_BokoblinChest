#pragma once

#include <Arduino.h>
#include <DFRobotDFPlayerMini.h>
#include <SoftwareSerial.h>

#include "Logger.h"

class SoundPlayer {
 public:
  SoundPlayer(uint8_t receivePin,
              uint8_t transmitPin,
              uint8_t volume,
              uint8_t trackCount,
              Logger& logger);

  bool begin();
  void playRandomOpeningSound();
  void update();
  void sleep();
  void wake();

 private:
  SoftwareSerial serial_;
  DFRobotDFPlayerMini player_;
  const uint8_t volume_;
  const uint8_t trackCount_;
  Logger& logger_;
  uint8_t lastPlayedTrack_ = 0;
  bool isSleeping_ = false;

  uint8_t chooseRandomTrack();
};
