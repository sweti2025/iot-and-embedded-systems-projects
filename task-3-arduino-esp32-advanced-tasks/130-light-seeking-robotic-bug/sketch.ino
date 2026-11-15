// ============================================================
// PROVENANCE: Code written and run by Sweti Yadav during the
// Tarcin IoT & Embedded Systems internship, transcribed from
// her internship Working Document (in this folder). This is
// her own project code, not reference material.
// ============================================================

// Project 130: Light Seeking Robotic Bug with Web Status Dashboard
#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";

const int LEFT_LDR_PIN = 34;
const int RIGHT_LDR_PIN = 35;
const int IN1 = 27;
const int IN2 = 26;
const int IN3 = 25;
const int IN4 = 33;

WebServer server(80);

int leftLight = 0;
int rightLight = 0;
int actionCode = 0;

void handleRoot() { String h = "<!DOCTYPE html><html><head><meta http-equiv='refresh' content='1'><title>Robotic Bug HUD</title></head><body
style='font-family:Arial;background:#0f172a;color:#f8fafc;text-align:center'><h1>Robotic Bug Dashboard</h1><h2>Left LDR: " + String(leftLight) + "%
| Right LDR: " + String(rightLight) + "%</h2><h2>Action code: " + String(actionCode) + " (0 stop, 1 forward, 2 steer left, 3 steer
right)</h2><p>Telemetry console active | Port 80</p></body></html>"; server.send(200, "text/html", h); }
void handleTelemetry() { String j = "{\"left\":" + String(leftLight) + ",\"right\":" + String(rightLight) + ",\"action\":" + String(actionCode) + "}";
server.send(200, "application/json", j); }

void setup() { Serial.begin(115200); pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT); pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
digitalWrite(IN1, LOW); digitalWrite(IN2, LOW); digitalWrite(IN3, LOW); digitalWrite(IN4, LOW); actionCode = 0; Serial.println("ESP32 Light Seeking
Bug Starting..."); WiFi.mode(WIFI_STA); WiFi.begin(ssid, password); while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
Serial.println("WiFi Connected."); server.on("/", handleRoot); server.on("/api/telemetry", handleTelemetry); server.begin(); Serial.print("HTTP Server
active at: http://"); Serial.println(WiFi.localIP()); }

void loop() { server.handleClient(); leftLight = map(analogRead(LEFT_LDR_PIN), 0, 4095, 0, 100); rightLight = map(analogRead(RIGHT_LDR_PIN), 0,
4095, 0, 100); int diff = leftLight - rightLight; int dark = 0; if (leftLight < 20 && rightLight < 20) { dark = 1; } actionCode = 0; if (dark == 1)
{ digitalWrite(IN1, LOW); digitalWrite(IN2, LOW); digitalWrite(IN3, LOW); digitalWrite(IN4, LOW); } if (dark == 0 && diff > 15) { digitalWrite(IN1, LOW);
digitalWrite(IN2, HIGH); digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW); actionCode = 2; } if (dark == 0 && (0 - diff) > 15) { digitalWrite(IN1, HIGH);
digitalWrite(IN2, LOW); digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH); actionCode = 3; } if (dark == 0 && actionCode == 0) { digitalWrite(IN1, HIGH);
digitalWrite(IN2, LOW); digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW); actionCode = 1; } Serial.print("L="); Serial.print(leftLight); Serial.print(" R=");
Serial.print(rightLight); Serial.print(" D="); Serial.print(diff); Serial.print(" K="); Serial.print(dark); Serial.print(" A="); Serial.println(actionCode);
delay(30); }

Reference
https://github.com/tarcin00001-cloud/mbedo-docs/blob/main/esp32-iot/advanced/130-esp32-light-seeking-robotic-
bug-web-status.md
