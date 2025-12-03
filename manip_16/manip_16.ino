#define sensorPin A0

float TA = 0;          // Température ambiante de référence
bool firstRead = true; // Pour détecter la première mesure

void setup() {
  Serial.begin(9600);
}

void loop() {
  int reading = analogRead(sensorPin);
  float voltage = reading * (5000 / 1024.0);
  float temperature = (voltage - 500) / 10;

  // Si c'est la première lecture, on définit TA
  if (firstRead) {
    TA = temperature;
    Serial.print("TA = ");
    Serial.print(TA);
    Serial.println(" °C");
    firstRead = false;
  } else {
    Serial.print(temperature);
    Serial.print(" °C, ");

    // Comparaison selon les intervalles
    if (temperature <= TA + 2 && temperature >= -40) {
      Serial.println("il est frais");
    } else if (temperature > TA + 2 && temperature <= TA + 4) {
      Serial.println("");
    } else if (temperature > TA + 4 && temperature <= 125) {
      Serial.println("il est chaud");
    }
  }

  delay(1000);
}

/*
[-40 ; TA+2] → « il est frais »

(TA+2 ; TA+4] → « température normale »

(TA+4 ; 125] → « il est chaud »
*/
