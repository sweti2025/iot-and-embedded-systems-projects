# 132 - Servo Robotic Arm with Web Sliders (ESP32)

MbedO simulator task from the Tarcin Robotics IoT & Embedded Systems internship
(Advanced-Level task set: 5 Arduino Uno + 5 ESP32, November 2026).


## Working Document entry

13. Servo Robotic Arm with Web Sliders
Learning outcomes
The reference task controls three independent servo channels from a web interface. It covers mapping 0-180 degree
slider values to servo commands, parsing HTTP parameters and checking each joint separately. A successful web request
or changing number is not proof of visible servo movement.

Implementation
Reference implementation, not a verified run: an ESP32 uses ESP32Servo to attach three servos representing base,
shoulder and elbow. It joins WiFi and serves three web sliders. Slider requests carry the joint angles to the ESP32, which
updates the corresponding servo output. The three widgets should be observed at distinct commanded angles. No task-
specific full code or execution evidence has been supplied here, and the project was not found in the checked saved-
project list; device-local copies may differ.

Connections
Official reference: base servo signal -> GPIO12, shoulder -> GPIO13, elbow -> GPIO14. Servo grounds share the ESP32
ground. The guide recommends a separate suitable 5V supply for hardware servos, not the GPIO/3V3 rail. These are
reference assignments only; actual servo signal and power wiring has not been verified.

Observed results
No task-specific full sketch, slider test or servo-motion evidence is present in the available record. The project was not
found in the checked cloud browser lists. This report describes the official reference design without classifying it as a
completed execution.

Errors and simulator limitations
No task-specific compiler, runtime or servo-motion fault is documented.

Rectification and verification
No confirmed rectification is recorded.

Alternate approach
No executed alternate approach is documented.

Circuit and execution evidence

## Bug Report entry

Bug Title: Interpreted-mode WiFi wait-loop notice on startup; slider-to-servo movement not demonstrated in the
supplied capture.
Problem Description
The run starts with the serial notice that the WiFi wait loop is not supported in interpreted mode; the address
prints 0.0.0.0 first, then 10.10.0.3. Three servo widgets show base, shoulder and elbow at the default 90/90/90
with no warning banner. No sequence of angle changes is supplied, so slider interaction and the movement of each
servo stay unverified. The startup notice is a runtime limitation, not a compile failure.
Connections:
   • Board: ESP32 DevKit
   • Modules: three servos (base, shoulder, elbow)
      ◦ Base servo signal → GPIO12; shoulder → GPIO13; elbow → GPIO14
      ◦ Servo grounds share the ESP32 ground
      ◦ Default angles 90/90/90; HTTP handlers read slider values and call Servo.write()
Circuit diagram:

Serial monitor:

Actual Output:
   • Running with three servo widgets at 90/90/90 and no warning banner.
   • Serial shows the wait-loop notice, then 0.0.0.0 followed by 10.10.0.3.
Expected Output:
   • Each web slider (0-180 degrees) should move its servo to the commanded angle.
   • The three joints should be observable at distinct commanded angles.
