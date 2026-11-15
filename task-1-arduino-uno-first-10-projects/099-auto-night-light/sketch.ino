// ============================================================
// PROVENANCE: Official MbedO task reference code
// (source: tarcin00001-cloud/mbedo-docs). Included for
// documentation only - this is NOT Sweti Yadav's own
// completed project sketch. See the root README.
// ============================================================

const int LDR_PIN   = A0;
const int PIR_PIN   = 2;
const int RELAY_PIN = 7;
const int LED_PIN   = 8;

// Light threshold: readings above this value are considered "dark"
const int DARK_THRESHOLD = 600;

void setup() {
  Serial.begin(9600);
  pinMode(PIR_PIN,   INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(LED_PIN,   OUTPUT);
  digitalWrite(RELAY_PIN, LOW);
  digitalWrite(LED_PIN,   LOW);
  Serial.println("Auto Night Light Ready");
}

void loop() {
  int lightLevel = analogRead(LDR_PIN);
  int motion     = digitalRead(PIR_PIN);

  bool isDark    = (lightLevel > DARK_THRESHOLD);
  bool hasMotion = (motion == HIGH);

  Serial.print("Light: ");
  Serial.print(lightLevel);
  Serial.print(" | Motion: ");
  Serial.print(hasMotion ? "YES" : "NO");
  Serial.print(" | Relay: ");

  if (isDark && hasMotion) {
    digitalWrite(RELAY_PIN, HIGH);
    digitalWrite(LED_PIN,   HIGH);
    Serial.println("ON");
  } else {
    digitalWrite(RELAY_PIN, LOW);
    digitalWrite(LED_PIN,   LOW);
    Serial.println("OFF");
  }

  delay(500);
}
