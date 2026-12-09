// Arduino Uno (atmega328p, 5V)
 
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
 
LiquidCrystal_I2C lcd(0x27, 16, 2);
DHT dht_2(2, DHT11);
 
void setup() {
  lcd.init();
    lcd.backlight();
  dht_2.begin();
  // LCD initialized in setup()
}
 
void loop() {
  lcd.setCursor(0, 0);
  lcd.print("Temp C: ");
  lcd.setCursor(8, 0);
  lcd.print(dht_2.readTemperature());
  lcd.setCursor(0, 1);
  lcd.print("Hum %: ");
  lcd.setCursor(8, 1);
  lcd.print(dht_2.readHumidity());
  delay(3000);
}
