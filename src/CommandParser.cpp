#include "CommandParser.h"

void CommandParser::applyPostFilters(MovementCmd& m) {
  // Deadband pequeño para evitar zumbidos al 0
  auto db = [](int16_t& v){
    if (abs(v) < 3) v = 0;
  };
  db(m.leftPercent);
  db(m.rightPercent);

  // (Ejemplo) limitador suave
  m.leftPercent  = constrain(m.leftPercent,  -100, 100);
  m.rightPercent = constrain(m.rightPercent, -100, 100);
}
