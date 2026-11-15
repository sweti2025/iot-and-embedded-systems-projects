// ============================================================
// PROVENANCE: Official MbedO task reference code
// (source: tarcin00001-cloud/mbedo-docs). Included for
// documentation only - this is NOT Sweti Yadav's own
// completed project sketch. See the root README.
// ============================================================

// DC Motor PID Speed Controller - VEGA ARIES v3
const int ENA_PIN = 9;
const int IN1_PIN = 7;
const int IN2_PIN = 8;
const int ENCODER_A = 14;
const int ENCODER_B = 15;

int lastEncoderA = LOW;
long pulseCount = 0;
unsigned long lastTime = 0;
float targetRPM = 120.0;
float currentRPM = 0.0;

// PID Tuning Parameters
float Kp = 1.5;
float Ki = 0.8;
float Kd = 0.1;

float integral = 0.0;
float lastError = 0.0;
int pwmOutput = 0;

void setup() {
  Serial.begin(115200);
  pinMode(ENA_PIN, OUTPUT);
  pinMode(IN1_PIN, OUTPUT);
  pinMode(IN2_PIN, OUTPUT);
  pinMode(ENCODER_A, INPUT);
  pinMode(ENCODER_B, INPUT);

  // Set motor to spin forward
  digitalWrite(IN1_PIN, HIGH);
  digitalWrite(IN2_PIN, LOW);

  lastEncoderA = digitalRead(ENCODER_A);
  lastTime = millis();
}

void loop() {
  int stateA = digitalRead(ENCODER_A);
  
  // Detect state change on Encoder A
  if (stateA != lastEncoderA) {
    if (stateA == HIGH) {
      int stateB = digitalRead(ENCODER_B);
      if (stateB == LOW) {
        pulseCount = pulseCount + 1;
      } else {
        pulseCount = pulseCount - 1;
      }
    }
    lastEncoderA = stateA;
  }

  unsigned long currentTime = millis();
  unsigned long elapsed = currentTime - lastTime;

  // Calculate and regulate speed every 100ms
  if (elapsed >= 100) {
    // RPM calculation assuming 20 pulses per revolution
    float pulsesPerSec = (float)pulseCount / (float)elapsed * 1000.0;
    currentRPM = (pulsesPerSec * 60.0) / 20.0;
    pulseCount = 0;
    lastTime = currentTime;

    // PID Calculations
    float error = targetRPM - currentRPM;
    integral = integral + (error * ((float)elapsed / 1000.0));
    float derivative = (error - lastError) / ((float)elapsed / 1000.0);
    lastError = error;

    float pidVal = (Kp * error) + (Ki * integral) + (Kd * derivative);
    pwmOutput = (int)pidVal;

    // Constrain PWM output to 8-bit limit
    if (pwmOutput < 0) {
      pwmOutput = 0;
    }
    if (pwmOutput > 255) {
      pwmOutput = 255;
    }

    analogWrite(ENA_PIN, pwmOutput);

    Serial.print("Target: ");
    Serial.print(targetRPM);
    Serial.print(" RPM | Actual: ");
    Serial.print(currentRPM);
    Serial.print(" RPM | PWM Output: ");
    Serial.println(pwmOutput);
  }
}
