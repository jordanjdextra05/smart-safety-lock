#include <Arduino.h>

// Pin Configurations
const int TRIG_PIN = 5;
const int ECHO_PIN = 18;
const int LED_PIN = 4;

// Safety Distance Threshold (in centimeters)
const int WARNING_STREAK_TARGET = 3;
const float MIN_VALID_CM = 2.0;
const float WARNING_THRESHOLD_CM = 15.0;
const float MAX_VALID_CM = 300.0;
const unsigned long LOOP_DELAY_MS = 200;

int warningStreak = 0;
bool warningActive = false;

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.println("=== Smart Child-Lock Proximity System Active ===");
}

void loop() {
  // Generate a clean 10-microsecond pulse to trigger the sensor
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read the bounce-back duration (30ms timeout)
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  // Calculate distance in centimeters
  float distanceCm = duration * 0.0343 / 2;

  // --- CHILD-LOCK SAFETY LOGIC ---
  if (duration == 0 || distanceCm > MAX_VALID_CM) {
    warningStreak = 0;
    if (warningActive) {
      warningActive = false;
      Serial.println("[CLEARED]: Returned to out-of-range.");
    }
    digitalWrite(LED_PIN, LOW);
    Serial.println("OUT_OF_RANGE.");
  } else if (distanceCm > MIN_VALID_CM && distanceCm <= WARNING_THRESHOLD_CM) {
    warningStreak++;

    if (warningStreak >= WARNING_STREAK_TARGET) {
      digitalWrite(LED_PIN, HIGH);
      if (!warningActive) {
        warningActive = true;
        Serial.print("[WARNING]: Child Detected! Distance: ");
        Serial.print(distanceCm);
        Serial.println(" cm");
      }
    } else {
      Serial.print("[STREAK ");
      Serial.print(warningStreak);
      Serial.print("/");
      Serial.print(WARNING_STREAK_TARGET);
      Serial.print("]: Distance: ");
      Serial.print(distanceCm);
      Serial.println(" cm");
    }
  } else {
    warningStreak = 0;
    if (warningActive) {
      warningActive = false;
      Serial.println("[CLEARED]: Returned to secure distance.");
    }
    digitalWrite(LED_PIN, LOW);
    Serial.print("Status: Secure. Distance: ");
    Serial.print(distanceCm);
    Serial.println(" cm");
  }

  // Uniform loop cadence + liveness cue
  Serial.print("tick: ");
  Serial.println(millis());
  delay(LOOP_DELAY_MS);
}