# 130 - Light-Seeking Robotic Bug with Web Status (ESP32)

MbedO simulator task from the Tarcin Robotics IoT & Embedded Systems internship
(Advanced-Level task set: 5 Arduino Uno + 5 ESP32, November 2026).


## Working Document entry

11. Light-Seeking Robotic Bug with Web Status

Learning outcomes
The task compares two analog light readings and uses their difference to select a differential steering state, with low-light stopping
and web status output. It also demonstrates the difference between a successful build, a running loop and a verified control
response. Persistence is a separate test: a saved entry alone does not prove the full firmware survived.

Implementation
The assisted draft used an ESP32, two LDR modules, an L298N and two motors. Its backup code maps GPIO34/35 ADC readings to
percentages and defines stop/forward/left/right actions with status endpoints. The historical run built with six components/16 wires
but repeated L=99 R=99 D=0 K=1 A=0 and remained stopped; steering was not verified. The later cloud audit found three incomplete
copies: a default sketch with two components/no wires, a six-component/16-wire WebServer stub, and a six-component/14-wire
default sketch. None retained the full light-seeking logic. The backup must not be described as already restored or saved.

Connections
Backup-code assignments: left LDR analog output -> GPIO34, right -> GPIO35; L298N IN1 -> GPIO27, IN2 -> GPIO26, IN3 -> GPIO25,
IN4 -> GPIO33. The historical module build used LDR VCC -> 3V3 and GND -> GND, with motor outputs on the driver pairs. This differs
from the guide's bare-photoresistor/voltage-divider description. Current cloud copies are incomplete; these assignments do not
certify a complete current project.

Observed results
The historical assisted draft built with six components and 16 wires and produced repeated L=99 R=99 D=0 K=1 A=0 telemetry. The
motors remained stopped; light-seeking steering was not verified. At the later cloud check around 20:27 IST, none of the three cloud
copies contained the full light-seeking firmware. One had two components/no wires and a default sketch; another had six
components/16 wires with only a WebServer stub; the third had six components/14 wires and a default sketch. The source
reproduced below is the retained historical backup, not proof of a restored or saved current project.

Errors and simulator limitations
The historical run did not exercise steering. Equal light readings and the STOP telemetry do not explain the root cause. In the retained
backup, the low-light test uses readings below 20, so the historical combination L=99/R=99 with K=1 is not explained by the intended
arithmetic alone. Runtime interpretation, sensor behavior and the exact executed state remain unresolved. All current cloud copies
inspected were incomplete.

Rectification and verification
No confirmed functional fix or complete persistence recovery is recorded. The backup has not been represented as restored.
Changing left/right light independently, comparing raw and mapped values and confirming the motor state would be diagnostic tests,
not tests already completed.

Alternate approach
Two LDR modules were used in the historical assisted build instead of the guide's bare-photoresistor arrangement. This substitution
and the saved-copy gap remain disclosed; a successful alternate light-seeking result is not claimed.

Circuit and execution evidence

## Bug Report entry

Bug Title: Run stays in STOP with repeated L=99 R=99 D=0 K=1 A=0; no left/right light-seeking shown;
GPIO25/26/27/33 pin warnings remain.
Problem Description
The robot should compare the left and right LDR readings and steer toward the brighter side, stopping in low light.
The captured run stays in STOP: motors STOP, driver OFF, and the serial repeats L=99 R=99 D=0 K=1 A=0. K=1 is not
explained by the below-20 low-light condition alone; the cause is unresolved. The 20:27 cloud check found
incomplete saved copies (no wires; a WebServer stub; default setup/loop), so a complete saved project is not
established.
Connections:
   • Board: ESP32 DevKit
   • Modules: two LDR modules, L298N driver, two DC motors
      ◦ Left LDR analog out → GPIO34; right LDR analog out → GPIO35
      ◦ LDR modules: VCC → 3V3, GND → GND
      ◦ L298N: IN1 → GPIO27, IN2 → GPIO26, IN3 → GPIO25, IN4 → GPIO33
Circuit diagram:

Serial monitor:

Actual Output:
   • Motors STOP and driver OFF throughout the captured run.
   • Serial repeats L=99 R=99 D=0 K=1 A=0; no steering observed.
Expected Output:
   • Unequal light should steer the robot left or right toward the brighter side.
   • Equal bright light should run it forward; low light on both sides should stop it, with the web status updating.
