// ============================================================
// PROVENANCE: Code written and run by Sweti Yadav during the
// Tarcin IoT & Embedded Systems internship, transcribed from
// her internship Working Document (in this folder). This is
// her own project code, not reference material.
// ============================================================

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const int WATER_PIN = A0;
const int BUZZER_PIN = 8;
const int FLOOD_THRESHOLD = 80; // Percent

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
 Serial.begin(9600);
 pinMode(BUZZER_PIN, OUTPUT);

    lcd.init();
    lcd.backlight();
    lcd.setCursor(0, 0);
    lcd.print("Water Level Stn");
    lcd.setCursor(0, 1);
    lcd.print("Initialising...");
    delay(1500);
    lcd.clear();

    Serial.println("Water Level Station Ready");
}

void loop() {
 int raw = analogRead(WATER_PIN);
 int percent = map(raw, 0, 1023, 0, 100);

    Serial.print("Raw: ");
    Serial.print(raw);
    Serial.print(" | Level: ");
    Serial.print(percent);
    Serial.println("%");

    lcd.setCursor(0, 0);
    lcd.print("Level: ");
    lcd.print(percent);
    lcd.print("% ");

    if (percent >= FLOOD_THRESHOLD) {
      tone(BUZZER_PIN, 880);
      lcd.setCursor(0, 1);
      lcd.print("!! FLOOD ALERT !!");
      Serial.println("*** FLOOD ALERT ***");
    } else if (percent >= 50) {
      noTone(BUZZER_PIN);
      lcd.setCursor(0, 1);
      lcd.print("Status: HIGH ");
    } else if (percent >= 20) {
      noTone(BUZZER_PIN);
      lcd.setCursor(0, 1);
      lcd.print("Status: NORMAL ");
    } else {
      noTone(BUZZER_PIN);
      lcd.setCursor(0, 1);
      lcd.print("Status: LOW ");
    }

    delay(500);
}

Reference
https://github.com/tarcin00001-cloud/mbedo-docs/blob/main/advanced/104-water-level-station.md
