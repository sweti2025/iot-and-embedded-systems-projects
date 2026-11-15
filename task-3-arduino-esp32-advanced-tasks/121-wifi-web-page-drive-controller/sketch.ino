// ============================================================
// PROVENANCE: REFERENCE-ONLY per Sweti Yadav's Working
// Document - task 121 used this as reference; her Working
// Document does not record it as her own completed run.
// See the root README and this folder's README.
// ============================================================

// WiFi Web Page Drive Controller (Differential DC motor drive + Keyboard controls)
#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";

// Left Motor Control Pins
const int IN1 = 12;
const int IN2 = 14;

// Right Motor Control Pins
const int IN3 = 27;
const int IN4 = 26;

WebServer server(80);
String currentDirection = "STOP";

// Movement control routines
void moveForward() {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
    currentDirection = "FORWARD";
}

void moveBackward() {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
    currentDirection = "REVERSE";
}

void turnLeft() {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
    currentDirection = "LEFT";
}

void turnRight() {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
    currentDirection = "RIGHT";
}

void stopRobot() {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
    currentDirection = "STOP";
}
