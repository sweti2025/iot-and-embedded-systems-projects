// ============================================================
// PROVENANCE: Official MbedO task reference code
// (source: tarcin00001-cloud/mbedo-docs). Included for
// documentation only - this is NOT Sweti Yadav's own
// completed project sketch. See the root README.
// ============================================================

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const int RAIN_PIN = A0;
const int WIND_PIN = A1;

// LED bar graph pins (low -> high wind intensity)
const int LED_PINS[] = {3, 4, 5, 6};
const int LED_COUNT   = 4;

LiquidCrystal_I2C lcd(0x27, 16, 2);

void updateLEDBar(int activeLEDs) {
  for (int i = 0; i < LED_COUNT; i++) {
    digitalWrite(LED_PINS[i], i < activeLEDs ? HIGH : LOW);
  }
}

void setup() {
  Serial.begin(9600);
  
  for (int i = 0; i < LED_COUNT; i++) {
    pinMode(LED_PINS[i], OUTPUT);
    digitalWrite(LED_PINS[i], LOW);
  }
  
  lcd.init();
  lcd.backlight();
  lcd.print("Rain & Wind Sim");
  delay(1500);
  lcd.clear();
  
  Serial.println("Rain and Wind Station Active");
}

void loop() {
  int rainRaw = analogRead(RAIN_PIN);
  int windRaw = analogRead(WIND_PIN);
  
  // Scale 0-1023 ADC range to engineering units
  int rainMM = map(rainRaw, 0, 1023, 0, 100);  // 0-100 mm/hr
  int windKMH = map(windRaw, 0, 1023, 0, 120); // 0-120 km/h
  
  Serial.print("Rain: "); Serial.print(rainMM);
  Serial.print(" mm/hr | Wind: "); Serial.print(windKMH);
  Serial.println(" km/h");
  
  // Update LCD
  lcd.setCursor(0, 0);
  lcd.print("Rain:");
  lcd.print(rainMM);
  lcd.print("mm/hr   ");
  
  lcd.setCursor(0, 1);
  lcd.print("Wind:");
  lcd.print(windKMH);
  lcd.print("km/h   ");
  
  // Determine LED bar level based on wind speed
  int activeLEDs;
  if (windKMH < 20) {
    activeLEDs = 0; // Calm
  } else if (windKMH < 50) {
    activeLEDs = 1; // Light Breeze
  } else if (windKMH < 80) {
    activeLEDs = 2; // Breezy
  } else if (windKMH < 100) {
    activeLEDs = 3; // Windy
  } else {
    activeLEDs = 4; // Stormy
  }
  
  updateLEDBar(activeLEDs);
  
  delay(300); // ~3 Hz refresh
}
