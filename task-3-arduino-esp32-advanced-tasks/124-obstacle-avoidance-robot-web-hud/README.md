# 124 - Obstacle Avoidance Robot with Web HUD (ESP32)

MbedO simulator task from the Tarcin Robotics IoT & Embedded Systems internship
(Advanced-Level task set: 5 Arduino Uno + 5 ESP32, November 2026).


## Working Document entry

10. Obstacle Avoidance Robot with Web HUD Telemetry
Learning outcomes
This task combines ultrasonic timing, a non-blocking avoidance state machine and a web telemetry service. Distance and elapsed time
select forward, reverse and turn states. It also shows why the JSON endpoint and the dashboard refresh behavior need separate
tests, and why a runtime adaptation must be disclosed rather than described as unchanged guide code.

Implementation
The ESP32 reads HC-SR04 distance and controls two motors through an L298N. The guide uses a 20 cm obstacle threshold. The
supplied run-used sketch was adapted for MbedO interpreted-Lite and uses integer event/state telemetry. An earlier assisted test
verified forward at 100 cm, a reversal/right-turn avoidance cycle at 12 cm and a responding telemetry endpoint. The embedded HUD
did not auto-refresh. The later saved-project check loaded five components/14 wires and ran with motors FORWARD, zero errors and
32 pin-use warnings; that run did not establish a root cause for the warnings.

Connections
Supplied code/reference mapping: HC-SR04 TRIG -> GPIO12, ECHO -> GPIO14; L298N IN1 -> GPIO27, IN2 -> GPIO26, IN3 -> GPIO25,
IN4 -> GPIO33. Driver and ESP32 require common GND; two motors use the driver output pairs. Prior endpoints were checked, but
the latest run still reports the four GPIOs as unmatched. Treat that as a warning to investigate, not proof the wires are physically
absent.

Observed results
Earlier assisted testing verified forward motion at 100 cm and an avoidance cycle at 12 cm, including a differential right turn. The web
service and telemetry endpoint responded, but the embedded HUD did not auto-refresh. At the later cloud check around 20:27 IST,
the saved five-component/14-wire project ran with motors showing RUN FORWARD, zero errors and 32 warnings concerning
GPIO25/26/27/33. Those warnings remain part of the result.

Errors and simulator limitations
The retained implementation was adapted for the interpreted-Lite runtime. The embedded preview did not automatically refresh the
HUD, although the telemetry endpoint responded. Pin-use warnings remained. Earlier wire endpoints were checked; the later run did
not independently re-audit them, so warnings are not taken as proof that wires are absent.

Rectification and verification
The interpreted-Lite adaptation was followed by a verified avoidance cycle and responding API. It did not establish a fix for the HUD
auto-refresh or pin warnings. No later confirmed correction for those limitations is recorded.

Alternate approach
The documented alternate implementation is the supplied Lite-adapted sketch with integer state/event telemetry. It differs from the
official guide and is reproduced in full below.

Circuit and execution evidence

                                        

                 Task 07 | full source code
Retained run-used source backup. Reproduced without functional edits. Execution and persistence limitations remain as
stated above.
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

  html += "</div>\n";
  html += "<script>\n";
  html += " function updateHUD() {\n";
  html += " fetch('/api/telemetry')\n";
  html += " .then(response => response.json())\n";
  html += " .then(data => {\n";
  html += "     document.getElementById('distDisplay').innerText = data.distance.toFixed(1) + ' cm';\n";
  html += "     const valEl = document.getElementById('distDisplay');\n";
  html += "     const bdgEl = document.getElementById('stateBadge');\n";
  html += "     const stateNames = ['FORWARD', 'REVERSING', 'EVADING RIGHT'];\n";
  html += "     bdgEl.innerText = stateNames[data.state] || 'FORWARD';\n";
  html += "     if (data.distance < 20 || data.state > 0) {\n";
  html += "       valEl.className = 'distance-val critical';\n";
  html += "       bdgEl.className = 'status-badge evading';\n";
  html += "     } else if (data.distance < 50) {\n";
  html += "       valEl.className = 'distance-val warning';\n";
  html += "       bdgEl.className = 'status-badge';\n";
  html += "     } else {\n";
  html += "       valEl.className = 'distance-val';\n";
  html += "       bdgEl.className = 'status-badge';\n";
  html += "     }\n";
  html += "     const eventNames = ['Autonomous System Initialized', 'Obstacle detected! Reversing...', 'Clearing... Turning Right...', 'Path cleared.
Proceeding forward.'];\n";
  html += "     const tableBody = document.getElementById('logTable');\n";
  html += "     tableBody.innerHTML = '';\n";
  html += "     if (data.count >= 0) {\n";
  html += "       tableBody.innerHTML += '<tr><td>Event #' + data.count + ': ' + eventNames[data.event] + '</td></tr>';\n";
  html += "     }\n";
  html += " });\n";
  html += " }\n";
  html += " window.onload = function() {\n";
  html += " updateHUD();\n";
  html += " setInterval(updateHUD, 500);\n";
  html += " };\n";
  html += "</script>\n";
  html += "</body>\n</html>\n";
  server.send(200, "text/html", html);
}

// HTTP API endpoint returning JSON data
void handleGetTelemetry() {
  String json = "{\"distance\":" + String(currentDistanceCm, 1);
  json += ",\"state\":";
  json += String(currentState);
  json += ",\"event\":";
  json += String(eventCode);
  json += ",\"count\":";
  json += String(eventCount);
  json += "}";
  server.send(200, "application/json", json);
}

