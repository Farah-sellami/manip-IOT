const int buttonPin = 2;     // pin du bouton
const int ledPinVert = 13;   // LED verte
const int ledPinRouge = 10;  // LED rouge

int buttonState = 0;         // état du bouton

void setup() {
  pinMode(ledPinVert, OUTPUT);
  pinMode(ledPinRouge, OUTPUT);
  pinMode(buttonPin, INPUT);
}

void loop() {
  //lire etat de button
  buttonState = digitalRead(buttonPin);

  if (buttonState == HIGH) {
    digitalWrite(ledPinVert, HIGH);
    digitalWrite(ledPinRouge, HIGH);
  } else {
    digitalWrite(ledPinVert, LOW);
    digitalWrite(ledPinRouge, LOW);
  }
}
