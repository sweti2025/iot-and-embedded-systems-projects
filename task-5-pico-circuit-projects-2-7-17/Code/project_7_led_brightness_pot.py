from machine import Pin, ADC, PWM
from time import sleep

# Project 7: LED brightness control with a potentiometer (Raspberry Pi Pico)
# Potentiometer: 3V3, GND, wiper (SIG) -> GP26 (ADC0)
# LED: GP15 -> 220 ohm resistor -> LED -> GND
pot = ADC(Pin(26))
led = PWM(Pin(15))
led.freq(1000)

while True:
    value = pot.read_u16()
    led.duty_u16(value)
    print("Brightness:", value)
    sleep(0.1)
