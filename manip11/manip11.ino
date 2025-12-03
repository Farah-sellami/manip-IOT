// --- Broches LED RGB ---
const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;

// --- Boutons ---
const int redButton = 2;
const int greenButton = 3;
const int blueButton = 4;
const int whiteButton = 5;

// --- Durée d’allumage ---
const unsigned long DUREE = 5000; // 5 secondes

// --- Variables de gestion du temps ---
unsigned long previousMillis = 0;
int ledState = LOW; // 0 = éteinte, 1 = allumée
int currentColor = 0; // 0 = aucune, 1 = rouge, 2 = vert, 3 = bleu, 4 = blanc

// --- Variables pour front descendant ---
int lastRedButtonState = HIGH;
int lastGreenButtonState = HIGH;
int lastBlueButtonState = HIGH;
int lastWhiteButtonState = HIGH;

void setup() {
  // LED comme sorties
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);

  // Boutons avec pull-up interne
  pinMode(redButton, INPUT_PULLUP);
  pinMode(greenButton, INPUT_PULLUP);
  pinMode(blueButton, INPUT_PULLUP);
  pinMode(whiteButton, INPUT_PULLUP);

  eteindreLED();
}

void loop() {
  unsigned long currentMillis = millis();

  // --- Lecture boutons ---
  int redState = digitalRead(redButton);
  int greenState = digitalRead(greenButton);
  int blueState = digitalRead(blueButton);
  int whiteState = digitalRead(whiteButton);

  // --- Détection appui unique (front descendant) ---
  if (redState == LOW && lastRedButtonState == HIGH) {
    allumerCouleur(1);
  }
  if (greenState == LOW && lastGreenButtonState == HIGH) {
    allumerCouleur(2);
  }
  if (blueState == LOW && lastBlueButtonState == HIGH) {
    allumerCouleur(3);
  }
  if (whiteState == LOW && lastWhiteButtonState == HIGH) {
    allumerCouleur(4);
  }

  // --- Éteindre après DUREE ---
  if (ledState == HIGH && (currentMillis - previousMillis >= DUREE)) {
    eteindreLED();
  }

  // --- Mémoriser l'état précédent des boutons ---
  lastRedButtonState = redState;
  lastGreenButtonState = greenState;
  lastBlueButtonState = blueState;
  lastWhiteButtonState = whiteState;
}

void allumerCouleur(int couleur) {
  previousMillis = millis();
  ledState = HIGH;
  currentColor = couleur;

  // Éteindre tout d'abord
  digitalWrite(redPin, LOW);
  digitalWrite(greenPin, LOW);
  digitalWrite(bluePin, LOW);

  switch (couleur) {
    case 1: digitalWrite(redPin, HIGH); break;
    case 2: digitalWrite(greenPin, HIGH); break;
    case 3: digitalWrite(bluePin, HIGH); break;
    case 4:
      digitalWrite(redPin, HIGH);
      digitalWrite(greenPin, HIGH);
      digitalWrite(bluePin, HIGH);
      break;
  }
}

void eteindreLED() {
  digitalWrite(redPin, LOW);
  digitalWrite(greenPin, LOW);
  digitalWrite(bluePin, LOW);
  ledState = LOW;
  currentColor = 0;
}
