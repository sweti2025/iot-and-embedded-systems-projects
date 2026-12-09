// Arduino Uno (atmega328p, 5V)

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

int distance = 0;

LiquidCrystal_I2C lcd(0x27, 16, 2);

long readUltrasonicDistance(int triggerPin, int echoPin) {
  digitalWrite(triggerPin, LOW);
  delayMicroseconds(2);
  digitalWrite(triggerPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(triggerPin, LOW);
  long duration = pulseIn(echoPin, HIGH);
  return duration * 0.034 / 2;
}

void setup() {
  pinMode(3, OUTPUT);
  pinMode(4, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(9, OUTPUT);
  pinMode(10, INPUT);
  lcd.init();
  lcd.backlight();
  Serial.begin(9600);
  // LCD initialized in setup()
  pinMode(3, OUTPUT);
  pinMode(4, OUTPUT);
  pinMode(5, OUTPUT);
}

void loop() {
  distance = readUltrasonicDistance(9, 10);
  lcd.clear();
  if (distance < 15) {
    digitalWrite(4, HIGH);
    digitalWrite(3, LOW);
    digitalWrite(5, HIGH);
    lcd.setCursor(0, 0);
    lcd.print("GATE BLOCKED");
    Serial.println("Gate Blocked");
  } else {
    digitalWrite(4, LOW);
    digitalWrite(3, HIGH);
    digitalWrite(5, LOW);
    lcd.setCursor(0, 0);
    lcd.print("PATH CLEAR");
    Serial.println("Path Clear");
  }
  delay(500);
}