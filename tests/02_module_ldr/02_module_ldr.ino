// Test 2 : module LDR à comparateur (VCC, GND, DO).
//
// La sortie DO ne donne que deux états. Le potentiomètre bleu règle le seuil.
// Alimenter le module en 3V3, pas en 5V : l'ESP32 ne supporte pas 5 V sur DO.
//
// Moniteur série : 115200 bauds.

const int BROCHE_DO = 27;

int dernierEtat = -1;
unsigned long nbChangements = 0;
unsigned long dernierAffichage = 0;

void setup() {
  Serial.begin(115200);
  pinMode(BROCHE_DO, INPUT);
}

void loop() {
  int etat = digitalRead(BROCHE_DO);
  if (dernierEtat != -1 && etat != dernierEtat) {
    nbChangements++;
  }
  dernierEtat = etat;

  // Beaucoup de changements sans bouger la lumière = seuil trop proche
  // de la lumière ambiante, la sortie hésite.
  if (millis() - dernierAffichage >= 250) {
    dernierAffichage = millis();
    Serial.printf("DO:%d,changements:%lu\n", etat, nbChangements);
  }
}
