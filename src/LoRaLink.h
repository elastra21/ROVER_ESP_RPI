#pragma once
#include <Arduino.h>
#include <RadioLib.h>
#include "Config.h"
#include "Types.h"

class LoRaLink {
public:
  LoRaLink();
  bool begin();
  // Devuelve true si recibió comando válido
  bool poll(MovementCmd& move, CameraCmd& cam);

private:
  SX1262 radio;
  bool parseLine(const String& line, MovementCmd& m, CameraCmd& c);
};
