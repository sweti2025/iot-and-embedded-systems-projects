# 87 - Air Quality Monitor (Arduino Uno)

MbedO simulator task from the Tarcin Robotics IoT & Embedded Systems internship
(Advanced-Level task set: 5 Arduino Uno + 5 ESP32, November 2026).


## Working Document entry

1. Air Quality Monitor
Learning outcomes
This task combines an analog gas reading with digital temperature and humidity data. It demonstrates threshold-based
alert logic, I2C display updates, serial diagnostics and buzzer control. The gas value is an ADC reading, not a calibrated
gas concentration. Comparing serial and LCD output helps separate sensor logic from a display problem.

Implementation
An Arduino Uno reads the MQ-2 on A0 and the DHT22 on D2. The sketch initializes the DHT and 16x2 I2C LCD, reads the
three values and prints them to the serial monitor. A gas reading above 500 ADC units triggers the alert text and an 880
Hz buzzer tone; otherwise the normal gas reading is printed. The supplied code pauses for 3 seconds in the alert branch.
Earlier assisted tests exercised the alert and normal states; the later screenshot still needs a check of the blank gas
number on the LCD.

Connections
MQ-2 VCC -> 5V, GND -> GND, analog output -> A0. DHT22 VCC -> 5V, GND -> GND, DATA -> D2 (not the NC pin). Buzzer
+ -> D8, - -> GND. LCD VCC -> 5V, GND -> GND, SDA -> A4, SCL -> A5. Pin assignments match the supplied code and prior
endpoint-checked build.

Observed results
The supplied capture shows temperature 25 C and humidity 50%, with gas readings present in the serial monitor but a
blank gas number on the LCD. Earlier testing exercised the gas-alert and normal branches. A later cloud check on 14
November 2026 around 20:27 IST loaded the saved five-component, 12-wire project and ran it with zero errors and
warnings. The LCD gas-number issue was not rechecked in that later run.

Errors and simulator limitations
During the earlier build, a DHT connection first landed on NC rather than DATA and produced a no-MCU-connection
warning on DATA. The wire was moved to DATA and the warning cleared. The subsequent cloud reload retained the
circuit and code. The later LCD gas-number discrepancy has no confirmed fix.

Rectification and verification
The confirmed correction is DHT22 DATA to D2 instead of NC. LCD print/cursor behavior and the normal-to-alert
transition remain diagnostic checks, not completed rectifications.

Alternate approach
A corrected DHT wire is documented. No separate alternate implementation is recorded.

Circuit and execution evidence

## Bug Report entry

Bug Title: LCD shows a blank gas value while the serial monitor prints live gas readings; earlier the DHT22 DATA
wire landed on NC instead of DATA.
Problem Description
While running the Air Quality Monitor on the Arduino Uno in the MbedO simulator, the LCD line "Gas:" stays blank
even though the serial monitor prints Gas, Temp and Humidity values every cycle (the capture shows 25 C / 50%).
Earlier, the DHT22 DATA wire was connected to NC instead of DATA and raised a no-MCU-connection warning;
moving it to DATA (D2) cleared that warning. The blank LCD gas number has no confirmed fix; its cause is not
established.
Connections:
   • Board: Arduino Uno
   • Modules: MQ-2 gas sensor, DHT22, buzzer, 16x2 I2C LCD
      ◦ MQ-2: VCC → 5V, GND → GND, analog out → A0
      ◦ DHT22: VCC → 5V, GND → GND, DATA → D2 (not the NC pin)
      ◦ Buzzer: + → D8, − → GND
      ◦ LCD: VCC → 5V, GND → GND, SDA → A4, SCL → A5
Circuit diagram:

Serial monitor:

Actual Output:
   • Serial monitor prints Gas: 278 | Temp: 25 C | Hum: 50% on every cycle.
   • LCD shows T:25C H:50%, but the Gas: line stays blank.
Expected Output:
   • The LCD Gas: line should show the live gas reading together with temperature and humidity.
   • Above the 500 ADC threshold the alert text and 880 Hz buzzer tone should trigger; below it the normal gas
   reading should print.
