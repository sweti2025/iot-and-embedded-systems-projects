// Arduino Uno (atmega328p, 5V)
 
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
 
int count = 0;
int lastState = 0;
LiquidCrystal_I2C lcd(0x27, 16, 2);
 
void setup() {
  lcd.init();
    lcd.backlight();
  pinMode(2, INPUT);
  pinMode(13, OUTPUT);
  // LCD initialized in setup()
  lcd.setCursor(0, 0);
  lcd.print("Count:");
  lcd.setCursor(7, 0);
  lcd.print(count);
  pinMode(2, INPUT);
}
 
void loop() {
  digitalWrite(13, LOW);
  if (digitalRead(2) == 1 && lastState == 0) {
    count += 1;
    lastState = 1;
    lcd.setCursor(7, 0);
    lcd.print(count);
    digitalWrite(13, HIGH);
    delay(200);
    digitalWrite(13, LOW);
  }
  if (digitalRead(2) == 0) {
    lastState = 0;
  }
}
