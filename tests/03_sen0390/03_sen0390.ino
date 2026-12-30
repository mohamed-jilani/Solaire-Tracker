// Test 3 : capteur sous dôme DFRobot SEN0390 (0 à 200 000 lux).
//
// Bibliothèque à installer : DFRobot_B_LUX_V30B (gestionnaire de bibliothèques).
// Moniteur série ou traceur série : 115200 bauds.

#include <DFRobot_B_LUX_V30B.h>

const int BROCHE_EN = 14;
const int BROCHE_SCL = 26;
const int BROCHE_SDA = 25;

const float LUX_MAX = 200000.0;

DFRobot_B_LUX_V30B capteur(BROCHE_EN, BROCHE_SCL, BROCHE_SDA);

// On n'appelle pas capteur.begin() : cette fonction attend sans fin si le
// capteur est débranché ou dans le noir. On fait la même préparation ici.
void demarrerCapteur() {
  pinMode(BROCHE_SDA, OUTPUT);
  pinMode(BROCHE_SCL, OUTPUT);
  pinMode(BROCHE_EN, OUTPUT);
  digitalWrite(BROCHE_SCL, HIGH);
  digitalWrite(BROCHE_SDA, HIGH);
  digitalWrite(BROCHE_EN, LOW);
  delay(1000);
  digitalWrite(BROCHE_EN, HIGH);
  delay(1000);
  // Le capteur garde son dernier réglage : on remet le mode automatique.
  capteur.setMode(capteur.eAutomatic, capteur.eCDR_0, capteur.eTime800ms);
  delay(1000);
}

void setup() {
  Serial.begin(115200);
  demarrerCapteur();
}

void loop() {
  float lux = capteur.lightStrengthLux();
  if (lux < 0 || lux > LUX_MAX) {
    Serial.println("Capteur non trouvé : vérifier VCC, GND, SCL, SDA et EN");
  } else {
    Serial.printf("lux:%.1f\n", lux);
  }
  delay(1000);
}
