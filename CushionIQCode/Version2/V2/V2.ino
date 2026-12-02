
int FSRArrayTop[2];
int FSRArrayBot[4];

// FSR pin assignments
const int topPins[2] = {A0, A1};
const int botPins[4] = {A2, A3, A4, A5};

const int buzzerPin = 7;

// Separate ratio thresholds
const float threshold = 3.0;      // Bottom sensors
const float topThreshold = 1.2;   // Top sensors (more sensitive)

const int minFSRReading = 50;

const unsigned long imbalanceDuration = 900000;
const unsigned long printInterval = 2000;

unsigned long imbalanceStartTime = 0;
unsigned long lastPrintTime = 0;

bool imbalanceTiming = false;
bool buzzerActive = false;

void setup() {
  Serial.begin(9600);

  pinMode(buzzerPin, OUTPUT);
  noTone(buzzerPin);

  Serial.println("FSR Ratio Monitoring Started");
  Serial.println("Bottom sensors: A2, A3, A4, A5");
  Serial.println("Top sensors: A0, A1");
  Serial.println("Minimum FSR threshold: 50");
  Serial.println("Bottom ratio threshold: 3.0");
  Serial.println("Top ratio threshold: 1.2");
}

void loop() {

  //------------------------------------------
  // READ FSR SENSORS
  //------------------------------------------

  for (int i = 0; i < 4; i++) {
    FSRArrayBot[i] = analogRead(botPins[i]);
  }

  for (int i = 0; i < 2; i++) {
    FSRArrayTop[i] = analogRead(topPins[i]);
  }

  //------------------------------------------
  // IMBALANCE DETECTION
  //------------------------------------------

  bool imbalanceDetected = false;

  // Check all six pairs in bottom array
  for (int i = 0; i < 4; i++) {
    for (int j = i + 1; j < 4; j++) {

      int bot1 = FSRArrayBot[i];
      int bot2 = FSRArrayBot[j];

      if (bot1 >= minFSRReading ||
          bot2 >= minFSRReading) {

        float ratio = (float)bot1 / bot2;

        if (ratio > threshold ||
            ratio < 1.0 / threshold) {

          imbalanceDetected = true;
        }
      }
    }
  }

  // Check ONLY top sensors 0 and 1 (A0 and A1)
  int top1 = FSRArrayTop[0];
  int top2 = FSRArrayTop[1];

  if (top1 >= minFSRReading ||
      top2 >= minFSRReading) {

    float ratio = (float)top1 / top2;

    if (ratio > topThreshold ||
        ratio < 1.0 / topThreshold) {

      imbalanceDetected = true;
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

        // Ignore only when BOTH readings are below 50
        if (val1 < minFSRReading &&
            val2 < minFSRReading) {

          Serial.println("Ignored (both readings below 50)");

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
    // TOP SENSOR PAIRS (ONLY A0 AND A1)
    //----------------------------------------

    Serial.println("\n===== TOP FSR PAIRS =====");

    int val1 = FSRArrayTop[0];
    int val2 = FSRArrayTop[1];

    Serial.print("A0 = ");
    Serial.print(val1);

    Serial.print(" | A1 = ");
    Serial.print(val2);

    Serial.print(" | Ratio: ");

    if (val1 < minFSRReading &&
        val2 < minFSRReading) {

      Serial.println("Ignored (both readings below 50)");

    } else {

      float ratio = (float)val1 / val2;

      Serial.print(ratio, 2);

      if (ratio > topThreshold ||
          ratio < 1.0 / topThreshold) {

        Serial.print(" <-- IMBALANCE");
      }

      Serial.println();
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