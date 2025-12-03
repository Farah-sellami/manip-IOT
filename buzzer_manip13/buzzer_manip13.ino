const int buzzer = 9;  // Buzzer sur D9
const int BP1 = 2;     // Bouton 1 sur D2
const int BP2 = 3;     // Bouton 2 sur D3
const int BP3 = 4;     // Bouton 3 sur D4

void setup() {
  pinMode(buzzer, OUTPUT);
  pinMode(BP1, INPUT); 
  pinMode(BP2, INPUT);
  pinMode(BP3, INPUT);
  noTone(buzzer);  // silence au départ
}
//zidha delay juste bch tkhali buzzer f 3a9lo yzone
void loop() {
  if (digitalRead(BP1) == HIGH) {       // si BP1 pressé
    delay(10000)
    tone(buzzer, 200);
  } 
  else if (digitalRead(BP2) == HIGH) {  // si BP2 pressé
    tone(buzzer, 800);
  } 
  else if (digitalRead(BP3) == HIGH) {  // si BP3 pressé
    tone(buzzer, 1500);
  } 
  else {
    noTone(buzzer);  // sinon silence
  }
}
