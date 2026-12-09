// Arduino Uno (atmega328p, 5V)

int rain = 0;
int soil = 0;
int tilt = 0;
int ldr = 0;
int sound = 0;

void setup() {
  pinMode(2, INPUT);
  pinMode(3, INPUT);
  pinMode(4, INPUT);
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);
  pinMode(7, OUTPUT);
  pinMode(8, OUTPUT);
  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
  pinMode(11, OUTPUT);
  Serial.begin(9600);
  pinMode(2, INPUT);
  pinMode(3, INPUT);
  pinMode(4, INPUT);
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);
  pinMode(7, OUTPUT);
  pinMode(8, OUTPUT);
  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
  pinMode(11, OUTPUT);
}

void loop() {
  rain = digitalRead(2);
  soil = digitalRead(3);
  tilt = digitalRead(4);
  ldr = analogRead(A0);
  sound = analogRead(A1);
  Serial.print("Rain: ");
  Serial.print(rain);
  Serial.print("  LDR: ");
  Serial.print(ldr);
  Serial.print("  Sound: ");
  Serial.print(sound);
  Serial.print("  Soil: ");
  Serial.print(soil);
  Serial.print("  Tilt: ");
  Serial.println(tilt);
  digitalWrite(9, rain);
  digitalWrite(10, soil);
  digitalWrite(11, tilt);
  if (ldr < 300) {
    digitalWrite(5, LOW);
    digitalWrite(6, LOW);
    digitalWrite(7, HIGH);
  } else {
    if (ldr < 700) {
      digitalWrite(5, LOW);
      digitalWrite(6, HIGH);
      digitalWrite(7, LOW);
    } else {
      digitalWrite(5, HIGH);
      digitalWrite(6, LOW);
      digitalWrite(7, LOW);
    }
  }
  if (sound > 700) {
    digitalWrite(8, HIGH);
  } else {
    digitalWrite(8, LOW);
  }
  delay(500);
}