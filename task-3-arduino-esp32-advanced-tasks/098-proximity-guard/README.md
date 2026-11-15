# 98 - Proximity Guard (Arduino Uno)

MbedO simulator task from the Tarcin Robotics IoT & Embedded Systems internship
(Advanced-Level task set: 5 Arduino Uno + 5 ESP32, November 2026).


## Working Document entry

5. Proximity Guard
Learning outcomes
This task uses ultrasonic pulse timing to measure distance and divide it into clear, approach and breach zones. It
demonstrates several coordinated outputs: LCD text, green/yellow/red LEDs, buzzer patterns and a relay. The supplied
captures establish the clear and approach states; they do not establish the breach test.

Implementation
The Uno sends a trigger pulse to the HC-SR04 and measures the echo return. The reference design uses a clear zone
above 80 cm, an approach zone from 30 to 80 cm, and a breach zone below 30 cm. The corresponding output changes
from green/clear to yellow/approach and then red/breach with an alarm and relay. The supplied screenshots show
Area: CLEAR at 253 cm and Approach:76cm / Stay back! at 76 cm. The exact complete sketch was not supplied, so other
branches remain design behavior rather than a completed test claim.

Connections
The visible sketch constants and official design assign HC-SR04 TRIG -> D2, ECHO -> D3; green LED -> D4, yellow -> D5,
red -> D6; relay IN -> D7; buzzer + -> D8; LCD SDA -> A4, SCL -> A5. Sensor, LCD and relay use 5V/GND rails; LED cathodes
return to GND through resistors. These are code/reference assignments, not a fresh endpoint audit of the saved project.

Observed results
The supplied running captures establish two states: Area: CLEAR at 253 cm and Approach:76cm / Stay back! at 76 cm.
Serial values match these conditions. No warning banner is visible in those frames. A breach-state execution is not
established by the supplied captures. The project was not found in the checked cloud browser lists; a device-local copy
may still exist.

Errors and simulator limitations
No specific fault is established by the clear and approach captures. The remaining breach zone lacks execution evidence.

Rectification and verification
No confirmed rectification is documented. The reference design includes a breach alarm and relay state, but those
outputs are not marked as tested.

Alternate approach
No alternate implementation is documented in the supplied evidence.

Circuit and execution evidence

## Bug Report entry

Bug Title: Breach (relay/alarm) state not demonstrated: captures show only CLEAR at 253 cm and Approach at 76
cm.
Problem Description
The HC-SR04 distance is divided into clear (above 80 cm), approach (30-80 cm) and breach (below 30 cm) zones.
The supplied captures show Area: CLEAR at 253 cm and Approach:76cm / Stay back! at 76 cm, matching the serial
values. No capture shows the breach state with the red LED, buzzer alarm and relay. This is a gap in testing
evidence, not a confirmed simulator fault.
Connections:
   • Board: Arduino Uno
   • Modules: HC-SR04 ultrasonic, 3 LEDs, relay, buzzer, 16x2 I2C LCD
      ◦ HC-SR04: TRIG → D2, ECHO → D3, VCC → 5V, GND → GND
      ◦ Green / yellow / red LED → D4 / D5 / D6 (cathodes to GND through resistors)
      ◦ Relay: IN → D7; Buzzer: + → D8
      ◦ LCD: SDA → A4, SCL → A5, VCC → 5V, GND → GND
Circuit diagram:

Serial monitor:

Actual Output:
   • LCD shows Area: CLEAR / Dist:253cm; serial prints Distance: 253 cm.
   • Second capture shows Approach: 76cm / Stay back!; serial prints Distance: 76 cm.
Expected Output:
   • Above 80 cm: green LED and Area: CLEAR; 30-80 cm: yellow LED and Approach / Stay back!.
   • Below 30 cm: red LED, buzzer alarm and relay activation.
