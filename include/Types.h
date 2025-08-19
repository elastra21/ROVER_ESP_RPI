#pragma once
#include <Arduino.h>

enum class MotorId : uint8_t { LF=0, LR=1, RF=2, RR=3 };

struct MovementCmd {
  // Velocidad % por lado del tanque (oruga): -100..100
  int16_t leftPercent  = 0;
  int16_t rightPercent = 0;
  // (Futuro) flags, modos, freno, etc.
};

struct CameraCmd {
  int16_t pan = 0;   // -100..100
  int16_t tilt = 0;  // -100..100
  bool    valid = false;
};
