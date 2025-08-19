#pragma once
#include <Arduino.h>
#include "Types.h"
#include "Config.h"

class Gimbal {
public:
  void begin() {
    // TODO: implementar con ESP32Servo u otra lib
  }
  void apply(const CameraCmd& cmd) {
    if (!USE_GIMBAL || !cmd.valid) return;
    // TODO: mapear pan/tilt -100..100 → microsegundos servo
  }
};
