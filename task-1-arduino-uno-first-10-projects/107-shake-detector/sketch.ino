// ============================================================
// PROVENANCE: Official MbedO task reference code
// (source: tarcin00001-cloud/mbedo-docs). Included for
// documentation only - this is NOT Sweti Yadav's own
// completed project sketch. See the root README.
// ============================================================

#include <Wire.h>

const int MPU_ADDR       = 0x68;
const int LED_PIN        = 7;
const int BUZZER_PIN     = 8;

// Shake threshold in raw units — ~2g lateral acceleration
const int SHAKE_THRESHOLD = 8000;

int16_t Ac_x, Ac_y, Ac_z;

void setup() {
  Serial.begin(9600);
  Wire.begin();

  // Wake up MPU-6050
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);

  pinMode(LED_PIN,    OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(LED_PIN,    LOW);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.println("Shake Detector Ready");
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

  bool shakeX = (Ac_x > SHAKE_THRESHOLD || Ac_x < -SHAKE_THRESHOLD);
  bool shakeY = (Ac_y > SHAKE_THRESHOLD || Ac_y < -SHAKE_THRESHOLD);

  if (shakeX || shakeY) {
    Serial.println(" | SHAKE DETECTED!");

    digitalWrite(LED_PIN, HIGH);
    tone(BUZZER_PIN, 1500, 200);
    delay(300);
    digitalWrite(LED_PIN, LOW);
    noTone(BUZZER_PIN);
  } else {
    Serial.println(" | Stable");
    digitalWrite(LED_PIN,    LOW);
    noTone(BUZZER_PIN);
  }

  delay(100);
}
