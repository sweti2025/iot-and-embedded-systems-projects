// Arduino Uno (atmega328p, 5V)

int sound = 0;
int light = 0;

void setup() {
  pinMode(8, OUTPUT);
  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
  pinMode(11, OUTPUT);
  pinMode(8, OUTPUT);
  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
  pinMode(11, OUTPUT);
}

void loop() {
  sound = analogRead(A0);
  light = analogRead(A1);
  if (sound > 700 && light > 700) {
    for (int count = 0; count < 3; count++) {
      digitalWrite(9, HIGH);
      digitalWrite(10, HIGH);
      digitalWrite(11, HIGH);
      digitalWrite(8, HIGH);
      delay(300);
      digitalWrite(9, LOW);
      digitalWrite(10, LOW);
      digitalWrite(11, LOW);
      digitalWrite(8, LOW);
      delay(300);
    }
  }
}