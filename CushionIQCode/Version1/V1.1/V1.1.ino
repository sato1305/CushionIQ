const int fsr1Pin=A8; //first FSR
const int fsr2Pin=A9; //second FSR
const int fsr3Pin=A10; //third FSR
const int fsr4Pin=A11; //fourt FSR
const int fsr5Pin=A12; //fifth FSR
const int fsr6Pin=A13; //sixth FSR
const int fsr7Pin=A14; //seventh FSR
const int fsr8Pin=A15; //eighth FSR

const int buzzerPin=53; //Piezo Buzzer digital pin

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
  int fsr3Value = analogRead(fsr3Pin);
  int fsr4Value = analogRead(fsr4Pin);
  int fsr5Value = analogRead(fsr5Pin);
  int fsr6Value = analogRead(fsr6Pin);
  int fsr7Value = analogRead(fsr7Pin);
  int fsr8Value = analogRead(fsr8Pin);

  float voltageFSR1 = fsr1Value * (5 / 1023.0)
  float voltageFSR2 = fsr2Value * (5 / 1023.0)
  float voltageFSR3 = fsr3Value * (5 / 1023.0)
  float voltageFSR4 = fsr4Value * (5 / 1023.0)
  float voltageFSR5 = fsr5Value * (5 / 1023.0)
  float voltageFSR6 = fsr6Value * (5 / 1023.0)
  float voltageFSR7 = fsr7Value * (5 / 1023.0)
  float voltageFSR8 = fsr8Value * (5 / 1023.0)

  Serial.print("FSR 1 Voltage: ");
  Serial.print(voltageFSR1);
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
