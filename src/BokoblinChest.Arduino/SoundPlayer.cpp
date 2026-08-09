#include "SoundPlayer.h"

SoundPlayer::SoundPlayer(uint8_t receivePin,
                         uint8_t transmitPin,
                         uint8_t volume,
                         uint8_t trackCount,
                         Logger& logger)
    : serial_(receivePin, transmitPin),
      volume_(volume),
      trackCount_(trackCount),
      logger_(logger) {}

bool SoundPlayer::begin() {
  // Allow DFPlayer and the microSD card to become ready after power-up.
  delay(1000);
  serial_.begin(9600);

  // Include electrical noise and startup timing in the random sequence.
  randomSeed((static_cast<unsigned long>(analogRead(A0)) << 16) ^ micros());

  // isACK=true enables acknowledgements; doReset=true resets DFPlayer.
  if (!player_.begin(serial_, true, true)) {
    return false;
  }

  player_.outputDevice(DFPLAYER_DEVICE_SD);
  player_.EQ(DFPLAYER_EQ_NORMAL);
  player_.volume(volume_);

  delay(200);
  return true;
}

void SoundPlayer::playRandomOpeningSound() {
  if (trackCount_ == 0) {
    logger_.info(F("No audio tracks are configured."));
    return;
  }

  wake();

  const uint8_t track = chooseRandomTrack();
  logger_.playingTrack(track);
  player_.playMp3Folder(track);
}

void SoundPlayer::update() {
  if (!player_.available()) {
    return;
  }

  const uint8_t eventType = player_.readType();
  const int eventValue = player_.read();
  logger_.dfPlayerEvent(eventType, eventValue);

  if (eventType == DFPlayerPlayFinished) {
    sleep();
  }
}

void SoundPlayer::sleep() {
  if (isSleeping_) {
    return;
  }

  player_.stop();
  player_.outputDevice(DFPLAYER_DEVICE_SLEEP);
  isSleeping_ = true;
}

void SoundPlayer::wake() {
  if (!isSleeping_) {
    return;
  }

  player_.outputDevice(DFPLAYER_DEVICE_SD);
  player_.volume(volume_);
  isSleeping_ = false;
}

uint8_t SoundPlayer::chooseRandomTrack() {
  uint8_t track;

  do {
    track = static_cast<uint8_t>(random(1, trackCount_ + 1));
  } while (trackCount_ > 1 && track == lastPlayedTrack_);

  lastPlayedTrack_ = track;
  return track;
}
