#pragma once
#include <Arduino.h>
#include "Motor.h"
#include "Types.h"

class TrackRover {
public:
  // Permite invertir un lado si el cableado quedó cruzado
  TrackRover();

  void begin();
  void apply(const MovementCmd& cmd);
  void stopAll();

private:
  // 4 motores: izquierda (LF/LR), derecha (RF/RR)
  Motor mLF_;
  Motor mLR_;
  Motor mRF_;
  Motor mRR_;

  // Helper: aplica % a los dos motores de un lado
  void setLeft(int16_t percent);
  void setRight(int16_t percent);
};
