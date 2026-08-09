#include "Logger.h"

Logger::Logger(Stream& output) : output_(output) {}

void Logger::info(const __FlashStringHelper* message) {
  printTimestamp();
  output_.println(message);
}

void Logger::playingTrack(uint8_t track) {
  printTimestamp();
  output_.print(F("Chest opened. Playing "));
  printTrackPath(track);
}

void Logger::dfPlayerEvent(uint8_t eventType, int eventValue) {
  printTimestamp();
  output_.print(F("DFPlayer event: type="));
  output_.print(eventType);
  output_.print(F(", value="));
  output_.println(eventValue);
}

void Logger::initialChestState(bool isOpen) {
  printTimestamp();
  output_.print(F("Ready. Initial chest state: "));
  output_.println(isOpen ? F("open") : F("closed"));
}

void Logger::flush() {
  output_.flush();
}

void Logger::printTimestamp() {
  output_.print('[');
  output_.print(millis());
  output_.print(F(" ms] "));
}

void Logger::printTrackPath(uint8_t track) {
  output_.print(F("/mp3/"));

  if (track < 10) {
    output_.print(F("000"));
  } else if (track < 100) {
    output_.print(F("00"));
  } else if (track < 1000) {
    output_.print(F("0"));
  }

  output_.print(track);
  output_.println(F(".mp3"));
}
