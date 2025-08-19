#pragma once
#include <Arduino.h>

// ===== LoRa (SX1262) – Pines del Heltec Wireless Stick Lite V3 =====
// Ajusta si tu revisión difiere.
static constexpr uint8_t LORA_NSS   = 8;   // CS
static constexpr uint8_t LORA_DIO1  = 14;  // IRQ
static constexpr uint8_t LORA_RST   = 12;  // RESET
static constexpr uint8_t LORA_BUSY  = 13;  // BUSY

// Región (ajusta a tu país):
//  - Malasia: AS923 → 923.2 MHz
//  - México: US915 → p.ej. 915.0 MHz (P2P)
static constexpr float   LORA_FREQ_MHZ  = 923.2f;   // Cambia si no estás en AS923
static constexpr float   LORA_BW_KHZ    = 125.0f;
static constexpr uint8_t LORA_SF        = 9;
static constexpr uint8_t LORA_CR        = 7;        // 4/7
static constexpr uint8_t LORA_PWR_DBM   = 17;       // respeta normativa local
static constexpr uint8_t LORA_PREAMBLE  = 8;
static constexpr uint8_t LORA_SYNC_WORD = 0x12;

// ===== PWM (LEDC) =====
static constexpr uint32_t PWM_FREQ_HZ   = 20000; // 20 kHz silencioso
static constexpr uint8_t  PWM_BITS      = 10;    // 0..1023

// ===== Pines Motores (ejemplo) =====
// 4 motores: LF, LR (lado izquierdo); RF, RR (lado derecho)
// Usa dos drivers duales (TB6612FNG o similar) → 4 canales total.
// *** AJUSTA estos pines a TU cableado real ***
struct MotorPins {
  uint8_t pwm;
  uint8_t in1;
  uint8_t in2;
  int8_t  stby;   // -1 si no aplica TB6612 STBY
  uint8_t ledcCh; // canal LEDC
};

// Canales LEDC recomendados (0..7)
static constexpr MotorPins MOTOR_LF { /*pwm*/5,  /*in1*/6,  /*in2*/7,   /*stby*/4,  /*ch*/0 };
static constexpr MotorPins MOTOR_LR { /*pwm*/15, /*in1*/16, /*in2*/17,  /*stby*/4,  /*ch*/1 };
static constexpr MotorPins MOTOR_RF { /*pwm*/9,  /*in1*/10, /*in2*/11,  /*stby*/-1, /*ch*/2 };
static constexpr MotorPins MOTOR_RR { /*pwm*/18, /*in1*/3,  /*in2*/4,   /*stby*/-1, /*ch*/3 };

// Failsafe: detener si no llegan comandos en este tiempo
static constexpr uint32_t FAILSAFE_MS = 800;

// (Futuro) Gimbal pan/tilt
static constexpr bool USE_GIMBAL = false;
