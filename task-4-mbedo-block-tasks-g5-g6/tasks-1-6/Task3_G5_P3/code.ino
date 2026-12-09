// Arduino Uno (atmega328p, 5V)

#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

int temp = 0;
int hum = 0;
int motion = 0;
int lightValue = 0;
int distance = 0;

DHT dht(2, DHT11);
LiquidCrystal_I2C lcd(0x27, 16, 2);

long readUltrasonicDistance(int triggerPin, int echoPin) {
  digitalWrite(triggerPin, LOW);
  delayMicroseconds(2);
  digitalWrite(triggerPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(triggerPin, LOW);
  long duration = pulseIn(echoPin, HIGH);
  return duration * 0.034 / 2;
}

void setup() {
  dht.begin();
  pinMode(3, INPUT);
  pinMode(4, OUTPUT);
  pinMode(5, INPUT);
  lcd.init();
  lcd.backlight();
  Serial.begin(9600);
  // LCD initialized in setup()
  lcd.setCursor(0, 0);
  lcd.print("Sensor System");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");
  delay(2000);
  lcd.clear();
}

void loop() {
  temp = dht.readTemperature();
  hum = dht.readHumidity();
  motion = (digitalRead(3) == HIGH);
  lightValue = analogRead(A0);
  distance = readUltrasonicDistance(4, 5);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temp);
  lcd.print("C H:");
  lcd.print(hum);
  lcd.setCursor(0, 1);
  lcd.print("D:");
  lcd.print(distance);
  lcd.print("cm L:");
  lcd.print(lightValue);
  delay(2000);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Motion:");
  if (motion == 1) {
    lcd.print("YES");
  } else {
    lcd.print("NO");
  }
  lcd.setCursor(0, 1);
  lcd.print("Light:");
  lcd.print(lightValue);
  delay(2000);
}