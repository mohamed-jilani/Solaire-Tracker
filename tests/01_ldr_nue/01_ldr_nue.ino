// Test 1 : les 4 photorésistances (LDR) nues.
//
// Montage de chaque LDR : 3V3 --- LDR --- (point de mesure) --- 10 kΩ --- GND
// Plus il y a de lumière, plus la tension mesurée monte.
//
// Moniteur série ou traceur série : 115200 bauds.

const int NB_LDR = 4;
const int BROCHES_LDR[NB_LDR] = {34, 35, 32, 33};  // ADC1

void setup() {
  Serial.begin(115200);
  analogSetAttenuation(ADC_11db);  // plage mesurable : environ 150 à 3100 mV
}

void loop() {
  for (int i = 0; i < NB_LDR; i++) {
    // Moyenne de 16 lectures pour réduire le bruit de l'ADC.
    uint32_t somme = 0;
    for (int k = 0; k < 16; k++) {
      somme += analogReadMilliVolts(BROCHES_LDR[i]);
    }
    Serial.printf("LDR%d_mV:%lu%s", i + 1, (unsigned long)(somme / 16),
                  i < NB_LDR - 1 ? "," : "\n");
  }
  delay(100);
}
