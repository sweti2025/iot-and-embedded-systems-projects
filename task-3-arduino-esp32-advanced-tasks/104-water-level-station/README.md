# 104 - Water Level Station (Arduino Uno)

MbedO simulator task from the Tarcin Robotics IoT & Embedded Systems internship
(Advanced-Level task set: 5 Arduino Uno + 5 ESP32, November 2026).


## Working Document entry

7. Water Level Station
Learning outcomes
This task maps a 10-bit analog reading to a percentage, classifies the level into low/normal/high/flood conditions and
combines a display with a threshold alarm. It demonstrates integer scaling and why the sensor control, LCD and fresh
serial readings should be captured together. A HIGH buzzer signal is not proof that audio was captured.

Implementation
The Uno reads A0 and maps raw values 0-1023 to 0-100%. The supplied sketch refreshes every 500 ms. At 80% or more
it calls tone() at 880 Hz and displays FLOOD ALERT; lower bands are HIGH from 50%, NORMAL from 20%, and LOW
below 20%. Earlier captures show normal and alert states. The later saved-project check showed Level:92%, FLOOD
ALERT and D8 HIGH with zero displayed errors/warnings.

Connections
Water sensor SIG -> A0, VCC -> 5V, GND -> GND. Buzzer + -> D8, - -> GND. LCD SDA -> A4, SCL -> A5, VCC -> 5V, GND ->
GND. These match the supplied code and the saved four-component, nine-wire project.

Observed results
The original captures show a normal Level:30% state and a flood-alert state with 87% on the LCD while the input control
reads 88%. Older serial lines in that frame are not synchronized evidence of the new value. In the later cloud check
around 20:27 IST, the saved four-component/nine-wire project ran with zero errors and warnings, displayed Level:92%
and FLOOD ALERT, and drove buzzer D8 HIGH. Audible sound was not recorded.

Errors and simulator limitations
No error or warning appeared in the later saved-project run. The 88% control versus 87% LCD value in the older capture
can involve integer scaling or timing; the evidence does not establish a simulator defect.

Rectification and verification
No confirmed fault correction is documented. The source uses integer map() scaling and separate display/serial updates;
the later 92% alarm state is an observed result rather than a claimed fix for the earlier capture.

Alternate approach
No separate alternate implementation is documented.

Circuit and execution evidence

## Bug Report entry

Bug Title: No defect confirmed: flood-alert LCD at 87% with the control at 88%; older serial lines in the same frame
are not in step with the input.
Problem Description
The A0 reading is mapped from 0-1023 to 0-100%; at 80% or more the sketch calls tone() at 880 Hz and displays
FLOOD ALERT. The capture shows the flood-alert LCD at 87% with the control at 88%, and older serial lines in the
frame lag the input. The 20:27 saved-project check ran with zero errors/warnings, LCD 92% FLOOD ALERT and D8
HIGH; that is a control signal, not recorded sound.
Connections:
   • Board: Arduino Uno
   • Modules: Water level sensor, buzzer, 16x2 I2C LCD
      ◦ Water sensor: SIG → A0, VCC → 5V, GND → GND
      ◦ Buzzer: + → D8, − → GND
      ◦ LCD: SDA → A4, SCL → A5, VCC → 5V, GND → GND
Circuit diagram:

Serial monitor:

Actual Output:
   • LCD shows FLOOD ALERT at 87-92%; D8 goes HIGH at 80% or more.
   • Serial lines visible in the same frame are older readings, not in step with the control.
Expected Output:
   • The level percentage should classify LOW / NORMAL / HIGH / FLOOD and refresh every 500 ms.
   • At 80% or more: FLOOD ALERT text and an 880 Hz buzzer tone.
