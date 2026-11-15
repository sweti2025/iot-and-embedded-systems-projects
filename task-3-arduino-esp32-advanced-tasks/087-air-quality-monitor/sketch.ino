// ============================================================
// PROVENANCE: Code written and run by Sweti Yadav during the
// Tarcin IoT & Embedded Systems internship, transcribed from
// her internship Working Document (in this folder). This is
// her own project code, not reference material.
// ============================================================

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

const int GAS_PIN = A0;
const int DHT_PIN = 2;
const int BUZZER_PIN = 8;
const int DHT_TYPE = DHT22;

const int GAS_THRESHOLD = 500; // ADC units (0-1023); tune for your environment

DHT dht(DHT_PIN, DHT_TYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
 Serial.begin(9600);
 dht.begin();
 pinMode(BUZZER_PIN, OUTPUT);

    lcd.init();
    lcd.backlight();
    lcd.print("Air Monitor");
    delay(1500);
    lcd.clear();

    Serial.println("Air Quality Monitor Active");
}

void loop() {
 int gasLevel = analogRead(GAS_PIN);
 float humidity = dht.readHumidity();
 float tempC = dht.readTemperature();

    Serial.print("Gas: "); Serial.print(gasLevel);
    Serial.print(" | Temp: "); Serial.print(tempC);
    Serial.print(" C | Hum: "); Serial.print(humidity); Serial.println("%");

    // Line 1: Temperature and humidity
    lcd.setCursor(0, 0);
    lcd.print("T:");
    lcd.print(tempC, 0);
    lcd.print("C H:");
    lcd.print(humidity, 0);
    lcd.print("% ");

    if (gasLevel > GAS_THRESHOLD) {
      // Gas hazard alert
      tone(BUZZER_PIN, 880, 500);
      lcd.setCursor(0, 1);
      lcd.print("!! GAS ALERT !!!");
      delay(3000);
      noTone(BUZZER_PIN);
    } else {
      // Normal operation
      noTone(BUZZER_PIN);
      lcd.setCursor(0, 1);
      lcd.print("Gas:");
      lcd.print(gasLevel);
      lcd.print(" OK ");
    }

    delay(1000);
}

Reference
https://github.com/tarcin00001-cloud/mbedo-docs/blob/main/advanced/87-air-quality-monitor.md
