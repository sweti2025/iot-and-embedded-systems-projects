// Arduino Uno (atmega328p, 5V)

int mq2Pin = A0;
int flamePin = 2;
int greenLED = 8;
int yellowLED = 9;
int redLED = 10;
int buzzer = 11;

void setup() {
  Serial.begin(9600);
  pinMode(flamePin, INPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(buzzer, OUTPUT);
}

void loop() {
  int gasValue = analogRead(mq2Pin);
  int flameValue = digitalRead(flamePin);
  boolean gasDetected = gasValue > 500;
  boolean flameDetected = flameValue == LOW;
  Serial.print("Gas: ");
  Serial.print(gasValue);
  Serial.print("  Flame: ");
  Serial.println(flameDetected);
  if (gasDetected && flameDetected) {
    digitalWrite(greenLED, LOW);
    digitalWrite(yellowLED, LOW);
    digitalWrite(redLED, HIGH);
    digitalWrite(buzzer, HIGH);
    Serial.println("DANGER: FIRE CONFIRMED!");
  } else if (gasDetected || flameDetected) {
    digitalWrite(greenLED, LOW);
    digitalWrite(yellowLED, HIGH);
    digitalWrite(redLED, LOW);
    digitalWrite(buzzer, LOW);
    Serial.println("WARNING: CHECK AREA");
  } else {
    digitalWrite(greenLED, HIGH);
    digitalWrite(yellowLED, LOW);
    digitalWrite(redLED, LOW);
    digitalWrite(buzzer, LOW);
    Serial.println("SAFE");
  }
  delay(1000);
}
