#define sensorPin A0
#define buzzerPin 9      // Broche du buzzer (PWM)
#define buttonPin 7      // Broche du bouton poussoir

float TA = 0;           
bool firstRead = true;  

void setup() {
  Serial.begin(9600);
  pinMode(buzzerPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);  // Bouton relié entre D7 et GND
  digitalWrite(buzzerPin, LOW);
}

void loop() {
  int reading = analogRead(sensorPin);
  float voltage = reading * (5000 / 1024.0);
  float temperature = (voltage - 500) / 10;

  bool buttonPressed = (digitalRead(buttonPin) == LOW); // LOW = appuyé

  if (firstRead) {
    TA = temperature;
    Serial.print("TA = ");
    Serial.print(TA);
    Serial.println(" °C");
    firstRead = false;
  } 
  else {
    Serial.print(temperature);
    Serial.print(" °C, ");

    // Cas 1 : température basse
    if (temperature <= TA + 2 && temperature >= -40) {
      Serial.println("il est frais");
      noTone(buzzerPin);
    } 
    // Cas 2 : température normale
    else if (temperature > TA + 2 && temperature <= TA + 4) {
      Serial.println("température normale");
      noTone(buzzerPin);
    } 
    // Cas 3 : température chaude
    else if (temperature > TA + 4 && temperature <= 125) {
      Serial.println("il est chaud");

      // Tant que le bouton n’est pas appuyé, le buzzer sonne
      if (!buttonPressed) {
        tone(buzzerPin, 800); // fréquence 800 Hz
      } else {
        noTone(buzzerPin); // bouton appuyé → arrêt immédiat
        Serial.println("Buzzer arrêté par le bouton");
      }
    } 
    // Cas 4 : valeur hors plage
    else {
      Serial.println("valeur hors plage");
      noTone(buzzerPin);
    }
  }

  delay(200);
}
