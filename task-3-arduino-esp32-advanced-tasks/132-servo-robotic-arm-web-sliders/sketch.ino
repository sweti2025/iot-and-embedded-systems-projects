// ============================================================
// PROVENANCE: Code written and run by Sweti Yadav during the
// Tarcin IoT & Embedded Systems internship, transcribed from
// her internship Working Document (in this folder). This is
// her own project code, not reference material.
// ============================================================

// Servo Robotic Arm Web Slider controls (Multi-axis Servo Controller)
#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";

const int BASE_PIN = 12;
const int SHLD_PIN = 13;
const int ELBW_PIN = 14;

Servo baseServo;
Servo shoulderServo;
Servo elbowServo;

WebServer server(80);

// Servo angle memory (Default middle positions)
int baseAngle = 90;
int shoulderAngle = 90;
int elbowAngle = 90;

// HTTP API endpoint returning JSON data
void handleGetPosition() {
    String json = "{\"base\":" + String(baseAngle) +
               ",\"shoulder\":" + String(shoulderAngle) +
               ",\"elbow\":" + String(elbowAngle) + "}";
    server.send(200, "application/json", json);
}

// HTTP POST endpoint to update angles
void handlePostMove() {
    if (server.hasArg("base")) {
        baseAngle = server.arg("base").toInt();
        baseServo.write(baseAngle);
    }
    if (server.hasArg("shoulder")) {
        shoulderAngle = server.arg("shoulder").toInt();
        shoulderServo.write(shoulderAngle);
    }
    if (server.hasArg("elbow")) {
        elbowAngle = server.arg("elbow").toInt();
        elbowServo.write(elbowAngle);
    }

    Serial.printf("[Arm Move] Base: %d | Shoulder: %d | Elbow: %d\n",
              baseAngle, shoulderAngle, elbowAngle);
    server.send(200, "text/plain", "OK");
}

// Serve root webpage
