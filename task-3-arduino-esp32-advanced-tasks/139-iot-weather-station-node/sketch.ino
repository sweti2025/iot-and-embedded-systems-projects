// ============================================================
// PROVENANCE: Code written and run by Sweti Yadav during the
// Tarcin IoT & Embedded Systems internship, transcribed from
// her internship Working Document (in this folder). This is
// her own project code, not reference material.
// ============================================================

// IoT Weather Station Node (DHT22 + BMP180 + Cloud database upload)
#include <WiFi.h>
#include <WebServer.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <Adafruit_BMP085.h>
#include <DHT.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";

// Cloud DB API endpoint
const char* cloudApiUrl = "http://httpbin.org/post";

const int DHT_PIN = 14;
#define DHTTYPE DHT22
DHT dht(DHT_PIN, DHTTYPE);

Adafruit_BMP085 bmp;
WebServer server(80);

// Global telemetry variables
float dhtTemp = 0.0;
float dhtHumid = 0.0;
float bmpPressure = 1013.25;
float bmpAltitude = 0.0;

unsigned long lastUploadTime = 0;
const unsigned long UPLOAD_INTERVAL_MS = 15000; // Upload data every 15 seconds
String cloudSyncStatus = "Idle";

// Read sensor metrics
void readSensors() {
    dhtTemp = dht.readTemperature();
    dhtHumid = dht.readHumidity();

    // Read barometric pressure and calculate altitude
    if (bmp.begin()) {
        bmpPressure = (float)bmp.readPressure() / 100.0; // Convert Pa to hPa
        bmpAltitude = bmp.readAltitude();
    } else {
        // Simulated values for workspace environment if module is absent
        static float simPressure = 1013.2;
        simPressure += ((float)random(-5, 6) / 10.0);
        bmpPressure = simPressure;
        bmpAltitude = 120.0;
    }
}

// HTTP POST payload upload to cloud DB API
void uploadTelemetryToCloud() {
