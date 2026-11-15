// ============================================================
// PROVENANCE: Official MbedO task reference code
// (source: tarcin00001-cloud/mbedo-docs). Included for
// documentation only - this is NOT Sweti Yadav's own
// completed project sketch. See the root README.
// ============================================================

// 2-Axis Robotic Arm Joint Controller - VEGA ARIES v3
#include <Servo.h>

const int POT_BASE = GP26;      // Base Potentiometer on ADC0
const int POT_SHOULDER = GP27;  // Shoulder Potentiometer on ADC1

const int SERVO_BASE = 13;      // Base Servo on GPIO 13
const int SERVO_SHOULDER = 12;  // Shoulder Servo on GPIO 12

Servo baseServo;
Servo shoulderServo;

void setup() {
  // Initialize Serial Monitor
  Serial.begin(9600);

  // Attach servo motors to their respective pins
  baseServo.attach(SERVO_BASE);
  shoulderServo.attach(SERVO_SHOULDER);

  Serial.println("2-Axis Robotic Arm Joint Controller online.");
}

void loop() {
  // Read analog inputs from both potentiometers (0 - 4095)
  int valBase = analogRead(POT_BASE);
  int valShoulder = analogRead(POT_SHOULDER);

  // Map values to standard servo angle ranges (0 - 180 degrees)
  int angleBase = map(valBase, 0, 4095, 0, 180);
  int angleShoulder = map(valShoulder, 0, 4095, 0, 180);

  // Command servos to target positions
  baseServo.write(angleBase);
  shoulderServo.write(angleShoulder);

  // Print joint coordinates to the Serial Monitor
  Serial.print("Base -> ADC: ");
  Serial.print(valBase);
  Serial.print(" Angle: ");
  Serial.print(angleBase);
  
  Serial.print(" | Shoulder -> ADC: ");
  Serial.print(valShoulder);
  Serial.print(" Angle: ");
  Serial.println(angleShoulder);

  // Wait 20 ms to allow servo transitions and stabilize reads
  delay(20);
}
