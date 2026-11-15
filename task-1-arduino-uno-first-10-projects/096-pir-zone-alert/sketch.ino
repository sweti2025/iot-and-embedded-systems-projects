// ============================================================
// PROVENANCE: Official MbedO task reference code
// (source: tarcin00001-cloud/mbedo-docs). Included for
// documentation only - this is NOT Sweti Yadav's own
// completed project sketch. See the root README.
// ============================================================

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Zone configuration
const int ZONE_COUNT = 3;
const int PIR_PINS[ZONE_COUNT]   = {2, 3, 4};
const int ZONE_TONES[ZONE_COUNT] = {900, 1100, 700}; // Hz per zone
const char* ZONE_NAMES[ZONE_COUNT] = {
  "Front Door ",
  "Back Door  ",
  "Side Window"
};

const int BUZ_PIN = 8;

LiquidCrystal_I2C lcd(0x27, 16, 2);

unsigned long lastTriggerTime = 0;
const unsigned long COOLDOWN_MS = 3000; // 3 second cooldown per zone

void setup() {
  Serial.begin(9600);
  
  for (int i = 0; i < ZONE_COUNT; i++) {
    pinMode(PIR_PINS[i], INPUT);
  }
  pinMode(BUZ_PIN, OUTPUT);
  
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0); lcd.print("PIR Zone Monitor");
  lcd.setCursor(0, 1); lcd.print("All Zones Clear ");
  
  Serial.println("PIR Zone Alert System Active");
  Serial.println("Zones: Front Door | Back Door | Side Window");
}

void loop() {
  unsigned long now = millis();
  
  // Check all zones
  for (int i = 0; i < ZONE_COUNT; i++) {
    if (digitalRead(PIR_PINS[i]) == HIGH) {
      // Cooldown guard: skip if triggered recently
      if (now - lastTriggerTime < COOLDOWN_MS) continue;
      
      lastTriggerTime = now;
      
      Serial.print("[t=");
      Serial.print(now / 1000);
      Serial.print("s] Motion in Zone ");
      Serial.print(i + 1);
      Serial.print(": ");
      Serial.println(ZONE_NAMES[i]);
      
      // Update LCD with zone info
      lcd.setCursor(0, 0);
      lcd.print("Motion Detected!");
      lcd.setCursor(0, 1);
      lcd.print(ZONE_NAMES[i]);
      lcd.print("     ");
      
      // Zone-specific buzzer alert
      tone(BUZ_PIN, ZONE_TONES[i], 400);
      delay(500);
      tone(BUZ_PIN, ZONE_TONES[i] + 200, 200);
      delay(300);
      noTone(BUZ_PIN);
      
      // Return LCD to standby after display
      delay(2000);
      lcd.setCursor(0, 0); lcd.print("PIR Zone Monitor");
      lcd.setCursor(0, 1); lcd.print("All Zones Clear ");
      
      break; // Handle one zone trigger per loop cycle
    }
  }
  
  delay(100); // Polling rate
}
