from machine import Pin, ADC, PWM
from time import sleep

# Project 17: Joystick controlled servo (Raspberry Pi Pico)
# Joystick: GND, +5V pin to 3V3(OUT), VRX -> GP26 (ADC0)
# Servo: signal -> GP16, V+ -> VBUS (5V), GND -> GND
joystick = ADC(Pin(26))
servo = PWM(Pin(16))
servo.freq(50)

while True:
    value = joystick.read_u16()
    angle = value * 180 // 65535
    duty = int(1638 + (angle / 180) * 6553)
    servo.duty_u16(duty)
    print("Joystick:", value, "Servo Angle:", angle)
    sleep(0.05)
