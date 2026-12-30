// Test 3 : comparaison de tous les capteurs dans la même lumière.
//
// Dans le moniteur série (115200 bauds, fin de ligne "Nouvelle ligne"),
// taper le nom de la condition, par exemple : lampe_30cm
// L'ESP32 mesure pendant 4 secondes puis affiche des lignes CSV
// à copier dans resultats/mesures.csv.

#include <math.h>

const int NB_LDR = 4;
const int BROCHES_LDR[NB_LDR] = {34, 35, 32, 33};
const int BROCHE_DO = 27;

// À modifier si les résistances fixes sont remplacées.
const float R_FIXE_OHM = 10000.0;

const float VCC_MV = 3300.0;
const float MIN_FIABLE_MV = 150.0;   // limites de l'ADC de l'ESP32
const float MAX_FIABLE_MV = 3100.0;

const int NB_MESURES = 200;
const int INTERVALLE_MS = 20;

void mesurer(const String &condition) {
  double somme[NB_LDR] = {0};
  double sommeCarres[NB_LDR] = {0};
  uint32_t mini[NB_LDR];
  uint32_t maxi[NB_LDR] = {0};
  for (int i = 0; i < NB_LDR; i++) mini[i] = UINT32_MAX;
  int nbHaut = 0;

  Serial.println("# Mesure en cours, ne pas bouger...");
  for (int n = 0; n < NB_MESURES; n++) {
    for (int i = 0; i < NB_LDR; i++) {
      uint32_t mv = analogReadMilliVolts(BROCHES_LDR[i]);
      somme[i] += mv;
      sommeCarres[i] += (double)mv * mv;
      if (mv < mini[i]) mini[i] = mv;
      if (mv > maxi[i]) maxi[i] = mv;
    }
    nbHaut += digitalRead(BROCHE_DO);
    delay(INTERVALLE_MS);
  }

  for (int i = 0; i < NB_LDR; i++) {
    double moyenne = somme[i] / NB_MESURES;
    double ecartType =
        sqrt(fmax(0.0, sommeCarres[i] / NB_MESURES - moyenne * moyenne));

    const char *remarque = "ok";
    if (moyenne >= MAX_FIABLE_MV) remarque = "SATURE";
    if (moyenne <= MIN_FIABLE_MV) remarque = "TROP_SOMBRE";

    // Résistance de la LDR, seulement si la tension est dans la plage fiable.
    char resistance[16] = "";
    if (strcmp(remarque, "ok") == 0) {
      snprintf(resistance, sizeof(resistance), "%.0f",
               R_FIXE_OHM * (VCC_MV - moyenne) / moyenne);
    }

    Serial.printf("%s;LDR%d;mV;%.0f;%.1f;%lu;%lu;%s;%s\n", condition.c_str(),
                  i + 1, moyenne, ecartType, (unsigned long)mini[i],
                  (unsigned long)maxi[i], resistance, remarque);
  }

  // Pour le module : pourcentage du temps où DO est à 1.
  bool stable = (nbHaut == 0 || nbHaut == NB_MESURES);
  Serial.printf("%s;MODULE;%%_DO_a_1;%.0f;;;;;%s\n", condition.c_str(),
                100.0 * nbHaut / NB_MESURES, stable ? "ok" : "INSTABLE");
  Serial.println("# Terminé. Taper la condition suivante.");
}

void setup() {
  Serial.begin(115200);
  Serial.setTimeout(200);
  analogSetAttenuation(ADC_11db);
  pinMode(BROCHE_DO, INPUT);
  delay(500);
  Serial.println("# Taper le nom de la condition puis Entrée.");
  Serial.println(
      "condition;capteur;unite;moyenne;ecart_type;min;max;resistance_ohm;remarque");
}

void loop() {
  if (Serial.available()) {
    String condition = Serial.readStringUntil('\n');
    condition.trim();
    condition.replace(";", "_");
    if (condition.length() > 0) mesurer(condition);
  }
}
