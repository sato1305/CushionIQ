
#include <math.h>

int FSRArrayTop[4];
int FSRArrayBot[4];

float massTop[4];
float massBot[4];

// FSR pin assignments
const int topPins[2] = {A0, A1};
const int botPins[4] = {A2, A3, A4, A5};

const int buzzerPin = 7;

// Calibration constants
const float Rm = 10000.0;
const float R1 = 30000.0;
const float M1 = 20.0;
const float b = 0.49;

const float supplyVoltage = 5.0;
const float analogReferenceVoltage = 5.0;

// Imbalance settings
const float threshold = 5.0;
const int minFSRReading = 50;

const unsigned long imbalanceDuration = 5000;
const unsigned long printInterval = 5000;

unsigned long imbalanceStartTime = 0;
unsigned long lastPrintTime = 0;

bool imbalanceTiming = false;
bool buzzerActive = false;


//------------------------------------------
// CONVERT ANALOG READING TO MASS
//------------------------------------------

float calculateMass(int reading) {

  float Vout = reading *
    (analogReferenceVoltage / 1023.0);

  // Avoid invalid voltage values
  if (Vout <= 0 || Vout >= supplyVoltage) {
    return 0.0;
  }

  float mass = M1 * pow(
    (R1 * Vout) /
    (Rm * (supplyVoltage - Vout)),
    1.0 / b
  );

  return mass;
}


//------------------------------------------
// CHECK MASS IMBALANCE
//------------------------------------------

bool checkImbalance(float m1, float m2,
                    int raw1, int raw2) {

  // Ignore pair if both readings are below minimum
  if (raw1 < minFSRReading &&
      raw2 < minFSRReading) {
    return false;
  }

  // Avoid division by zero
  if (m1 <= 0 || m2 <= 0) {
    return (m1 != m2);
  }

  float ratio = m1 / m2;

  return (ratio > threshold ||
          ratio < 1.0 / threshold);
}


//------------------------------------------
// PRINT SENSOR PAIR INFORMATION
//------------------------------------------

void printPair(int pin1, int pin2,
               int raw1, int raw2,
               float m1, float m2) {

  Serial.print("A");
  Serial.print(pin1 - A0);

  Serial.print(" = ");
  Serial.print(m1, 2);
  Serial.print(" g");

  Serial.print(" | A");
  Serial.print(pin2 - A0);

  Serial.print(" = ");
  Serial.print(m2, 2);
  Serial.print(" g");

  Serial.print(" | Mass Ratio: ");

  if (raw1 < minFSRReading &&
      raw2 < minFSRReading) {

    Serial.println("Ignored (below minimum)");

  } else if (m1 <= 0 || m2 <= 0) {

    Serial.println("Infinite / Undefined");

  } else {

    float ratio = m1 / m2;

    Serial.print(ratio, 2);

    if (ratio > threshold ||
        ratio < 1.0 / threshold) {

      Serial.print(" <-- IMBALANCE");
    }

    Serial.println();
  }
}


//------------------------------------------
// SETUP
//------------------------------------------

void setup() {

  Serial.begin(9600);

  pinMode(buzzerPin, OUTPUT);
  noTone(buzzerPin);

  Serial.println("FSR MASS RATIO MONITORING STARTED");

  Serial.println("Bottom sensors: A1, A3, A5, A7");
  Serial.println("Top sensors: A9, A11, A13, A15");

  Serial.println("Minimum analog reading: 50");
  Serial.println("Mass ratio threshold: 3.0");
  Serial.println("Buzzer delay: 5 seconds");

  Serial.println("--------------------------------");
}


//------------------------------------------
// MAIN LOOP
//------------------------------------------

