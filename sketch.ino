#include <Arduino.h>
#include "semg.h"
const uint8_t PIN_DAC_SEMG = 25;

const float FS_LAB5 = FS_SEMG / 10.0f;
const uint8_t VELOCIDAD_PREVIEW = 5;

const uint32_t TS_US = (uint32_t)((1000000.0f / FS_LAB5) / VELOCIDAD_PREVIEW);
const uint8_t FACTOR_DIEZMADO = 4;

uint32_t indiceMuestra = 0;
uint32_t ultimoTiempoUs = 0;
uint8_t contadorPlot = 0;
float vRefCalculado = 0.0f;

void analizarTramo(uint32_t inicio, uint32_t fin, float &promedioV, float &medianaV) {
  uint64_t suma = 0;
  uint32_t hist[256] = {0};
  uint32_t n = fin - inicio;

  for (uint32_t i = inicio; i < fin; i++) {
    uint8_t val = SEMG[i];
    suma += val;
    hist[val]++;
  }

  float promRaw = (float)suma / (float)n;
  promedioV = (promRaw * 3.3f) / 255.0f;

  uint32_t acumulado = 0;
  uint32_t mitad = n / 2;
  uint8_t medRaw = 0;
  for (uint16_t bin = 0; bin < 256; bin++) {
    acumulado += hist[bin];
    if (acumulado >= mitad) {
      medRaw = (uint8_t)bin;
      break;
    }
  }
  medianaV = (medRaw * 3.3f) / 255.0f;
}

void setup() {
  Serial.begin(115200);
  dacWrite(PIN_DAC_SEMG, 0);

  uint32_t nTramo = N_SEMG / 3;

  float vReposoProm = 0.0f, vReposoMed = 0.0f;
  analizarTramo(nTramo / 2, nTramo, vReposoProm, vReposoMed);

  float vExtProm = 0.0f, vExtMed = 0.0f;
  analizarTramo(2 * nTramo + (nTramo / 2), N_SEMG, vExtProm, vExtMed);

  float vRefProm = (vReposoProm + vExtProm) / 2.0f;
  float vRefMed  = (vReposoMed + vExtMed) / 2.0f;
  vRefCalculado = vRefProm;

  float porcentajePot = (vRefCalculado / 3.3f) * 100.0f;

  Serial.println("====================================================");
  Serial.println("      RESULTADOS ETAPA A - CALCULO DE V_REF         ");
  Serial.println("====================================================");
  Serial.print("1. Reposo (25-50 s)     -> Prom: ");
  Serial.print(vReposoProm, 3); Serial.print(" V | Mediana: ");
  Serial.print(vReposoMed, 3); Serial.println(" V  [Esp: 0.25-0.33 V]");

  Serial.print("2. Ext. Indice (125-150s)-> Prom: ");
  Serial.print(vExtProm, 3); Serial.print(" V | Mediana: ");
  Serial.print(vExtMed, 3); Serial.println(" V  [Esp: 0.75-0.85 V]");

  Serial.println("----------------------------------------------------");
  Serial.print("=> V_REF (Promedio): "); Serial.print(vRefProm, 3);
  Serial.println(" V  [Esperado: 0.50-0.58 V]");
  Serial.print("=> V_REF (Mediana) : "); Serial.print(vRefMed, 3); Serial.println(" V");
  Serial.print("=> Ajuste Potenciometro 10k: "); Serial.print(porcentajePot, 1);
  Serial.println(" % de 3.3V");
  Serial.println("====================================================");

  delay(4000);
  ultimoTiempoUs = micros();
}

void loop() {
  uint32_t ahoraUs = micros();

  if ((uint32_t)(ahoraUs - ultimoTiempoUs) >= TS_US) {
    ultimoTiempoUs += TS_US;

    uint8_t valor = SEMG[indiceMuestra];
    dacWrite(PIN_DAC_SEMG, valor);

    contadorPlot++;
    if (contadorPlot >= FACTOR_DIEZMADO) {
      contadorPlot = 0;
      float voltaje = (valor * 3.3f) / 255.0f;

      Serial.print(0.0, 1);
      Serial.print(",");
      Serial.print(voltaje, 3);
      Serial.print(",");
      Serial.print(vRefCalculado, 3);
      Serial.print(",");
      Serial.println(3.3, 1);
    }

    indiceMuestra++;
    if (indiceMuestra >= N_SEMG) {
      indiceMuestra = 0;
    }
  }
}
