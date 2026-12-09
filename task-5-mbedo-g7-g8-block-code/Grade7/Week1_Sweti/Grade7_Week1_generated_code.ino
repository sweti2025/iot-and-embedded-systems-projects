// Arduino Uno (atmega328p, 5V)

int mq2Pin = A0;
int mq135Pin = A1;
int greenLED = 8;
int yellowLED = 9;
int redLED = 10;
int blueLED = 11;
int buzzer = 12;

void setup() {
  Serial.begin(9600);
  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(blueLED, OUTPUT);
  pinMode(buzzer, OUTPUT);
}

void loop() {
  int mq2Value = analogRead(mq2Pin);
  int mq135Value = analogRead(mq135Pin);
  Serial.print("MQ2: ");
  Serial.print(mq2Value);
  Serial.print("  MQ135: ");
  Serial.println(mq135Value);
  boolean mq2Alert = mq2Value > 500;
  boolean mq135Alert = mq135Value > 500;
  if (mq2Alert) {
    digitalWrite(redLED, HIGH);
    digitalWrite(greenLED, LOW);
  } else {
    digitalWrite(redLED, LOW);
    digitalWrite(greenLED, HIGH);
  }
  if (mq135Alert) {
    digitalWrite(blueLED, HIGH);
    digitalWrite(yellowLED, LOW);
  } else {
    digitalWrite(blueLED, LOW);
    digitalWrite(yellowLED, HIGH);
  }
  if (mq2Alert || mq135Alert) {
    digitalWrite(buzzer, HIGH);
  } else {
    digitalWrite(buzzer, LOW);
  }
  delay(1000);
}