void loop() {

  //------------------------------------------
  // READ FSR SENSORS AND CALCULATE MASS
  //------------------------------------------

  for (int i = 0; i < 4; i++) {

    // Read bottom sensors
    FSRArrayBot[i] = analogRead(botPins[i]);

    // Convert reading to mass
    massBot[i] = calculateMass(FSRArrayBot[i]);


    // Read top sensors
    FSRArrayTop[i] = analogRead(topPins[i]);

    // Convert reading to mass
    massTop[i] = calculateMass(FSRArrayTop[i]);
  }


  //------------------------------------------
  // IMBALANCE DETECTION
  //------------------------------------------

  bool imbalanceDetected = false;

  // Check all six pairs in both arrays
  for (int i = 0; i < 4; i++) {

    for (int j = i + 1; j < 4; j++) {

      // Bottom sensor pairs
      if (checkImbalance(
            massBot[i], massBot[j],
            FSRArrayBot[i], FSRArrayBot[j])) {

        imbalanceDetected = true;
      }

      // Top sensor pairs
      if (checkImbalance(
            massTop[i], massTop[j],
            FSRArrayTop[i], FSRArrayTop[j])) {

        imbalanceDetected = true;
      }
    }
  }


  //------------------------------------------
  // IMBALANCE TIMER AND BUZZER
  //------------------------------------------

  if (imbalanceDetected) {

    if (!imbalanceTiming) {

      imbalanceTiming = true;
      imbalanceStartTime = millis();

      Serial.println("Imbalance detected. Timer started.");
    }

    if (millis() - imbalanceStartTime >=
        imbalanceDuration) {

      if (!buzzerActive) {

        tone(buzzerPin, 1000);
        buzzerActive = true;

        Serial.println("Persistent imbalance! Buzzer ON.");
      }
    }

  } else {

    imbalanceTiming = false;

    if (buzzerActive) {

      noTone(buzzerPin);
      buzzerActive = false;

      Serial.println("All pairs balanced. Buzzer OFF.");
    }
  }


  //------------------------------------------
  // PRINT SENSOR READINGS AND MASS RATIOS
  //------------------------------------------

  if (millis() - lastPrintTime >= printInterval) {

    lastPrintTime = millis();


    //----------------------------------------
    // INDIVIDUAL BOTTOM SENSOR MASSES
    //----------------------------------------

    Serial.println("\n===== BOTTOM SENSOR MASSES =====");

    for (int i = 0; i < 4; i++) {

      Serial.print("A");
      Serial.print(botPins[i] - A0);

      Serial.print(": ");
      Serial.print(massBot[i], 2);
      Serial.println(" g");
    }


    //----------------------------------------
    // BOTTOM SENSOR PAIRS
    //----------------------------------------

//    Serial.println("\n===== BOTTOM FSR PAIRS =====");

//    for (int i = 0; i < 4; i++) {

//      for (int j = i + 1; j < 4; j++) {

//        printPair(
//          botPins[i], botPins[j],
//          FSRArrayBot[i], FSRArrayBot[j],
//          massBot[i], massBot[j]
//        );
//      }
//    }


    //----------------------------------------
    // INDIVIDUAL TOP SENSOR MASSES
    //----------------------------------------

    Serial.println("\n===== TOP SENSOR MASSES =====");

    for (int i = 0; i < 2; i++) {

      Serial.print("A");
      Serial.print(topPins[i] - A0);

      Serial.print(": ");
      Serial.print(massTop[i], 2);
      Serial.println(" g");
    }


    //----------------------------------------
    // TOP SENSOR PAIRS
    //----------------------------------------

//    Serial.println("\n===== TOP FSR PAIRS =====");
//
//    for (int i = 0; i < 4; i++) {

//      for (int j = i + 1; j < 4; j++) {
//
//        printPair(
//          topPins[i], topPins[j],
//          FSRArrayTop[i], FSRArrayTop[j],
//          massTop[i], massTop[j]
//        );
//      }
//    }


    //----------------------------------------
    // OVERALL STATUS
    //----------------------------------------

    Serial.print("\nImbalance detected: ");
    Serial.println(imbalanceDetected ? "YES" : "NO");

    Serial.print("Buzzer active: ");
    Serial.println(buzzerActive ? "YES" : "NO");

    if (imbalanceTiming) {

      Serial.print("Time elapsed (ms): ");
      Serial.println(millis() - imbalanceStartTime);
    }

    Serial.println("============================");
  }

  delay(10);
}
