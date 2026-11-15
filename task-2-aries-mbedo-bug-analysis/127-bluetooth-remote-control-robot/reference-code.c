// ============================================================
// PROVENANCE: Official MbedO task reference code
// (source: tarcin00001-cloud/mbedo-docs). Included for
// documentation only - this is NOT Sweti Yadav's own
// completed project sketch. See the root README.
// ============================================================

// Bluetooth Remote Control Robot - VEGA ARIES v3
const int IN1 = 14; // Left Motor Forward
const int IN2 = 15; // Left Motor Backward
const int IN3 = 13; // Right Motor Forward
const int IN4 = 12; // Right Motor Backward

void setup() {
  // Configure motor control pins as outputs
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Stop motors initially
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  // Initialize primary USB Serial for local monitoring
  Serial.begin(9600);
  
  // Initialize secondary Hardware Serial2 for Bluetooth module
  Serial2.begin(9600);

  Serial.println("Bluetooth Control Robot online. Waiting for commands...");
  Serial2.println("Robot Online. Send F, B, L, R, or S.");
}

void loop() {
  // Check if data is available from the Bluetooth module
  if (Serial2.available() > 0) {
    // Read the incoming character command
    char cmd = Serial2.read();
    
    // Mirror to USB monitor
    Serial.print("Received Command: ");
    Serial.println(cmd);

    // Process commands
    if (cmd == 'F' || cmd == 'f') {
      // Move Forward
      Serial2.println("Action: Forward");
      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, HIGH);
      digitalWrite(IN4, LOW);
    } 
    else if (cmd == 'B' || cmd == 'b') {
      // Move Backward
      Serial2.println("Action: Backward");
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, HIGH);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, HIGH);
    } 
    else if (cmd == 'L' || cmd == 'l') {
      // Spin Turn Left
      Serial2.println("Action: Turn Left");
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, HIGH);
      digitalWrite(IN3, HIGH);
      digitalWrite(IN4, LOW);
    } 
    else if (cmd == 'R' || cmd == 'r') {
      // Spin Turn Right
      Serial2.println("Action: Turn Right");
      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, HIGH);
    } 
    else if (cmd == 'S' || cmd == 's') {
      // Stop
      Serial2.println("Action: Stop");
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, LOW);
    }
    else {
      // Unknown command
      Serial2.print("Unknown command: ");
      Serial2.println(cmd);
    }
  }
  
  delay(50); // Small delay to prevent CPU spinning
}
