#include <Arduino.h>
#include <avr/pgmspace.h>
#include "semg.h"  // Con 'PROGMEM' agregado en SEMG[]

// En el Lab 5 la señal va 10x más lento que en el Lab 4 (204.8 Hz -> 150 s en total).
// Si quieres que la simulación en Proteus avance 5 veces más rápido, cambia el 1 por 5.
const uint8_t VELOCIDAD_SIM = 10;

// Período de muestreo: 1,000,000 us / 204.8 Hz = 4883 us
const uint32_t TS_US = 4883UL / VELOCIDAD_SIM;

uint32_t indiceMuestra = 0;
uint32_t ultimoTiempoUs = 0;

void setup() {
  // Configurar Pin 9 (OC1A) como salida PWM de 8 bits a 62.5 kHz (Timer 1, sin prescaler)
  pinMode(9, OUTPUT);
  TCCR1A = _BV(COM1A1) | _BV(WGM10);
  TCCR1B = _BV(WGM12)  | _BV(CS10);
  OCR1A = 0;

  ultimoTiempoUs = micros();
}

void loop() {
  uint32_t ahoraUs = micros();

  if ((uint32_t)(ahoraUs - ultimoTiempoUs) >= TS_US) {
    ultimoTiempoUs += TS_US;

    // Leer muestra desde Flash (0 - 255)
    uint8_t valor = pgm_read_byte(&SEMG[indiceMuestra]);

    // Escalar de 5.0 V a 3.3 V: 255 * (3.3 / 5.0) = 168
    OCR1A = (uint8_t)(((uint16_t)valor * 168U) / 255U);

    indiceMuestra++;
    if (indiceMuestra >= N_SEMG) {
      indiceMuestra = 0;
    }
  }
}