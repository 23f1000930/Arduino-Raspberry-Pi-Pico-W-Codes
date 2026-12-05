from machine import Pin
import time
led1=Pin('GPIO14',Pin.OUT)
led2=Pin('GPIO15',Pin.OUT)
while True:
    led1.value(1)
    led2.value(0)
    time.sleep(0.03)
    led1.value(0)
    led2.value(1)
    time.sleep(0.03)
