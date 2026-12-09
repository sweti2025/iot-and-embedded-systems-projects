// Arduino Uno (atmega328p, 5V)

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  lcd.init();
  lcd.backlight();
  // LCD initialized in setup()
  lcd.clear();
}

void loop() {
  if (digitalRead(2) == 0) {
    lcd.setCursor(0, 0);
    lcd.print("BLOCKED       ");
  } else {
    lcd.setCursor(0, 0);
    lcd.print("CLEAR         ");
  }
  delay(200);
}