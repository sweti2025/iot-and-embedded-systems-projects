#include "DHT.h"

DHT dht_3(3,DHT11);


void setup() {
  Serial.begin(9600);
  pinMode(2, INPUT);
  pinMode(4, INPUT);
  dht_3.begin();

  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
  pinMode(11, OUTPUT);
  pinMode(8, OUTPUT);

}

void loop() {
    int flame = digitalRead(2);
    int sound = digitalRead(4);
    int mq135 = analogRead(A1);
    float temp = dht_3.readTemperature();
    digitalWrite(9, LOW);
    digitalWrite(10, LOW);
    digitalWrite(11, LOW);
    digitalWrite(8, LOW);
    if (flame == LOW) {
      digitalWrite(9, HIGH);
      digitalWrite(8, HIGH);
      Serial.println("FIRE DETECTED!");
    } else if (mq135 > 400) {
      digitalWrite(10, HIGH);
      digitalWrite(8, HIGH);
      Serial.println("AIR POLLUTION DETECTED!");
    } else if (temp > 35) {
      digitalWrite(10, HIGH);
      Serial.println("HIGH TEMPERATURE!");
    } else if (sound == HIGH) {
      digitalWrite(11, HIGH);
      Serial.println("SOUND DETECTED!");
    } else {
      Serial.println("SYSTEM NORMAL");
    }
    delay(1000);

}
