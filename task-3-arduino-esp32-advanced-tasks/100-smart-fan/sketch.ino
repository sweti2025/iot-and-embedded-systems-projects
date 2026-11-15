// ============================================================
// PROVENANCE: Code written and run by Sweti Yadav during the
// Tarcin IoT & Embedded Systems internship, transcribed from
// her internship Working Document (in this folder). This is
// her own project code, not reference material.
// ============================================================

#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const int DHT_PIN = 2;
const int DHT_TYPE = DHT22;
const int ENA_PIN = 9;
const int IN1_PIN = 7;
const int IN2_PIN = 8;

DHT dht(DHT_PIN, DHT_TYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
    Serial.begin(9600);
    dht.begin();

    pinMode(ENA_PIN, OUTPUT);
    pinMode(IN1_PIN, OUTPUT);
    pinMode(IN2_PIN, OUTPUT);

    // Set forward direction
    digitalWrite(IN1_PIN, HIGH);
    digitalWrite(IN2_PIN, LOW);

    lcd.init();
    lcd.backlight();
    lcd.print("Smart Fan Ready");
    delay(1500);
    lcd.clear();

    Serial.println("Smart Fan Ready");
}

void loop() {
    float t = dht.readTemperature();

    if (isnan(t)) {
        Serial.println("DHT22 read error");
        delay(1000);
        return;
    }

    // Map temperature 20-40 C to PWM 0-255
    int fanSpeed = map((int)t, 20, 40, 0, 255);
    if (fanSpeed < 0) fanSpeed = 0;
    if (fanSpeed > 255) fanSpeed = 255;
