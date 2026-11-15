// ============================================================
// PROVENANCE: Official MbedO task reference code
// (source: tarcin00001-cloud/mbedo-docs). Included for
// documentation only - this is NOT Sweti Yadav's own
// completed project sketch. See the root README.
// ============================================================

#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const int RST_PIN   = 9;
const int SS_PIN    = 10;
const int SERVO_PIN = 6;

MFRC522 rfid(SS_PIN, RST_PIN);
Servo gateServo;
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Authorized UIDs
byte authorizedUIDs[][4] = {
  {0xDE, 0xAD, 0xBE, 0xEF},
  {0x01, 0x23, 0x45, 0x67}
};
const int AUTH_COUNT = sizeof(authorizedUIDs) / sizeof(authorizedUIDs[0]);

bool isAuthorized(byte *uid, byte uidSize) {
  if (uidSize != 4) return false;
  for (int i = 0; i < AUTH_COUNT; i++) {
    bool match = true;
    for (int j = 0; j < 4; j++) {
      if (uid[j] != authorizedUIDs[i][j]) { match = false; break; }
    }
    if (match) return true;
  }
  return false;
}

void setLCDStatus(const char* line1, const char* line2) {
  lcd.setCursor(0, 0); lcd.print(line1); lcd.print("                ");
  lcd.setCursor(0, 1); lcd.print(line2); lcd.print("                ");
}

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();
  
  gateServo.attach(SERVO_PIN);
  gateServo.write(0); // Start locked
  
  lcd.init();
  lcd.backlight();
  setLCDStatus("Door: LOCKED    ", "Scan card...    ");
  
  Serial.println("RFID Servo Gate Ready. Scan a card...");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) return;
  
  Serial.print("Card UID: ");
  for (byte i = 0; i < rfid.uid.size; i++) {
    Serial.print(rfid.uid.uidByte[i], HEX); Serial.print(" ");
  }
  Serial.println();
  
  if (isAuthorized(rfid.uid.uidByte, rfid.uid.size)) {
    Serial.println("-> ACCESS GRANTED. Opening gate...");
    setLCDStatus("Door: OPEN      ", "GRANTED         ");
    
    // Open gate (0 -> 90 degrees)
    for (int pos = 0; pos <= 90; pos += 5) {
      gateServo.write(pos);
      delay(20);
    }
    
    delay(3000); // Hold open for 3 seconds
    
    Serial.println("-> Closing gate.");
    
    // Close gate (90 -> 0 degrees)
    for (int pos = 90; pos >= 0; pos -= 5) {
      gateServo.write(pos);
      delay(20);
    }
    
    setLCDStatus("Door: LOCKED    ", "Scan card...    ");
    
  } else {
    Serial.println("-> ACCESS DENIED.");
    setLCDStatus("Door: LOCKED    ", "DENIED          ");
    delay(2000);
    setLCDStatus("Door: LOCKED    ", "Scan card...    ");
  }
  
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  delay(500);
}
