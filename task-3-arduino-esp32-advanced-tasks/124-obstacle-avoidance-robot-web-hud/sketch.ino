// ============================================================
// PROVENANCE: Code written and run by Sweti Yadav during the
// Tarcin IoT & Embedded Systems internship, transcribed from
// her internship Working Document (in this folder). This is
// her own project code, not reference material.
// ============================================================

// 124 - Obstacle Avoidance Robot with Web HUD telemetry (Autonomous Evasion + Web telemetry)
// Rewritten for MbedO interpreted Lite runtime: no custom functions, no loops, no arrays.
#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "MbedONet";
const char* password = "password123";

// HC-SR04 Pins
const int TRIG_PIN = 12;
const int ECHO_PIN = 14;

// L298N motor driver pins
const int IN1 = 27;
const int IN2 = 26;
const int IN3 = 25;
const int IN4 = 33;

WebServer server(80);

float currentDistanceCm = 100.0;
String robotState = "FORWARD";

// Evasion state: 0 = FORWARD, 1 = BACKING_UP, 2 = TURNING
int currentState = 0;
int eventCode = 0;
int eventCount = 0;
unsigned long stateTimer = 0;
unsigned long bootMs = 0;

// Rolling Evasion Logs (last 5 entries, no arrays in interpreted mode)
String log0 = "";
String log1 = "";
String log2 = "";
String log3 = "";
String log4 = "";

// Serve root webpage
void handleRoot() {
 String html = "<!DOCTYPE html>\n<html>\n<head>\n";
 html += "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n";
 html += "<title>Robot Telemetry HUD</title>\n";
 html += "<style>\n";
 html += " body { font-family: 'Segoe UI', Arial, sans-serif; background-color: #0f172a; color: #f8fafc; margin: 0; padding: 20px; display: flex; justify-
content: center; align-items: center; min-height: 100vh; }\n";
 html += " .card { background-color: #1e293b; border-radius: 16px; padding: 40px 30px; box-shadow: 0 10px 25px -5px rgba(0,0,0,0.4); max-width:
450px; width: 100%; border: 1px solid #334155; text-align: center; }\n";
 html += " h1 { font-size: 22px; color: #38bdf8; margin-top: 0; }\n";
 html += " .distance-val { font-size: 56px; font-weight: 800; font-family: monospace; color: #10b981; margin: 20px 0; }\n";
 html += " .distance-val.warning { color: #f59e0b; }\n";
 html += " .distance-val.critical { color: #ef4444; animation: pulse 0.5s infinite; }\n";
 html += " .status-badge { display: inline-block; padding: 8px 16px; border-radius: 20px; font-weight: bold; font-size: 14px; text-transform: uppercase;
margin-bottom: 20px; background-color: #334155; color: #94a3b8; }\n";
 html += " .status-badge.evading { background-color: #991b1b; color: #fee2e2; }\n";
 html += " table { width: 100%; border-collapse: collapse; margin-top: 25px; text-align: left; font-size: 13px; }\n";
 html += " th { color: #64748b; border-bottom: 2px solid #334155; padding-bottom: 8px; }\n";
 html += " td { padding: 8px 0; border-bottom: 1px solid #1e293b; color: #94a3b8; }\n";
 html += " @keyframes pulse { 0%, 100% { opacity: 1; } 50% { opacity: 0.5; } }\n";
 html += " .footer { text-align: center; margin-top: 30px; font-size: 11px; color: #64748b; }\n";
 html += "</style>\n</head>\n<body>\n";
 html += "<div class=\"card\">\n";
 html += " <h1>Obstacle Avoidance HUD</h1>\n";
 html += " <div id=\"stateBadge\" class=\"status-badge\">FORWARD</div>\n";
 html += " <div id=\"distDisplay\" class=\"distance-val\">100.0 cm</div>\n";
 html += " <h3>Evasion Logs</h3>\n";
 html += " <table>\n";
 html += " <thead><tr><th>Event History</th></tr></thead>\n";
 html += " <tbody id=\"logTable\"></tbody>\n";
 html += " </table>\n";
 html += " <p class=\"footer\">Telemetry console active | Port 80</p>\n";
