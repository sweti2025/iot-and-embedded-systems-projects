// Arduino Uno (atmega328p, 5V)

int mq2Pin = A0;
int soundPin = A1;
int greenLED = 8;
int redLED = 9;
int buzzer = 10;

void setup() {
  Serial.begin(9600);
  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(buzzer, OUTPUT);
}

void loop() {
  int gasValue = analogRead(mq2Pin);
  int soundValue = analogRead(soundPin);
  Serial.print("Gas: ");
  Serial.print(gasValue);
  Serial.print("  Sound: ");
  Serial.println(soundValue);
  boolean gasDetected = gasValue > 500;
  if (gasDetected) {
    digitalWrite(greenLED, LOW);
    digitalWrite(redLED, HIGH);
    int buzzerLevel = map(soundValue, 0, 1023, 80, 255);
    analogWrite(buzzer, buzzerLevel);
    Serial.println("GAS ALERT!");
  } else {
    digitalWrite(greenLED, HIGH);
    digitalWrite(redLED, LOW);
    analogWrite(buzzer, 0);
    Serial.println("SAFE");
  }
  delay(500);
}
