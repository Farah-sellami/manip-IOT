const int buttonOn = 2;     // bouton qui allume les LED
const int buttonOff = 3;    // bouton qui éteint les LED
const int ledPinVert = 13;  // LED verte
const int ledPinRouge = 10; // LED rouge

unsigned long debounceDelay = 50; // 50ms debounce

int lastButtonOnState = LOW;
int lastButtonOffState = LOW;
unsigned long lastDebounceTimeOn = 0;
unsigned long lastDebounceTimeOff = 0;

void setup() {
  pinMode(buttonOn, INPUT);
  pinMode(buttonOff, INPUT);
  pinMode(ledPinVert, OUTPUT);
  pinMode(ledPinRouge, OUTPUT);

  // LED éteintes au départ
  digitalWrite(ledPinVert, LOW);
  digitalWrite(ledPinRouge, LOW);
}

void loop() {
  int readingOn = digitalRead(buttonOn);
  int readingOff = digitalRead(buttonOff);

  // Bouton ON
  if (readingOn != lastButtonOnState) lastDebounceTimeOn = millis();
  if ((millis() - lastDebounceTimeOn) > debounceDelay) {
    if (readingOn == HIGH && lastButtonOnState == LOW) {
      digitalWrite(ledPinVert, HIGH);
      digitalWrite(ledPinRouge, HIGH);
    }
  }
  lastButtonOnState = readingOn;

  // Bouton OFF
  if (readingOff != lastButtonOffState) lastDebounceTimeOff = millis();
  if ((millis() - lastDebounceTimeOff) > debounceDelay) {
    if (readingOff == HIGH && lastButtonOffState == LOW) {
      digitalWrite(ledPinVert, LOW);
      digitalWrite(ledPinRouge, LOW);
    }
  }
  lastButtonOffState = readingOff;
}
