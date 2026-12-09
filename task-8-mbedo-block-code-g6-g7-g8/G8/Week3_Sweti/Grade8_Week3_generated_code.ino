// Arduino Uno (atmega328p, 5V)

const int smokePin = A0;
const int pulsePin = A1;
const int greenLED = 2;
const int redLED = 3;

void setup() {
  Serial.begin(9600);
  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);
}

void loop() {
  int smokeValue = analogRead(smokePin);
  int pulseValue = analogRead(pulsePin);
  int bpm = map(pulseValue, 0, 1023, 60, 140);
  Serial.print("Smoke: ");
  Serial.print(smokeValue);
  Serial.print(" | BPM: ");
  Serial.println(bpm);
  if (smokeValue > 400 && bpm > 100) {
    digitalWrite(redLED, HIGH);
    digitalWrite(greenLED, LOW);
    Serial.println("STRESS ALERT - Possible Panic From Smoke!");
  } else {
    digitalWrite(redLED, LOW);
    digitalWrite(greenLED, HIGH);
    Serial.println("NORMAL CONDITION");
  }
  delay(1000);
}
