#include "DHT.h"

DHT dht_3(3,DHT11);


void setup() {
  Serial.begin(9600);
  pinMode(2, INPUT);
  pinMode(4, INPUT);
  dht_3.begin();


}

void loop() {
    int mq135 = analogRead(A0);
    int flame = digitalRead(2);
    int sound = digitalRead(4);
    float temp = dht_3.readTemperature();
    if (flame == LOW) {
      Serial.println("EVENT: FIRE DETECTED (Flame Sensor)");
    } else if (mq135 > 400) {
      Serial.println("EVENT: AIR POLLUTION DETECTED (MQ-135)");
    } else if (temp > 35) {
      Serial.println("EVENT: HIGH TEMPERATURE (DHT11)");
    } else if (sound == HIGH) {
      Serial.println("EVENT: SOUND DETECTED (Sound Sensor)");
    }
    delay(1000);

}
