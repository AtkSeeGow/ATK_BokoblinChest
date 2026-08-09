#pragma once

#include <Arduino.h>

class Logger {
 public:
  explicit Logger(Stream& output);

  void info(const __FlashStringHelper* message);
  void playingTrack(uint8_t track);
  void dfPlayerEvent(uint8_t eventType, int eventValue);
  void initialChestState(bool isOpen);
  void flush();

 private:
  Stream& output_;

  void printTimestamp();
  void printTrackPath(uint8_t track);
};
