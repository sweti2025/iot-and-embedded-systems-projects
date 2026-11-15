// ============================================================
// PROVENANCE: Official MbedO task reference code
// (source: tarcin00001-cloud/mbedo-docs). Included for
// documentation only - this is NOT Sweti Yadav's own
// completed project sketch. See the root README.
// ============================================================

// 148 - I2C OLED Digital Compass
// HMC5883L magnetometer -> heading on SSD1306 OLED
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
#define OLED_ADDRESS  0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// HMC5883L I2C address and register addresses
#define HMC_ADDR      0x1E
#define HMC_REG_CFG_A 0x00
#define HMC_REG_CFG_B 0x01
#define HMC_REG_MODE  0x02
#define HMC_REG_DATA  0x03  // First data register (Hx MSB)

// Magnetic declination correction in degrees
// Positive = East, Negative = West
// Example: Bengaluru, India ~ -0.5 degrees
#define DECLINATION_DEG (-0.5)

// Raw magnetometer readings (16-bit signed)
int   hxRaw = 0;
int   hyRaw = 0;
int   hzRaw = 0;

// Computed heading
float headingRad = 0.0;
float headingDeg = 0.0;

// Cardinal direction label
String cardinalLabel = "";

// Display refresh timer
unsigned long lastRefreshMs = 0;
unsigned long nowMs         = 0;

// I2C read helpers (state variables)
int    rawMsb = 0;
int    rawLsb = 0;
int    rawVal = 0;

// Sensor init success flag
int sensorReady = 0;
int oledReady   = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("=== I2C OLED Digital Compass ===");

  Wire.begin();

  // Initialise SSD1306 OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("ERROR: SSD1306 OLED not found. Check I2C address.");
    oledReady = 0;
  } else {
    oledReady = 1;
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("Digital Compass");
    display.println("Init HMC5883L...");
    display.display();
    Serial.println("SSD1306 OLED ready.");
  }

  // Configure HMC5883L
  // Config Register A: 8 samples averaged, 15 Hz output, normal measurement
  Wire.beginTransmission(HMC_ADDR);
  Wire.write(HMC_REG_CFG_A);
  Wire.write(0x70);  // 0b01110000 = 8 avg, 15 Hz, normal
  Wire.endTransmission();

  // Config Register B: Gain = 1090 LSB/Gauss (default)
  Wire.beginTransmission(HMC_ADDR);
  Wire.write(HMC_REG_CFG_B);
  Wire.write(0x20);
  Wire.endTransmission();

  // Mode Register: continuous measurement mode
  Wire.beginTransmission(HMC_ADDR);
  Wire.write(HMC_REG_MODE);
  Wire.write(0x00);  // Continuous measurement
  Wire.endTransmission();

  delay(100);  // Allow first measurement to complete
  sensorReady = 1;
  Serial.println("HMC5883L configured. Continuous measurement mode.");
}

void loop() {
  if (!sensorReady || !oledReady) {
    delay(1000);
    return;
  }

  nowMs = millis();
  if (nowMs - lastRefreshMs < 200) return;
  lastRefreshMs = nowMs;

  // ---- Read 6 bytes of raw field data from HMC5883L ----
  // Register layout: HxMSB, HxLSB, HzMSB, HzLSB, HyMSB, HyLSB
  Wire.beginTransmission(HMC_ADDR);
  Wire.write(HMC_REG_DATA);
  Wire.endTransmission(false);  // Repeated start
  Wire.requestFrom(HMC_ADDR, 6);

  if (Wire.available() >= 6) {
    // Hx
    rawMsb = Wire.read();
    rawLsb = Wire.read();
    rawVal = (int16_t)((rawMsb << 8) | rawLsb);
    hxRaw  = rawVal;

    // Hz (note: HMC5883L data order is X, Z, Y)
    rawMsb = Wire.read();
    rawLsb = Wire.read();
    rawVal = (int16_t)((rawMsb << 8) | rawLsb);
    hzRaw  = rawVal;

    // Hy
    rawMsb = Wire.read();
    rawLsb = Wire.read();
    rawVal = (int16_t)((rawMsb << 8) | rawLsb);
    hyRaw  = rawVal;
  } else {
    Serial.println("WARN: Insufficient bytes from HMC5883L.");
    return;
  }

  // ---- Compute heading from Hx and Hy ----
  headingRad = atan2((float)hyRaw, (float)hxRaw);

  // Apply magnetic declination
  headingRad += DECLINATION_DEG * (PI / 180.0);

  // Normalise to 0..2PI
  if (headingRad < 0) {
    headingRad += 2.0 * PI;
  }
  if (headingRad > 2.0 * PI) {
    headingRad -= 2.0 * PI;
  }

  headingDeg = headingRad * (180.0 / PI);

  // ---- Map to cardinal direction ----
  // 8 sectors of 45 degrees each, offset by 22.5 degrees
  if (headingDeg < 22.5 || headingDeg >= 337.5) {
    cardinalLabel = "  NORTH";
  } else if (headingDeg < 67.5) {
    cardinalLabel = "   N-E";
  } else if (headingDeg < 112.5) {
    cardinalLabel = "  EAST";
  } else if (headingDeg < 157.5) {
    cardinalLabel = "   S-E";
  } else if (headingDeg < 202.5) {
    cardinalLabel = "  SOUTH";
  } else if (headingDeg < 247.5) {
    cardinalLabel = "   S-W";
  } else if (headingDeg < 292.5) {
    cardinalLabel = "  WEST";
  } else {
    cardinalLabel = "   N-W";
  }

  // ---- Debug output ----
  Serial.print("Hx="); Serial.print(hxRaw);
  Serial.print("  Hy="); Serial.print(hyRaw);
  Serial.print("  Heading="); Serial.print(headingDeg, 1);
  Serial.print("  "); Serial.println(cardinalLabel);

  // ---- Update OLED ----
  display.clearDisplay();

  // Large heading value — text size 3 = ~18px tall
  display.setTextSize(3);
  display.setCursor(10, 4);
  display.print(headingDeg, 1);
  display.print((char)247);  // degree symbol

  // Cardinal direction in medium text
  display.setTextSize(2);
  display.setCursor(0, 44);
  display.print(cardinalLabel);

  display.display();
}
