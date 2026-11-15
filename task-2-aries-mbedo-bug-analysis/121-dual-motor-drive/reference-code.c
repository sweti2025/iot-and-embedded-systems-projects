// ============================================================
// PROVENANCE: Official MbedO task reference code
// (source: tarcin00001-cloud/mbedo-docs). Included for
// documentation only - this is NOT Sweti Yadav's own
// completed project sketch. See the root README.
// ============================================================

// Dual Motor Drive Control - VEGA ARIES v3
const int IN1 = 14; // Left Motor Forward
const int IN2 = 15; // Left Motor Backward
const int IN3 = 13; // Right Motor Forward
const int IN4 = 12; // Right Motor Backward

void setup() {
  // Configure motor driver control pins as outputs
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Initialize Serial Monitor for debugging
  Serial.begin(9600);
  Serial.println("Dual Motor Drive Initialized.");
}

void loop() {
  // Phase 1: Move Forward (IN1=HIGH, IN2=LOW, IN3=HIGH, IN4=LOW)
  Serial.println("Action: Moving Forward");
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  delay(2000);

  // Phase 2: Stop (IN1=LOW, IN2=LOW, IN3=LOW, IN4=LOW)
  Serial.println("Action: Stop");
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  delay(1000);

  // Phase 3: Move Reverse (IN1=LOW, IN2=HIGH, IN3=LOW, IN4=HIGH)
  Serial.println("Action: Moving Reverse");
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  delay(2000);

  // Phase 4: Stop (IN1=LOW, IN2=LOW, IN3=LOW, IN4=LOW)
  Serial.println("Action: Stop");
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  delay(1000);
}
