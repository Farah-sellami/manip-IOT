const int led1 = 8;
const int led2 = 9;
const int led3 = 10;
const int bouton = 6;

bool etatLeds = false; 
bool dernierEtatBouton = HIGH; // pour détecter un appui

void setup() {
  Serial.begin(9600);
  
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(bouton, INPUT_PULLUP); 
}

void loop() {
  int valeur = analogRead(A5); // lecture du capteur
  bool etatBouton = digitalRead(bouton);

  if (valeur > 800) {
    Serial.print(valeur);
    Serial.println("  : Il fait jour");

    // Détection d’un appui (passage de HIGH à LOW)
    if (dernierEtatBouton == HIGH && etatBouton == LOW) {
      etatLeds = !etatLeds; // inverser l’état
      delay(200);           // petit délai anti-rebond
    }
    dernierEtatBouton = etatBouton;

    // Appliquer l’état
    digitalWrite(led1, etatLeds);
    digitalWrite(led2, etatLeds);
    digitalWrite(led3, etatLeds);
  }

  else if (valeur <= 800 && valeur > 300) {
    Serial.print(valeur);
    Serial.println("  : Il fait sombre");
    digitalWrite(led1, LOW);
    digitalWrite(led2, LOW);
    digitalWrite(led3, LOW);
  }

  else { // valeur <= 300
    Serial.print(valeur);
    Serial.println("  : Il fait nuit");
    digitalWrite(led1, HIGH);
    digitalWrite(led2, HIGH);
    digitalWrite(led3, HIGH);
  }

  delay(100);
}
