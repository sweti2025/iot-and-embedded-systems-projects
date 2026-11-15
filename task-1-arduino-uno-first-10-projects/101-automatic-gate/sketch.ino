// ============================================================
// PROVENANCE: Official MbedO task reference code
// (source: tarcin00001-cloud/mbedo-docs). Included for
// documentation only - this is NOT Sweti Yadav's own
// completed project sketch. See the root README.
// ============================================================

#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const int IR_PIN    = 3;
const int SERVO_PIN = 6;

Servo gate;
LiquidCrystal_I2C lcd(0x27, 16, 2);

int lastState = -1; // Track previous state to avoid redundant updates

void setup() {
  Serial.begin(9600);
  pinMode(IR_PIN, INPUT);

  gate.attach(SERVO_PIN);
  gate.write(0); // Start closed

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Automatic Gate");
  lcd.setCursor(0, 1);
  lcd.print("Initialising...");
  delay(1500);
  lcd.clear();

  Serial.println("Automatic Gate Ready");
}

void loop() {
  int irState = digitalRead(IR_PIN);
  // IR sensor is active-LOW: LOW means object detected
  int detected = (irState == LOW) ? 1 : 0;

  if (detected != lastState) {
    if (detected == 1) {
      gate.write(90); // Open gate
      lcd.setCursor(0, 0);
      lcd.print("Gate: OPEN      ");
      lcd.setCursor(0, 1);
      lcd.print("Obstacle Detect.");
      Serial.println("Gate OPEN - obstacle detected");
    } else {
      gate.write(0);  // Close gate
      lcd.setCursor(0, 0);
      lcd.print("Gate: CLOSED    ");
      lcd.setCursor(0, 1);
      lcd.print("Path is clear   ");
      Serial.println("Gate CLOSED - path clear");
    }
    lastState = detected;
  }

  delay(200);
}
