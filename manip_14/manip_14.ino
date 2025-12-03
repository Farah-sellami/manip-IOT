void setup() {
  Serial.begin(9600);  // Démarrage communication série
}

void loop() {
  int valeur = analogRead(A5);  // Lecture du capteur sur A5

  if (valeur > 800) {
    Serial.print(valeur);
    Serial.println("  : Il fait jour");
  }

  if (valeur <= 800 && valeur > 300) {
    Serial.print(valeur);
    Serial.println("  : Il fait sombre");
  }

  if (valeur <= 300) {
    Serial.print(valeur);
    Serial.println("  : Il fait nuit");
  }

  delay(1000);  // Pause pour lisibilité
}
