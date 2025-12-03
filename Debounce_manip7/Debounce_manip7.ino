const int buttonPin1 = 2;    // premier bouton
const int buttonPin2 = 3;    // deuxième bouton
const int ledPinVert = 13;   // LED verte
const int ledPinRouge = 10;  // LED rouge

int ledState = LOW;          // état actuel des LED
int lastButtonState1 = LOW;  
int lastButtonState2 = LOW;

unsigned long lastDebounceTime1 = 0;
unsigned long lastDebounceTime2 = 0;
unsigned long debounceDelay = 50; // 50ms debounce

void setup() {
  pinMode(buttonPin1, INPUT);
  pinMode(buttonPin2, INPUT);
  pinMode(ledPinVert, OUTPUT);
  pinMode(ledPinRouge, OUTPUT);

  digitalWrite(ledPinVert, ledState);
  digitalWrite(ledPinRouge, ledState);
}

void loop() {
  int reading1 = digitalRead(buttonPin1);
  int reading2 = digitalRead(buttonPin2);

  // bouton 1
  if (reading1 != lastButtonState1) lastDebounceTime1 = millis();
  if ((millis() - lastDebounceTime1) > debounceDelay) {
    if (reading1 == HIGH && lastButtonState1 == LOW) {
      ledState = !ledState; // va-et-vient
    }
  }
  lastButtonState1 = reading1;

  // bouton 2
  if (reading2 != lastButtonState2) lastDebounceTime2 = millis();
  if ((millis() - lastDebounceTime2) > debounceDelay) {
    if (reading2 == HIGH && lastButtonState2 == LOW) {
      ledState = !ledState; // va-et-vient
    }
  }
  lastButtonState2 = reading2;

  // mettre à jour les LED
  digitalWrite(ledPinVert, ledState);
  digitalWrite(ledPinRouge, ledState);
}
