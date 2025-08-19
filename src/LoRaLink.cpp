#include "LoRaLink.h"

// Mapea pines del SX1262 → RadioLib Module
LoRaLink::LoRaLink()
: radio(new Module(LORA_NSS, LORA_DIO1, LORA_RST, LORA_BUSY)) {}

bool LoRaLink::begin() {
  int st = radio.begin(LORA_FREQ_MHZ, LORA_BW_KHZ, LORA_SF, LORA_CR,
                       LORA_SYNC_WORD, LORA_PWR_DBM, LORA_PREAMBLE);
  if (st != RADIOLIB_ERR_NONE) {
    Serial.print("[LoRa] begin failed: "); Serial.println(st);
    return false;
  }
  radio.setDio2AsRfSwitch(true);
  radio.setCRC(true);
  Serial.println("[LoRa] OK");
  return true;
}

bool LoRaLink::parseLine(const String& s, MovementCmd& m, CameraCmd& c) {
  // Protocolo simple ASCII:
  //   M:<L>;<R>        → movimiento oruga (-100..100 por lado)
  //   C:<PAN>;<TILT>   → gimbal (opcional)
  // Permite CR/LF y espacios.
  String line = s;
  line.trim();
  if (line.length() < 3) return false;

  if (line.startsWith("M:")) {
    int c1 = line.indexOf(':');
    int c2 = line.indexOf(';', c1+1);
    if (c1 < 0 || c2 < 0) return false;
    m.leftPercent  = constrain(line.substring(c1+1, c2).toInt(),  -100, 100);
    m.rightPercent = constrain(line.substring(c2+1).toInt(),      -100, 100);
    return true;
  }
  if (line.startsWith("C:")) {
    int c1 = line.indexOf(':');
    int c2 = line.indexOf(';', c1+1);
    if (c1 < 0 || c2 < 0) return false;
    c.pan  = constrain(line.substring(c1+1, c2).toInt(),  -100, 100);
    c.tilt = constrain(line.substring(c2+1).toInt(),      -100, 100);
    c.valid = true;
    return true;
  }
  return false;
}

bool LoRaLink::poll(MovementCmd& move, CameraCmd& cam) {
  String msg;
  int st = radio.receive(msg);
  if (st == RADIOLIB_ERR_NONE) {
    Serial.print("[LoRa RX] "); Serial.println(msg);
    MovementCmd tmpMove;
    CameraCmd   tmpCam;
    if (parseLine(msg, tmpMove, tmpCam)) {
      if (tmpCam.valid) cam = tmpCam;
      move = tmpMove; // si sólo llega C:, tmpMove queda en 0/0 (no movimiento)
      return true;
    } else {
      Serial.println("[LoRa] comando inválido");
    }
  }
  return false;
}
