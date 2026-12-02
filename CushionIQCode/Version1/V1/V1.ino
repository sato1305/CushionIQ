const int fsr1Pin=A0; //first FSR
const int fsr2Pin=A1; //second FSR
const int buzzerPin=13; //Piezo Buzzer digital pin

const int threshold = 200; //Adjust based on FSR


void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(buzzerPin, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  int fsr1Value = analogRead(fsr1Pin);
  int fsr2Value = analogRead(fsr2Pin);

  Serial.print("FSR 1: ");
  Serial.print(fsr1Value);
  Serial.print(" | FSR 2: ");
  Serial.print(fsr2Value);

    if (fsr1Value > threshold && fsr2Value > threshold){
    noTone(buzzerPin);
  }
  else if (fsr1Value > threshold || fsr2Value > threshold){
    delay(10);
    tone(buzzerPin, 1000); //1000hz tone
  } else {
    noTone(buzzerPin);
  }
}
