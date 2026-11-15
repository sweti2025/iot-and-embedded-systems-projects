// ============================================================
// PROVENANCE: Code written and run by Sweti Yadav during the
// Tarcin IoT & Embedded Systems internship, transcribed from
// her internship Working Document (in this folder). This is
// her own project code, not reference material.
// ============================================================

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
const int TRIG_PIN = 2;
const int ECHO_PIN = 3;
const int GREEN_PIN = 4;
const int YEL_PIN = 5;
const int RED_PIN = 6;
const int RELAY_PIN = 7;
const int BUZ_PIN = 8;
// Guard zone thresholds in centimeters
const int BREACH_CM = 30;
const int APPROACH_CM = 80;
LiquidCrystal_I2C lcd(0x27, 16, 2);
long readDistanceCM() {
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);
    long duration = pulseIn(ECHO_PIN, HIGH);
    return duration * 0.034 / 2;
}
void allLEDsOff() {
    digitalWrite(GREEN_PIN, LOW);
    digitalWrite(YEL_PIN, LOW);
    digitalWrite(RED_PIN, LOW);
}
void setup() {
    Serial.begin(9600);
    pinMode(TRIG_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);
    pinMode(GREEN_PIN, OUTPUT);
    pinMode(YEL_PIN, OUTPUT);
    pinMode(RED_PIN, OUTPUT);
    pinMode(RELAY_PIN, OUTPUT);
    pinMode(BUZ_PIN, OUTPUT);
    allLEDsOff();
    digitalWrite(RELAY_PIN, LOW);
    noTone(BUZ_PIN);
    lcd.init();
    lcd.backlight();
    lcd.setCursor(0, 0); lcd.print("Proximity Guard ");
    lcd.setCursor(0, 1); lcd.print("Starting...   ");
    delay(1500);
    lcd.clear();
    Serial.println("Proximity Guard System Active");
    Serial.print("Guard zones: Breach < "); Serial.print(BREACH_CM);
    Serial.print(" cm | Approach < "); Serial.print(APPROACH_CM); Serial.println(" cm");
}
void loop() {
    long dist = readDistanceCM();
    if (dist <= 0 || dist > 400) {
        Serial.println("Sensor out of range.");
        delay(200);
        return;
}
