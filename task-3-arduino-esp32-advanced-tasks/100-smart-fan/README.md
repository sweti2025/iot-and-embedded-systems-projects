# 100 - Smart Fan (Arduino Uno)

MbedO simulator task from the Tarcin Robotics IoT & Embedded Systems internship
(Advanced-Level task set: 5 Arduino Uno + 5 ESP32, November 2026).


## Working Document entry

6. Smart Fan
Learning outcomes
This task converts temperature into a PWM motor command and displays the calculated fan percentage. It
demonstrates mapping an input range to an output duty cycle and using an H-bridge for motor control. A printed
percentage proves the calculation/display path, not motor rotation; the motor and driver indicators must be checked
separately.

Implementation
The Uno reads the DHT22 and calculates a fan command. The official guide maps 20-40 C to PWM values 0-255, then
displays temperature and fan percentage. The captured run shows 33 C and 65% on LCD and serial, but the motor badge
reads STOP and the driver OFF. The screenshot uses a different pin mapping from the guide, so the actual sketch and
wires must be kept consistent before a successful motor-drive result is claimed.

Connections
The supplied screenshot code: DHT DATA -> D2; L298N ENA -> D10, IN1 -> D8, IN2 -> D7. The guide instead uses ENA D9,
IN1 D7, IN2 D8; do not mix these versions. LCD SDA -> A4, SCL -> A5; DHT/LCD use 5V/GND. Motor terminals connect to
L298N OUT1/OUT2 in the reference design. The captured warnings name D7/D8/D10; exact endpoint continuity and
driver power still need verification.

Observed results
The supplied running capture shows 33 C and a calculated fan command of 65% on both LCD and serial. It also shows
warnings for D7, D8 and D10, a motor badge marked STOP, and an L298N marked OFF. This supports the
calculation/display result but does not establish motor rotation. The project was not found in the checked cloud
browser lists; device-local storage can differ.

Errors and simulator limitations
The captured warnings state that D7, D8 and D10 are used by the code but not wired. At the same time the display
prints 65% while the motor/driver indicators show STOP/OFF. A wire-endpoint or runtime root cause has not been
established.

Rectification and verification
No confirmed fix is documented. Matching the actual D10/D8/D7 code version to the circuit, checking driver enable and
power, and observing motor response are proposed diagnostic checks only.

Alternate approach
The screenshot uses ENA D10, IN1 D8 and IN2 D7 rather than the official D9/D7/D8 mapping. This is a documented
configuration difference, not proof of a successful alternate motor test.

Circuit and execution evidence

## Bug Report entry

Bug Title: LCD and serial show Fan:65% at 33 C but the motor widget reads STOP and the L298N driver OFF; D7, D8
and D10 are flagged as used in code but not wired.
Problem Description
The temperature-to-PWM path computes 65% at 33 C and shows it on the LCD and serial, but the motor badge
reads STOP and the driver OFF in the same frame, and the warning banner flags D7, D8 and D10 as used in code
but not wired. Note: the screenshot code uses ENA D10, IN1 D8, IN2 D7, while the full source listing uses ENA D9,
IN1 D7, IN2 D8. These are two different sketch versions and must not be treated as one tested version. Status:
open; no fix is recorded.
Connections:
   • Board: Arduino Uno
   • Modules: DHT22, L298N driver, DC motor, 16x2 I2C LCD
      ◦ DHT22: DATA → D2, VCC → 5V, GND → GND
      ◦ L298N (screenshot version): ENA → D10, IN1 → D8, IN2 → D7
      ◦ LCD: SDA → A4, SCL → A5
      ◦ Motor terminals → L298N OUT1/OUT2
Circuit diagram:

Serial monitor:

Actual Output:
   • LCD and serial show 33 C and Fan:65%.
   • Motor widget reads STOP and the L298N driver OFF; pin warnings on D7/D8/D10.
Expected Output:
   • 20-40 C should map to PWM 0-255 and spin the motor proportionally with the driver ON.
   • The displayed fan percentage and the actual motor rotation should agree.
