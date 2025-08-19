#include <Arduino.h>
#include "Config.h"
#include "Types.h"
#include "LoRaLink.h"
#include "CommandParser.h"
#include "TrackRover.h"
#include "Gimbal.h"

LoRaLink    lora;
TrackRover  rover;
Gimbal      gimbal;

static uint32_t lastCmdMs = 0;

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("\n=== Rover Oruga – Heltec V3 (ESP32-S3 + SX1262) ===");

  rover.begin();

  if (!lora.begin()) {
    Serial.println("ERROR: LoRa init falló. Verifica pines/antena/frecuencia.");
    // Seguir corriendo permite debug por Serial
  }

  lastCmdMs = millis();
}

void loop() {
  MovementCmd m;
  CameraCmd   c;

  if (lora.poll(m, c)) {
    // Post-procesado / filtros
    CommandParser::applyPostFilters(m);

    // Aplica al rover y gimbal (si procede)
    rover.apply(m);
    gimbal.apply(c);

    lastCmdMs = millis();
  }

  // Failsafe: si no llegan comandos por un rato, apagar motores
  if (millis() - lastCmdMs > FAILSAFE_MS) {
    rover.stopAll();
  }

  // (Opcional) añade telemetría por Serial o LoRa TX si quieres ACK
  // delay(1); // cooperar con el scheduler
}
