# 121 - WiFi Web Page Drive Controller (ESP32)

MbedO simulator task from the Tarcin Robotics IoT & Embedded Systems internship
(Advanced-Level task set: 5 Arduino Uno + 5 ESP32, November 2026).


> **Evidence note:** the Working Document marks this task's sketch as a reference implementation, not a verified run - no task-specific execution capture was available when the report was written.

## Working Document entry

9. WiFi Web Page Drive Controller
Learning outcomes
The reference task demonstrates WiFi setup, HTTP command handling and differential motor control. Separate left/right
motor states produce forward, reverse and turning commands. A Stop command is needed as a distinct state. The local
web dashboard and motor widgets must both be observed to verify a command.

Implementation
Reference implementation, not a verified run: an ESP32 joins WiFi and serves a control page containing Forward, Left,
Stop, Right and Reverse buttons, with keyboard controls. Requests from the page are handled by the ESP32 and
translated into L298N input states for two DC motors. The dashboard address comes from the running serial output. No
task-specific complete sketch, saved ESP32 project or execution capture has been supplied here, so there is no
supported claim that this build has been tested.

Connections
Official reference assignments: L298N IN1 -> GPIO12, IN2 -> GPIO14, IN3 -> GPIO27, IN4 -> GPIO26; driver GND -> ESP32
GND. Two motors connect to the two L298N output pairs. These are guide assignments, not confirmed actual wiring.
Hardware motor power must be suitable for the driver/motors and share ground with the ESP32; do not power motors
from a GPIO.

Observed results
No task-specific execution capture or complete run-used source is present in the available record. This task was not
found in the cloud browser project lists. The implementation description is therefore a reference design; successful
control, actual motor states and a saved implementation are not established.

Errors and simulator limitations
No exact compiler, runtime or website error is available for this ESP32 task. A missing evidence record is not classified as
a simulator bug.

Rectification and verification
No confirmed rectification is recorded.

Alternate approach
No executed alternate approach is documented.

Circuit and execution evidence

## Bug Report entry

Bug Title: D12, D14, D26 and D27 reported as used in code but not wired; WiFi wait loop not supported in
interpreted mode; both motors STOP.
Problem Description
On startup the serial prints the notice that the WiFi.status() wait loop is not supported in interpreted mode and the
connection is simulated asynchronously; the address prints 0.0.0.0 first, then 10.10.0.3. The warning banner names
D12, D14, D26 and D27 as used in code but not wired. Both motor widgets read STOP and the driver OFF. No move
command is shown, so STOP alone is not a defect, but command-to-motor response and web control are not
demonstrated. Status: open; no wiring audit or retest is recorded.
Connections:
   • Board: ESP32 DevKit
   • Modules: L298N driver, two DC motors
      ◦ L298N: IN1 → GPIO12, IN2 → GPIO14, IN3 → GPIO27, IN4 → GPIO26
      ◦ Driver GND → ESP32 GND (common ground)
      ◦ Two motors → the two L298N output pairs
Circuit diagram:

Serial monitor:

Actual Output:
   • Serial shows the WiFi wait-loop notice, then 0.0.0.0 followed by 10.10.0.3.
   • Both motors STOP, driver OFF; pin warnings on D12/D14/D26/D27.
Expected Output:
   • The web page buttons (Forward / Left / Stop / Right / Reverse) should set the L298N inputs and drive both
   motors.
   • WiFi should connect and serve the control dashboard at the printed address.
