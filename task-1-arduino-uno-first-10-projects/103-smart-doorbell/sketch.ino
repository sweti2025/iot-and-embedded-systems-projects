// ============================================================
// PROVENANCE: Official MbedO task reference code
// (source: tarcin00001-cloud/mbedo-docs). Included for
// documentation only - this is NOT Sweti Yadav's own
// completed project sketch. See the root README.
// ============================================================

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const int PIR_PIN    = 2;
const int BUZZER_PIN = 8;

LiquidCrystal_I2C lcd(0x27, 16, 2);

bool showingAlert = false;
int  alertCountdown = 0;

void setup() {
  Serial.begin(9600);
  pinMode(PIR_PIN,    INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Smart Doorbell");
  lcd.setCursor(0, 1);
  lcd.print("Initialising...");
  delay(2000);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Awaiting visitor");

  Serial.println("Smart Doorbell Ready");
}

void loop() {
  int motion = digitalRead(PIR_PIN);

  if (motion == HIGH && !showingAlert) {
    showingAlert   = true;
    alertCountdown = 6; // 6 x 500 ms = 3 seconds

    // Play doorbell: ding
    tone(BUZZER_PIN, 1047, 400);
    delay(450);
    // dong
    tone(BUZZER_PIN, 784, 600);
    delay(650);
    noTone(BUZZER_PIN);

    long seconds = millis() / 1000;

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Visitor Detected");
    lcd.setCursor(0, 1);
    lcd.print("At: ");
    lcd.print(seconds);
    lcd.print("s      ");

    Serial.print("Visitor Detected at ");
    Serial.print(seconds);
    Serial.println("s");
  }

  if (showingAlert) {
    alertCountdown--;
    if (alertCountdown <= 0) {
      showingAlert = false;
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Awaiting visitor");
      Serial.println("Doorbell idle");
    }
  }

  delay(500);
}
