#pragma once
#include <Arduino.h>
#include "Config.h"


class Motor {
public:
  Motor(const MotorPins& pins, bool invert = false)
  : pins_(pins), invert_(invert) {}

  void begin();
  // speedPercent: -100..100
  void setSpeed(int16_t speedPercent);
  void stop(); // coast

private:
  MotorPins pins_;
  bool invert_;
  inline void writePWM(uint16_t duty) {
    if (duty > ((1u<<PWM_BITS)-1)) duty = (1u<<PWM_BITS)-1;
    ledcWrite(pins_.ledcCh, duty);
  }
};
