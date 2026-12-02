
int FSRArrayTop[4];
int FSRArrayBot[4];

// Updated FSR pin assignments
const int topPins[4] = {A9, A11, A13, A15};
const int botPins[4] = {A1, A3, A5, A7};

const int buzzerPin = 42;
const float threshold = 4.0;
const int minFSRReading = 10;

const unsigned long imbalanceDuration = 5000;
const unsigned long printInterval = 5000;

unsigned long imbalanceStartTime = 0;
unsigned long lastPrintTime = 0;

bool imbalanceTiming = false;
bool buzzerActive = false;

void setup() {
  Serial.begin(9600);

  pinMode(buzzerPin, OUTPUT);
  noTone(buzzerPin);

  Serial.println("FSR Ratio Monitoring Started");
  Serial.println("Bottom sensors: A1, A3, A5, A7");
  Serial.println("Top sensors: A9, A11, A13, A15");
  Serial.println("Threshold: ratio > 4.0 or ratio < 0.25");
}

void loop() {

  //------------------------------------------
  // READ FSR SENSORS
  //------------------------------------------

  // Bottom sensors: A1, A3, A5, A7
  for (int i = 0; i < 4; i++) {
    FSRArrayBot[i] = analogRead(botPins[i]);
  }

  // Top sensors: A9, A11, A13, A15
  for (int i = 0; i < 4; i++) {
    FSRArrayTop[i] = analogRead(topPins[i]);
  }

  //------------------------------------------
  // IMBALANCE DETECTION
  //------------------------------------------

  bool imbalanceDetected = false;

  // Check all six pairs in both arrays
  for (int i = 0; i < 4; i++) {
    for (int j = i + 1; j < 4; j++) {

      // Bottom sensor pairs
      int bot1 = FSRArrayBot[i];
      int bot2 = FSRArrayBot[j];

      if (bot1 >= minFSRReading &&
          bot2 >= minFSRReading) {

        float ratio = (float)bot1 / bot2;

        if (ratio > threshold ||
            ratio < 1.0 / threshold) {
          imbalanceDetected = true;
        }
      }

      // Top sensor pairs
      int top1 = FSRArrayTop[i];
      int top2 = FSRArrayTop[j];

      if (top1 >= minFSRReading &&
          top2 >= minFSRReading) {

        float ratio = (float)top1 / top2;

        if (ratio > threshold ||
            ratio < 1.0 / threshold) {
          imbalanceDetected = true;
        }
      }
    }
  }

  //------------------------------------------
  // IMBALANCE TIMER AND BUZZER
  //------------------------------------------

  if (imbalanceDetected) {

    // Start timer when imbalance first appears
    if (!imbalanceTiming) {
      imbalanceTiming = true;
      imbalanceStartTime = millis();

      Serial.println("Imbalance detected. Timer started.");
    }

    // Activate buzzer after 5 seconds
    if (millis() - imbalanceStartTime >= imbalanceDuration) {

      if (!buzzerActive) {
        tone(buzzerPin, 1000);
        buzzerActive = true;

        Serial.println("Persistent imbalance! Buzzer ON.");
      }
    }

  } else {

    // Reset timer when all pairs are balanced
    imbalanceTiming = false;

    // Turn off buzzer
    if (buzzerActive) {
      noTone(buzzerPin);
      buzzerActive = false;

      Serial.println("All pairs balanced. Buzzer OFF.");
    }
  }

  //------------------------------------------
  // PRINT SENSOR READINGS AND RATIOS
  //------------------------------------------

  if (millis() - lastPrintTime >= printInterval) {
    lastPrintTime = millis();

    //----------------------------------------
    // BOTTOM SENSOR PAIRS
    //----------------------------------------

    Serial.println("\n===== BOTTOM FSR PAIRS =====");

    for (int i = 0; i < 4; i++) {
      for (int j = i + 1; j < 4; j++) {

        int val1 = FSRArrayBot[i];
        int val2 = FSRArrayBot[j];

        Serial.print("A");
        Serial.print(botPins[i] - A0);
        Serial.print(" = ");
        Serial.print(val1);

        Serial.print(" | A");
        Serial.print(botPins[j] - A0);
        Serial.print(" = ");
        Serial.print(val2);

        Serial.print(" | Ratio: ");

        if (val1 < minFSRReading ||
            val2 < minFSRReading) {

          Serial.println("Ignored (low reading)");

        } else {

          float ratio = (float)val1 / val2;

          Serial.print(ratio, 2);

          if (ratio > threshold ||
              ratio < 1.0 / threshold) {
            Serial.print(" <-- IMBALANCE");
          }

          Serial.println();
        }
      }
    }

    //----------------------------------------
    // TOP SENSOR PAIRS
    //----------------------------------------

    Serial.println("\n===== TOP FSR PAIRS =====");

    for (int i = 0; i < 4; i++) {
      for (int j = i + 1; j < 4; j++) {

        int val1 = FSRArrayTop[i];
        int val2 = FSRArrayTop[j];

        Serial.print("A");
        Serial.print(topPins[i] - A0);
        Serial.print(" = ");
        Serial.print(val1);

        Serial.print(" | A");
        Serial.print(topPins[j] - A0);
        Serial.print(" = ");
        Serial.print(val2);

        Serial.print(" | Ratio: ");

        if (val1 < minFSRReading ||
            val2 < minFSRReading) {

          Serial.println("Ignored (low reading)");

        } else {

          float ratio = (float)val1 / val2;

          Serial.print(ratio, 2);

          if (ratio > threshold ||
              ratio < 1.0 / threshold) {
            Serial.print(" <-- IMBALANCE");
          }

          Serial.println();
        }
      }
    }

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
