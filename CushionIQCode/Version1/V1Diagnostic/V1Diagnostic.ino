const int FSRPins[] = {A0, A1, A2, A3, A4, A5};

void setup() {
  Serial.begin(9600);
  pinMode(42,OUTPUT);
  noTone(42);
}

void loop() {
  
  for (int i = 0; i < 6; i++) {
    Serial.print("Sensor ");
    Serial.print(i);
    Serial.print(" (pin ");
    Serial.print(FSRPins[i]);
    Serial.print("): ");
    Serial.print(analogRead(FSRPins[i]));
    Serial.print("\t");
  }
  noTone(42);
  delay(500);
  Serial.println();
  delay(500);
}