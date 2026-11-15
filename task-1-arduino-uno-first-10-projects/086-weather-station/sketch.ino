// ============================================================
// PROVENANCE: Official MbedO task reference code
// (source: tarcin00001-cloud/mbedo-docs). Included for
// documentation only - this is NOT Sweti Yadav's own
// completed project sketch. See the root README.
// ============================================================

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_BMP085.h>
#include <DHT.h>

const int DHT_PIN  = 2;
const int DHT_TYPE = DHT22;

DHT dht(DHT_PIN, DHT_TYPE);
Adafruit_BMP085 bmp;
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(9600);
  dht.begin();
  bmp.begin();
  
  lcd.init();
  lcd.backlight();
  lcd.print("Weather Station");
  delay(1500);
  lcd.clear();
  
  Serial.println("Weather Station Active");
}

void loop() {
  float humidity = dht.readHumidity();
  float tempDHT  = dht.readTemperature();
  float pressure = bmp.readPressure() / 100.0; // Convert Pa to hPa
  
  if (isnan(humidity) || isnan(tempDHT)) {
    Serial.println("Error: DHT22 read failure!");
    return;
  }
  
  Serial.print("Temp: ");    Serial.print(tempDHT);   Serial.print(" C | ");
  Serial.print("Hum: ");     Serial.print(humidity);  Serial.print("% | ");
  Serial.print("Press: ");   Serial.print(pressure);  Serial.println(" hPa");
  
  // Line 1: Temperature and Humidity
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(tempDHT, 0);
  lcd.print("C H:");
  lcd.print(humidity, 0);
  lcd.print("%   "); // Trailing spaces to clear old digits
  
  // Line 2: Barometric Pressure
  lcd.setCursor(0, 1);
  lcd.print("P:");
  lcd.print(pressure, 0);
  lcd.print("hPa     ");
  
  delay(2000);
}
