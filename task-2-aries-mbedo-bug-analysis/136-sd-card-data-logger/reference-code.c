// ============================================================
// PROVENANCE: Official MbedO task reference code
// (source: tarcin00001-cloud/mbedo-docs). Included for
// documentation only - this is NOT Sweti Yadav's own
// completed project sketch. See the root README.
// ============================================================

#include <SPI.h>
#include <SD.h>

const int chipSelect = 10;
bool isLogged = false;

void setup() {
  Serial.begin(115200);
  
  // Wait for serial port to connect
  delay(1000);
  Serial.println("Initializing SD card...");

  // Initialize standard SPI SD card
  if (!SD.begin(chipSelect)) {
    Serial.println("Card initialization failed!");
  } else {
    Serial.println("Card initialized successfully.");
  }
}

void loop() {
  if (!isLogged) {
    // Open the file for writing
    File dataFile = SD.open("log.txt", FILE_WRITE);
    
    // If the file is available, write to it
    if (dataFile) {
      dataFile.println("Hello World");
      dataFile.close();
      Serial.println("Data logged: Hello World");
      isLogged = true;
    } else {
      Serial.println("Error opening log.txt");
      // Keep trying in the next loops if it fails
    }
  }
  
  delay(1000);
}
