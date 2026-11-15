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

const int rstPin = 9;
const int ssPin = 10;
const int servoPin = 13;
const int mpuAddr = 0x68;

MFRC522 rfid(ssPin, rstPin);
Servo lockServo;
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Master card authorization bytes (e.g. 0x3F, 0x5D, 0x8A, 0xB9)
const byte authB0 = 0x3F;
const byte authB1 = 0x5D;
const byte authB2 = 0x8A;
const byte authB3 = 0xB9;

bool isUnlocked = false;
bool isTampered = false;

// Required global variables for MPU-6050 registers
int16_t Ac_x, Ac_y, Ac_z;
int16_t Gy_x, Gy_y, Gy_z;
int16_t Tmp;

void setup() {
  Serial.begin(115200);
  delay(1000);

  SPI.begin();
  rfid.PCD_Init();
  lockServo.attach(servoPin);
  
  // Set servo to Locked position initially
  lockServo.write(0);

  // Initialize MPU-6050
  Wire.begin();
  Wire.beginTransmission(mpuAddr);
  Wire.write(0x6B); // Wake up register
  Wire.write(0);    // Clear sleep bit
  Wire.endTransmission(true);

  lcd.init();
  lcd.backlight();
  lcd.print("Vault Security");
  delay(1500);
  lcd.clear();
  
  Serial.println("Vault Security System Online");
}

void loop() {
  // Read Accelerometer values from MPU-6050
  Wire.beginTransmission(mpuAddr);
  Wire.write(0x3B); // Starting register for accelerometer
  Wire.endTransmission(false);
  Wire.requestFrom(mpuAddr, 14, true);

  Ac_x = Wire.read() << 8 | Wire.read();
  Ac_y = Wire.read() << 8 | Wire.read();
  Ac_z = Wire.read() << 8 | Wire.read();
  Tmp  = Wire.read() << 8 | Wire.read();
  Gy_x = Wire.read() << 8 | Wire.read();
  Gy_y = Wire.read() << 8 | Wire.read();
  Gy_z = Wire.read() << 8 | Wire.read();

  // Tamper detection: check if vault is tilted while locked
  if (!isUnlocked && !isTampered) {
    if (abs(Ac_x) > 4000 || abs(Ac_y) > 4000) {
      isTampered = true;
      Serial.println("ALERT: Vault Tampered / Tilted!");
    }
  }

  // Handle security states
  if (isTampered) {
    lockServo.write(0); // Force locked deadbolt
    
    lcd.setCursor(0, 0);
    lcd.print("VAULT TAMPERED! ");
    lcd.setCursor(0, 1);
    lcd.print("ALARM LOCKED    ");
  } else if (isUnlocked) {
    lockServo.write(90); // Rotate servo to release lock
    
    lcd.setCursor(0, 0);
    lcd.print("Vault Open      ");
    lcd.setCursor(0, 1);
    lcd.print("Access Granted  ");
  } else {
    lockServo.write(0); // Keep locked
    
    lcd.setCursor(0, 0);
    lcd.print("Scan RFID Card  ");
    lcd.setCursor(0, 1);
    lcd.print("Vault Guarded   ");

    // Scan for card attempts
    if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {
      byte b0 = rfid.uid.uidByte[0];
      byte b1 = rfid.uid.uidByte[1];
      byte b2 = rfid.uid.uidByte[2];
      byte b3 = rfid.uid.uidByte[3];

      if (b0 == authB0 && b1 == authB1 && b2 == authB2 && b3 == authB3) {
        isUnlocked = true;
        Serial.println("Authorized Access Granted.");
        lcd.clear();
      } else {
        Serial.println("Unauthorized Card Attempt!");
        
        lcd.setCursor(0, 0);
        lcd.print("Access Denied   ");
        delay(1500);
        lcd.clear();
      }
      rfid.PICC_HaltA();
    }
  }

  // Reset console input parser
  if (Serial.available()) {
    char cmd = Serial.read();
    if (cmd == 'r' || cmd == 'R') {
      isTampered = false;
      isUnlocked = false;
      Serial.println("Vault Alarm Reset Successful.");
      lcd.clear();
    }
  }

  delay(200);
}
