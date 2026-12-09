  int ldrValue = 0;
  int soundValue = 0;
  int tempValue = 0;
  long ldrStartTime = 0;
  long soundStartTime = 0;
  long tempStartTime = 0;
  long ldrBlinkTime = 0;
  long soundBlinkTime = 0;
  long tempBlinkTime = 0;
  boolean ldrFault = LOW;
  boolean soundFault = LOW;
  boolean tempFault = LOW;
  boolean ldrLedState = LOW;
  boolean soundLedState = LOW;
  boolean tempLedState = LOW;
  long currentTime = 0;
  long faultDelay = 10000;
  long blinkDelay = 500;


void setup() {
  Serial.begin(9600);
  pinMode(8, OUTPUT);
  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
    digitalWrite(8, LOW);
  digitalWrite(9, LOW);
  digitalWrite(10, LOW);
  Serial.println("SafeGuard System Started");

}

void loop() {
    currentTime = millis();
    ldrValue = analogRead(A0);
    soundValue = analogRead(A1);
    tempValue = analogRead(A2);
    if (ldrValue == 0 || ldrValue == 1023) {
      if (ldrStartTime == 0) {
        ldrStartTime = currentTime;
      }
      if (currentTime - ldrStartTime >= faultDelay) {
        if (ldrFault == LOW) {
          ldrFault = HIGH;
          Serial.println("SENSOR FAULT: LDR");
        }
      }
    } else {
      ldrStartTime = 0;
      if (ldrFault == HIGH) {
        ldrFault = LOW;
        Serial.println("LDR SENSOR RECOVERED");
      }
      ldrLedState = LOW;
      digitalWrite(8, LOW);
    }
    if (ldrFault == HIGH) {
      if (currentTime - ldrBlinkTime >= blinkDelay) {
        ldrBlinkTime = currentTime;
        if (ldrLedState == HIGH) {
          ldrLedState = LOW;
        } else {
          ldrLedState = HIGH;
        }
        digitalWrite(8, ldrLedState);
      }
    }
    if (soundValue == 0 || soundValue == 1023) {
      if (soundStartTime == 0) {
        soundStartTime = currentTime;
      }
      if (currentTime - soundStartTime >= faultDelay) {
        if (soundFault == LOW) {
          soundFault = HIGH;
          Serial.println("SENSOR FAULT: SOUND");
        }
      }
    } else {
      soundStartTime = 0;
      if (soundFault == HIGH) {
        soundFault = LOW;
        Serial.println("SOUND SENSOR RECOVERED");
      }
      soundLedState = LOW;
      digitalWrite(9, LOW);
    }
    if (soundFault == HIGH) {
      if (currentTime - soundBlinkTime >= blinkDelay) {
        soundBlinkTime = currentTime;
        if (soundLedState == HIGH) {
          soundLedState = LOW;
        } else {
          soundLedState = HIGH;
        }
        digitalWrite(9, soundLedState);
      }
    }
    if (tempValue == 0 || tempValue == 1023) {
      if (tempStartTime == 0) {
        tempStartTime = currentTime;
      }
      if (currentTime - tempStartTime >= faultDelay) {
        if (tempFault == LOW) {
          tempFault = HIGH;
          Serial.println("SENSOR FAULT: TEMPERATURE");
        }
      }
    } else {
      tempStartTime = 0;
      if (tempFault == HIGH) {
        tempFault = LOW;
        Serial.println("TEMPERATURE SENSOR RECOVERED");
      }
      tempLedState = LOW;
      digitalWrite(10, LOW);
    }
    if (tempFault == HIGH) {
      if (currentTime - tempBlinkTime >= blinkDelay) {
        tempBlinkTime = currentTime;
        if (tempLedState == HIGH) {
          tempLedState = LOW;
        } else {
          tempLedState = HIGH;
        }
        digitalWrite(10, tempLedState);
      }
    }

}
