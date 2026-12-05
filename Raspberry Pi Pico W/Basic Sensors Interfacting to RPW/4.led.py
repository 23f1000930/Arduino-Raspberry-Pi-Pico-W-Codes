from machine import Pin
import time
led1=Pin('GPIO15',Pin.OUT)
while True:
    led1.value(1)
    time.sleep(0.5)
    led1.value(0)
    time.sleep(0.5)