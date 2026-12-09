from machine import Pin
from time import sleep

# Project 2: Three LED Blinking on Raspberry Pi Pico
# GP13 -> 220 ohm -> red LED, GP14 -> yellow LED, GP15 -> green LED
red = Pin(13, Pin.OUT)
yellow = Pin(14, Pin.OUT)
green = Pin(15, Pin.OUT)

while True:
    red.value(1)
    sleep(1)
    red.value(0)

    yellow.value(1)
    sleep(1)
    yellow.value(0)

    green.value(1)
    sleep(1)
    green.value(0)
