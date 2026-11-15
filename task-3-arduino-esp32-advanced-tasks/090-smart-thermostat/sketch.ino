// ============================================================
// PROVENANCE: Code written and run by Sweti Yadav during the
// Tarcin IoT & Embedded Systems internship, transcribed from
// her internship Working Document (in this folder). This is
// her own project code, not reference material.
// ============================================================

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

const int DHT_PIN = 4;
const int BTN_UP = 2;
const int BTN_DOWN = 3;
const int RELAY_PIN = 7;
const int DHT_TYPE = DHT22;

float setpoint = 25.0; // Default target temperature in Celsius
int lastUpState = HIGH;
int lastDownState = HIGH;

DHT dht(DHT_PIN, DHT_TYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
 Serial.begin(9600);
 dht.begin();

    pinMode(BTN_UP, INPUT_PULLUP);
    pinMode(BTN_DOWN, INPUT_PULLUP);
    pinMode(RELAY_PIN, OUTPUT);

    digitalWrite(RELAY_PIN, LOW);

    lcd.init();
    lcd.backlight();
    lcd.print("Smart Thermostat");
    delay(1500);
    lcd.clear();

    Serial.println("Smart Thermostat Active");
}

void loop() {
 // Read button states
 int upState = digitalRead(BTN_UP);
 int downState = digitalRead(BTN_DOWN);

    // Adjust setpoint on button press (rising edge detection)
    if (upState == LOW && lastUpState == HIGH) {
      setpoint += 1.0;
      delay(150); // Debounce
    }
    if (downState == LOW && lastDownState == HIGH) {
      setpoint -= 1.0;
      delay(150); // Debounce
    }

    lastUpState = upState;
    lastDownState = downState;

    // Clamp setpoint to sensible range
    setpoint = constrain(setpoint, 10.0, 40.0);

    // Read sensor
    float tempC = dht.readTemperature();
    float humidity = dht.readHumidity();

    if (isnan(tempC) || isnan(humidity)) {
      lcd.setCursor(0, 0);
      lcd.print("Sensor Error! ");
      return;
    }

    Serial.print("Temp: "); Serial.print(tempC);
    Serial.print(" | Set: "); Serial.print(setpoint);
