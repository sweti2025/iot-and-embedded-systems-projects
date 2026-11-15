# 90 - Smart Thermostat (Arduino Uno)

MbedO simulator task from the Tarcin Robotics IoT & Embedded Systems internship
(Advanced-Level task set: 5 Arduino Uno + 5 ESP32, November 2026).


## Working Document entry

3. Smart Thermostat
Learning outcomes
This task demonstrates feedback control: a measured temperature is compared with an adjustable target and the result
drives a relay. It also covers active-low buttons with internal pull-ups, debouncing, setpoint limits, DHT error checking
and LCD/serial reporting. Relay ON is a control output; it is not proof of a separate physical fan.

Implementation
The Uno reads a DHT22 and two push buttons. A newly detected Up press increases the setpoint by 1 C and a Down
press reduces it by 1 C. The sketch uses a 150 ms debounce delay and constrains the target to 10-40 C. If temperature is
greater than the setpoint, D7 goes HIGH and Cooling ON is printed; otherwise D7 goes LOW. The LCD shows
temperature, setpoint, humidity and the relay-derived Fan status. The saved project was rechecked at 31 C against a 25
C setpoint with the relay HIGH and no displayed errors or warnings.

Connections
DHT22 VCC -> 5V, GND -> GND, DATA -> D4. Up button -> D2 and GND; Down button -> D3 and GND, using
INPUT_PULLUP. Relay IN -> D7, VCC -> 5V, GND -> GND. LCD SDA -> A4, SCL -> A5, VCC -> 5V, GND -> GND. These
assignments match the supplied sketch.

Observed results
The saved project loaded with six components and 14 wires and ran with zero errors and warnings in the 20:27 IST
check. The LCD displayed Now:31C Set:25C / Hum:50% Fan:ON, and the relay output was HIGH. Earlier assisted testing
checked setpoint-button changes and relay switching. These results establish the thermostat control output, not a
separately powered physical fan.

Errors and simulator limitations
No error or warning was reported in the later saved-project run. The supplied code has a Sensor Error branch for invalid
DHT data; this branch is code behavior, not an observed fault in that run.

Rectification and verification
No fault correction was required in the later run. Button debounce, setpoint clamping and invalid-reading handling are
implemented safeguards, not evidence that a failure occurred.

Alternate approach
No separate alternate implementation is documented.

Circuit and execution evidence

## Bug Report entry

Bug Title: No fault confirmed in the captured run: Cooling ON at 31 C against a 25 C setpoint; the "Sensor Error!"
code path never appears on screen.
Problem Description
The thermostat reads a DHT22, compares the temperature with an adjustable setpoint and drives a relay on D7.
The capture shows Now:31C Set:25C, Hum:50% Fan:ON and the serial prints Cooling ON. A saved-project recheck
at 20:27 ran with zero errors and warnings and the relay HIGH. The "Sensor Error!" text in the code is a safeguard
for failed DHT reads, not an error seen in this run.
Connections:
   • Board: Arduino Uno
   • Modules: DHT22, two push buttons, relay, 16x2 I2C LCD
      ◦ DHT22: VCC → 5V, GND → GND, DATA → D4
      ◦ Up button → D2 and GND; Down button → D3 and GND (INPUT_PULLUP)
      ◦ Relay: IN → D7, VCC → 5V, GND → GND
      ◦ LCD: SDA → A4, SCL → A5, VCC → 5V, GND → GND
Circuit diagram:

Serial monitor:

Actual Output:
   • LCD shows Now:31C Set:25C, Hum:50% Fan:ON.
   • Serial prints Cooling ON; the 20:27 recheck ran with zero errors/warnings and relay HIGH.
Expected Output:
   • Above the setpoint, D7 should go HIGH and print Cooling ON; below it, D7 LOW.
   • Up/Down buttons should adjust the setpoint by 1 C within 10-40 C; a failed DHT read should show Sensor
   Error!.
