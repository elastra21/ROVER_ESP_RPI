#include "TrackRover.h"
#include "Config.h"

TrackRover::TrackRover()
: mLF_(MOTOR_LF, /*invert=*/false)
, mLR_(MOTOR_LR, /*invert=*/false)
, mRF_(MOTOR_RF, /*invert=*/true ) // ejemplo: invierte lado derecho si giran al revés
, mRR_(MOTOR_RR, /*invert=*/true ) {}

void TrackRover::begin() {
  mLF_.begin();
  mLR_.begin();
  mRF_.begin();
  mRR_.begin();
  stopAll();
}

void TrackRover::setLeft(int16_t percent) {
  mLF_.setSpeed(percent);
  mLR_.setSpeed(percent);
}
void TrackRover::setRight(int16_t percent) {
  mRF_.setSpeed(percent);
  mRR_.setSpeed(percent);
}

void TrackRover::apply(const MovementCmd& cmd) {
  setLeft(cmd.leftPercent);
  setRight(cmd.rightPercent);
}

void TrackRover::stopAll() {
  mLF_.stop();
  mLR_.stop();
  mRF_.stop();
  mRR_.stop();
}
