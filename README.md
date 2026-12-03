# Lab5-Deteccion-Umbral-sEMG
# Laboratorio N.° 5: Detección de activación por umbral con histéresis
**Curso:** Instrumentación Biomédica I — UNMSM (FIEE)

## Contenido del repositorio
* `semg.h`: Envolvente sEMG de 30 720 muestras (8 bits, 0–3,3 V) reproducida a Fs = 204,8 Hz (150 s: reposo, cierre de mano y extensión del índice).
* `sketch.ino`: Código para ESP32 (`GPIO25`) con cálculo estadístico de niveles y determinación de `V_REF = 0,534 V`.
* `generador_biosenal.ino`: Emulación en Arduino Uno (`PROGMEM` + Fast PWM a 62,5 kHz en Pin 9) para simulación en Proteus.
* `Lab5_Proteus.pdsprj`: Esquemático analógico con filtro RC (`10 kΩ / 100 nF`), seguidor `TL084`, comparador sin histéresis y disparador de Schmitt (`R1 = 20 kΩ`, `RF = 1 MΩ`, `V_TH+ = 0,691 V`, `V_TH- = 0,391 V`).
