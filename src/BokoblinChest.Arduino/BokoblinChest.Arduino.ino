#include "ChestController.h"
#include "ChestSwitch.h"
#include "LightController.h"
#include "Logger.h"
#include "PowerManager.h"
#include "SoundPlayer.h"

namespace {
constexpr uint8_t kDfPlayerRxPin = 8;   // Arduino D8 <- DFPlayer TX
constexpr uint8_t kDfPlayerTxPin = 9;   // Arduino D9 -> DFPlayer RX (via 1k resistor)
constexpr uint8_t kReedSwitchPin = 14;  // ATmega32U4 PB3/PCINT3 -> reed switch
constexpr uint8_t kVolume = 25;         // DFPlayer range: 0-30
constexpr uint8_t kTrackCount = 7;      // /mp3/0001.mp3 through 0007.mp3
constexpr uint8_t kMinimumBrightness = 200;
constexpr uint8_t kMaximumBrightness = 200;
constexpr uint16_t kMaximumLedCurrentMilliamps = 240;
constexpr unsigned long kDebounceMs = 50;
constexpr unsigned long kLedUpdateIntervalMs = 20;

Logger logger(Serial);
SoundPlayer soundPlayer(kDfPlayerRxPin, kDfPlayerTxPin, kVolume, kTrackCount, logger);
LightController lights(
    kMinimumBrightness,
    kMaximumBrightness,
    kLedUpdateIntervalMs,
    kMaximumLedCurrentMilliamps);
ChestSwitch chestSwitch(kReedSwitchPin, kDebounceMs);
PowerManager powerManager;
ChestController chestController(
    chestSwitch, soundPlayer, lights, powerManager, logger);
}  // namespace

void setup() {
  Serial.begin(9600);
  lights.begin();
  chestController.begin();
}

void loop() {
  chestController.update();
  lights.update();
}
