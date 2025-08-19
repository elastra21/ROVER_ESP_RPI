#pragma once
#include <Arduino.h>
#include "Types.h"

namespace CommandParser {
  // Hooks para validar/filtrar comandos, deadbands, escalados, etc.
  void applyPostFilters(MovementCmd& m);
}
