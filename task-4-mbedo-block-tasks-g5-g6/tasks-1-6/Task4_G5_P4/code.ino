// Arduino Uno (atmega328p, 5V)

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

int ldrValue = 0;
int irValue = 0;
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
  pinMode(4, INPUT);
  lcd.init();
  lcd.backlight();
  // LCD initialized in setup()
}

void loop() {
  ldrValue = analogRead(A0);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("LDR Reading");
  lcd.setCursor(0, 1);
  lcd.print(ldrValue);
  delay(2000);
  irValue = digitalRead(2);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("IR Sensor");
  if (irValue == 0) {
    lcd.setCursor(0, 1);
    lcd.print("Object Found");
  } else {
    lcd.setCursor(0, 1);
    lcd.print("No Object");
  }
  delay(2000);
  distance = readUltrasonicDistance(3, 4);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Distance");
  lcd.setCursor(0, 1);
  lcd.print(distance);
  lcd.print(" cm");
  delay(2000);
}