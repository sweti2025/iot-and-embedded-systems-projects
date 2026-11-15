// ============================================================
// PROVENANCE: Official MbedO task reference code
// (source: tarcin00001-cloud/mbedo-docs). Included for
// documentation only - this is NOT Sweti Yadav's own
// completed project sketch. See the root README.
// ============================================================

#include <Wire.h>
#include <DHT.h>
#include <Adafruit_BMP085.h>
#include <LiquidCrystal_I2C.h>

#define DHTPIN 12
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);
Adafruit_BMP085 bmp;
LiquidCrystal_I2C lcd(0x27, 16, 2);

unsigned long lastPageSwitch = 0;
int currentPage = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);

  // Initialize I2C and peripherals
  Wire.begin();
  dht.begin();

  if (!bmp.begin()) {
    Serial.println("Could not find BMP180 sensor!");
  } else {
    Serial.println("BMP180 initialized.");
  }

  lcd.init();
  lcd.backlight();
  lcd.print("ENV HUD Active");
  delay(1500);
  lcd.clear();
}

void loop() {
  unsigned long currentTime = millis();

  // Cycle the page display every 2000 milliseconds
  if (currentTime - lastPageSwitch >= 2000) {
    currentPage = 1 - currentPage; // Toggle between 0 and 1
    lcd.clear();

    if (currentPage == 0) {
      // Screen 1: Temp & Humidity
      float temp = dht.readTemperature();
      float hum = dht.readHumidity();

      lcd.setCursor(0, 0);
      lcd.print("Temp: ");
      lcd.print(temp, 1);
      lcd.print(" C");

      lcd.setCursor(0, 1);
      lcd.print("Humidity: ");
      lcd.print(hum, 1);
      lcd.print(" %");

      Serial.print("DHT Temp: "); Serial.print(temp);
      Serial.print(" C | Hum: "); Serial.print(hum);
      Serial.println(" %");
    } else {
      // Screen 2: Barometric Pressure & Altitude
      float pressure = bmp.readPressure() / 100.0; // Convert Pa to hPa
      float altitude = bmp.readAltitude();

      lcd.setCursor(0, 0);
      lcd.print("Pres: ");
      lcd.print(pressure, 1);
      lcd.print(" hPa");

      lcd.setCursor(0, 1);
      lcd.print("Altitude: ");
      lcd.print(altitude, 1);
      lcd.print(" m");

      Serial.print("BMP Pressure: "); Serial.print(pressure);
      Serial.print(" hPa | Alt: "); Serial.print(altitude);
      Serial.println(" m");
    }

    lastPageSwitch = currentTime;
  }
  
  delay(10); // Maintain short loop execution
}
