// Arduino Uno (atmega328p, 5V)

#include <DHT.h>

int mq2Pin = A0;
int greenLED = 8;
int yellowLED = 9;
int redLED = 10;
DHT dht(2, DHT11);

void setup() {
  dht.begin();
  Serial.begin(9600);
  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);
}

void loop() {
  float temperature = dht.readTemperature();
  int gasValue = analogRead(mq2Pin);
  boolean heatAlert = temperature > 35;
  boolean gasAlert = gasValue > 500;
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print(" C  ");
  Serial.print("Gas: ");
  Serial.println(gasValue);
  if (heatAlert && gasAlert) {
    digitalWrite(greenLED, HIGH);
    digitalWrite(yellowLED, HIGH);
    digitalWrite(redLED, HIGH);
    Serial.println("EVACUATE IMMEDIATELY!");
  } else if (heatAlert) {
    digitalWrite(greenLED, LOW);
    digitalWrite(yellowLED, HIGH);
    digitalWrite(redLED, LOW);
    Serial.println("HIGH TEMPERATURE WARNING");
  } else if (gasAlert) {
    digitalWrite(greenLED, LOW);
    digitalWrite(yellowLED, LOW);
    digitalWrite(redLED, HIGH);
    Serial.println("GAS ALERT");
  } else {
    digitalWrite(greenLED, HIGH);
    digitalWrite(yellowLED, LOW);
    digitalWrite(redLED, LOW);
    Serial.println("SAFE");
  }
  Serial.println("---------------------");
  delay(2000);
}