void setup() {
 Serial.begin(115200);
 delay(1000);
 bootMs = millis();

 pinMode(TRIG_PIN, OUTPUT);
 pinMode(ECHO_PIN, INPUT);
 pinMode(IN1, OUTPUT);
 pinMode(IN2, OUTPUT);
 pinMode(IN3, OUTPUT);
 pinMode(IN4, OUTPUT);

 digitalWrite(IN1, LOW);
 digitalWrite(IN2, LOW);
 digitalWrite(IN3, LOW);
 digitalWrite(IN4, LOW);

 Serial.println("\nESP32 Autonomous Robot starting...");
 WiFi.mode(WIFI_STA);
 WiFi.begin(ssid, password);

 server.on("/", handleRoot);
 server.on("/api/telemetry", handleGetTelemetry);

    server.begin();
    Serial.println("WiFi Connected.");
    Serial.print("HTTP Server active. Connect at: http://");
    Serial.println(WiFi.localIP());

    log0 = "[0s] Autonomous System Initialized";
    Serial.println("[ROBOT] [0s] Autonomous System Initialized");
}

void loop() {
 server.handleClient();

    // 1. Measure distance in cm (inline HC-SR04 read)
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);
    long duration = pulseIn(ECHO_PIN, HIGH, 30000);
    float dist = duration * 0.034 / 2;
    currentDistanceCm = dist;

    // 2. Non-blocking state machine navigation control
    unsigned long now = millis();

    if (currentState == 0) {
      if (dist < 20.0) {
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, LOW);
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, LOW);
        robotState = "STOPPED";
        log4 = log3;
        log3 = log2;
        log2 = log1;
        log1 = log0;
        log0 = "Obstacle detected! Reversing...";
        eventCode = 1;
        eventCount = eventCount + 1;
        Serial.print("[ROBOT] [");
        Serial.print((now - bootMs) / 1000);
        Serial.print("s] Obstacle at ");
        Serial.print(dist);
        Serial.println("cm! Reversing...");
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, HIGH);
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, HIGH);
        robotState = "REVERSING";
        currentState = 1;
        stateTimer = now;
      } else {
        digitalWrite(IN1, HIGH);
        digitalWrite(IN2, LOW);
        digitalWrite(IN3, HIGH);
        digitalWrite(IN4, LOW);
        robotState = "FORWARD";
      }
    } else if (currentState == 1) {
      if (now - stateTimer >= 800) {
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, LOW);
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, LOW);
        robotState = "STOPPED";
        log4 = log3;
        log3 = log2;
        log2 = log1;
        log1 = log0;
        log0 = "Clearing... Turning Right...";
        eventCode = 2;
        eventCount = eventCount + 1;
        Serial.print("[ROBOT] [");
        Serial.print((now - bootMs) / 1000);
        Serial.println("s] Clearing... Turning Right...");
        digitalWrite(IN1, HIGH);

      digitalWrite(IN2, LOW);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, HIGH);
      robotState = "EVADING RIGHT";
      currentState = 2;
      stateTimer = now;
      }
    } else if (currentState == 2) {
      if (now - stateTimer >= 600) {
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, LOW);
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, LOW);
        robotState = "STOPPED";
        log4 = log3;
        log3 = log2;
        log2 = log1;
        log1 = log0;
        log0 = "Path cleared. Proceeding forward.";
        eventCode = 3;
        eventCount = eventCount + 1;
        Serial.print("[ROBOT] [");
        Serial.print((now - bootMs) / 1000);
        Serial.println("s] Path cleared. Proceeding forward.");
        currentState = 0;
      }
    }

    delay(10);
}

Reference
https://github.com/tarcin00001-cloud/mbedo-docs/blob/main/esp32-iot/advanced/124-esp32-obstacle-avoidance-
robot-with-web-hud-telemetry.md

## Bug Report entry

Bug Title: Persistent pin-use warnings for GPIO25/26/27/33; the web HUD does not auto-refresh although the
telemetry endpoint responds.
Problem Description
The captured run shows RUN FORWARD with four pin warnings. The code is a disclosed interpreted-Lite adaptation
with timed avoidance states. Earlier tests recorded forward at 100 cm, an avoidance cycle at 12 cm and a
responding telemetry endpoint, but the embedded HUD did not auto-refresh. A later saved run had zero errors and
32 warning entries for these GPIOs. Status: partly working; the warnings do not by themselves prove the wires are
missing.
Connections:
   • Board: ESP32 DevKit
   • Modules: HC-SR04 ultrasonic, L298N driver, two DC motors
      ◦ HC-SR04: TRIG → GPIO12, ECHO → GPIO14
      ◦ L298N: IN1 → GPIO27, IN2 → GPIO26, IN3 → GPIO25, IN4 → GPIO33
      ◦ Driver and ESP32 share common GND; motors on the driver output pairs
Circuit diagram:

Serial monitor:

Actual Output:
   • Capture shows RUN FORWARD with pin warnings on GPIO25/26/27/33.
   • Telemetry endpoint responds, but the embedded HUD does not auto-refresh.
Expected Output:
   • Below the 20 cm obstacle threshold the robot should reverse and turn; otherwise it should run forward.
   • The web HUD should auto-refresh with live distance and state telemetry.
