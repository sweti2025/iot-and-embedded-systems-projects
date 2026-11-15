# 139 - IoT Weather Station Node (ESP32)

MbedO simulator task from the Tarcin Robotics IoT & Embedded Systems internship
(Advanced-Level task set: 5 Arduino Uno + 5 ESP32, November 2026).


## Working Document entry

14. IoT Weather Station Node
Learning outcomes
The reference task combines temperature/humidity sampling, I2C concepts, a local web dashboard and HTTP POST
telemetry. It demonstrates JSON payloads and response-code checking. A POST echo service is a transport test, not
proof of permanent cloud database storage; simulated pressure values must not be reported as measured BMP180
readings.

Implementation
Reference implementation, not a verified run: the ESP32 reads a DHT22, serves local weather values and attempts a
JSON upload every 15 seconds. The guide uses httpbin.org/post as a test endpoint and simulates pressure with drift
around 1013.25 hPa in MbedO; the BMP180 is optional there. The saved local project numbered 139 found in the earlier
audit used ARIES, not a verified copy of this ESP32 task. No upload response or actual ESP32 execution has been
supplied, so sensor display, HTTP transport and persistent storage are separate unverified outcomes.

Connections
Official ESP32 reference: DHT22 DATA -> GPIO14; BMP180 SDA -> GPIO21, SCL -> GPIO22 when an actual sensor is used.
The guide recommends 3V3 sensor power, common GND and a 10k pull-up on DHT DATA for hardware. These are
reference assignments, not confirmed wiring of an executed ESP32 #139 build.

Observed results
No executed ESP32 weather-station sketch or HTTP upload-response evidence is present in the available record. The
local project numbered 139 found during the audit was an ARIES task and is not treated as this ESP32 implementation.
Sensor sampling, local-page behavior and HTTP delivery remain separate unverified outcomes.

Errors and simulator limitations
No task-specific sensor, HTTP or simulator error is documented for the chosen ESP32 task. Pressure in the reference
MbedO sketch is simulated, and a POST echo response would not prove persistent database storage.

Rectification and verification
No confirmed rectification or successful upload is recorded.

Alternate approach
The guide permits a simulator version without physical BMP180 measurements. This is a design option, not an executed
alternative in the supplied evidence.

Circuit and execution evidence

## Bug Report entry

Bug Title: D14 reported used in code but not wired and no MCU connection on the DHT22 DATA pin; serial reports
Internet access is not available.
Problem Description
The node reads a DHT22 and posts JSON to httpbin.org every 15 seconds, falling back to simulated pressure if the
BMP180 fails. The screenshot flags D14 as used in code but not wired and no MCU connection on the DHT22 DATA
pin. The serial reports Internet access is not available; the WiFi IP 10.10.0.3 is a local simulated address, not
Internet access. No HTTP response, fresh DHT values or stored record is shown. Status: open; no DHT reconnection,
Internet fix or successful upload retest is documented.
Connections:
   • Board: ESP32 DevKit
   • Modules: DHT22; optional BMP180
      ◦ DHT22: DATA → GPIO14, VCC → 3V3, GND → GND
      ◦ BMP180 (optional): SDA → GPIO21, SCL → GPIO22
      ◦ Common ground for sensor and ESP32
Circuit diagram:

Serial monitor:

Actual Output:
   • Pin warnings on D14 and the DHT22 DATA pin.
   • Serial: Internet access is not available; only the local address 10.10.0.3 appears.
Expected Output:
   • DHT readings should appear on the local weather dashboard.
   • The JSON POST every 15 s should receive an HTTP response from httpbin.org.
