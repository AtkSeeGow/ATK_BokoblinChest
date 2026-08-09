#include "ChestController.h"

ChestController::ChestController(ChestSwitch& chestSwitch,
                                 SoundPlayer& soundPlayer,
                                 LightController& lights,
                                 PowerManager& powerManager,
                                 Logger& logger)
    : chestSwitch_(chestSwitch),
      soundPlayer_(soundPlayer),
      lights_(lights),
      powerManager_(powerManager),
      logger_(logger) {}

void ChestController::begin() {
  logger_.info(F("Initializing DFPlayer Mini..."));
  isReady_ = soundPlayer_.begin();
  chestSwitch_.begin();

  if (!isReady_) {
    logger_.info(F("DFPlayer initialization failed."));
    logger_.info(F("Check power, common GND, RX/TX wiring, and microSD."));
    lights_.showStandby();
    return;
  }

  logger_.initialChestState(chestSwitch_.isOpen());

  if (chestSwitch_.isOpen()) {
    lights_.startAnimation();
  } else {
    lights_.showStandby();
  }

  soundPlayer_.sleep();
}

void ChestController::update() {
  if (!isReady_) {
    chestSwitch_.update();

    if (chestSwitch_.isDebouncing()) {
      return;
    }

    logger_.flush();
    powerManager_.sleepUntilReedSwitchChanges(chestSwitch_.stableState());
    return;
  }

  switch (chestSwitch_.update()) {
    case ChestSwitch::Event::kOpened:
      lights_.startAnimation();
      soundPlayer_.playRandomOpeningSound();
      break;

    case ChestSwitch::Event::kClosed:
      lights_.showStandby();
      soundPlayer_.sleep();
      logger_.info(F("Chest closed."));
      break;

    case ChestSwitch::Event::kNone:
      break;
  }

  soundPlayer_.update();

  if (!chestSwitch_.isOpen() && !chestSwitch_.isDebouncing()) {
    logger_.flush();
    powerManager_.sleepUntilReedSwitchChanges(chestSwitch_.stableState());
  }
}
