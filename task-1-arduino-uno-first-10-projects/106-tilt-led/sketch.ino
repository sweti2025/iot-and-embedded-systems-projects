// ============================================================
// PROVENANCE: Official MbedO task reference code
// (source: tarcin00001-cloud/mbedo-docs). Included for
// documentation only - this is NOT Sweti Yadav's own
// completed project sketch. See the root README.
// ============================================================

#include <Wire.h>

const int MPU_ADDR = 0x68;
const int LED_PIN  = 7;

// When Ac_z drops below this the board is noticeably tilted
const int FLAT_THRESHOLD = 12000;

int16_t Ac_x, Ac_y, Ac_z;

void setup() {
  Serial.begin(9600);
  Wire.begin();

  // Wake up the MPU-6050
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.println("Tilt LED Ready");
}

void loop() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 6, true);

  Ac_x = (Wire.read() << 8) | Wire.read();
  Ac_y = (Wire.read() << 8) | Wire.read();
  Ac_z = (Wire.read() << 8) | Wire.read();

  Serial.print("Ac_x: ");
  Serial.print(Ac_x);
  Serial.print(" | Ac_y: ");
  Serial.print(Ac_y);
  Serial.print(" | Ac_z: ");
  Serial.println(Ac_z);

  if (Ac_z < FLAT_THRESHOLD) {
    digitalWrite(LED_PIN, HIGH);
    Serial.println("Tilted - LED ON");
  } else {
    digitalWrite(LED_PIN, LOW);
    Serial.println("Flat   - LED OFF");
  }

  delay(300);
}
