#include "Motor.h"

void Motor::begin() {
  pinMode(pins_.in1, OUTPUT);
  pinMode(pins_.in2, OUTPUT);
  if (pins_.stby >= 0) { pinMode(pins_.stby, OUTPUT); digitalWrite(pins_.stby, HIGH); }

  ledcSetup(pins_.ledcCh, PWM_FREQ_HZ, PWM_BITS);
  ledcAttachPin(pins_.pwm, pins_.ledcCh);

  stop();
}

void Motor::setSpeed(int16_t speedPercent) {
  speedPercent = constrain(speedPercent, -100, 100);
  if (invert_) speedPercent = -speedPercent;

  if (speedPercent == 0) {
    // Coast
    digitalWrite(pins_.in1, LOW);
    digitalWrite(pins_.in2, LOW);
    writePWM(0);
    return;
  }

  bool fwd = (speedPercent > 0);
  digitalWrite(pins_.in1, fwd ? HIGH : LOW);
  digitalWrite(pins_.in2, fwd ? LOW  : HIGH);

  uint16_t duty = map(abs(speedPercent), 0, 100, 0, (1<<PWM_BITS)-1);
  writePWM(duty);
}

void Motor::stop() {
  digitalWrite(pins_.in1, LOW);
  digitalWrite(pins_.in2, LOW);
  writePWM(0);
}
