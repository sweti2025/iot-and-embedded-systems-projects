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
const int BUZ_PIN   = 8;

// Authorized locker UID — update to match your card
const byte AUTH_B0 = 0xDE;
const byte AUTH_B1 = 0xAD;
const byte AUTH_B2 = 0xBE;
const byte AUTH_B3 = 0xEF;

MFRC522 rfid(SS_PIN, RST_PIN);
Servo lockerServo;
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();

  lockerServo.attach(SERVO_PIN);
  lockerServo.write(0); // Start locked

  pinMode(BUZ_PIN, OUTPUT);
  noTone(BUZ_PIN);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Locker System   ");
  lcd.setCursor(0, 1);
  lcd.print("Starting...     ");
  delay(1500);

  lcd.setCursor(0, 0);
  lcd.print("LOCKED          ");
  lcd.setCursor(0, 1);
  lcd.print("Scan card...    ");

  Serial.println("Locker System Ready. Scan your card...");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) return;

  byte b0 = rfid.uid.uidByte[0];
  byte b1 = rfid.uid.uidByte[1];
  byte b2 = rfid.uid.uidByte[2];
  byte b3 = rfid.uid.uidByte[3];

  Serial.print("UID: ");
  Serial.print(b0, HEX); Serial.print(" ");
  Serial.print(b1, HEX); Serial.print(" ");
  Serial.print(b2, HEX); Serial.print(" ");
  Serial.println(b3, HEX);

  if (b0 == AUTH_B0 && b1 == AUTH_B1 && b2 == AUTH_B2 && b3 == AUTH_B3) {

    // UNLOCK
    Serial.println("-> UNLOCKED");

    lcd.setCursor(0, 0);
    lcd.print("UNLOCKED        ");
    lcd.setCursor(0, 1);
    lcd.print(b0, HEX); lcd.print(" ");
    lcd.print(b1, HEX); lcd.print(" ");
    lcd.print(b2, HEX); lcd.print(" ");
    lcd.print(b3, HEX); lcd.print("    ");

    lockerServo.write(90); // Open latch

    tone(BUZ_PIN, 1200, 120);
    delay(200);
    noTone(BUZ_PIN);

    delay(3000); // Locker stays open 3 seconds

    lockerServo.write(0); // Re-lock
    Serial.println("-> Re-locked.");

    lcd.setCursor(0, 0);
    lcd.print("LOCKED          ");
    lcd.setCursor(0, 1);
    lcd.print("Scan card...    ");

  } else {

    // DENIED
    Serial.println("-> DENIED");

    lcd.setCursor(0, 0);
    lcd.print("DENIED          ");
    lcd.setCursor(0, 1);
    lcd.print("Wrong card      ");

    tone(BUZ_PIN, 400, 500);
    delay(600);
    noTone(BUZ_PIN);

    delay(1500);

    lcd.setCursor(0, 0);
    lcd.print("LOCKED          ");
    lcd.setCursor(0, 1);
    lcd.print("Scan card...    ");
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  delay(500);
}
