import machine
import time
servoPin=0


servo=machine.PWM(machine.Pin(servoPin))
servo.freq(50)
while True:
    angle=int(input('What Angle do You Desire for servo 1? '))
    writeVal=6553/180*angle+1638
    servo.duty_u16(int(writeVal))
    time.sleep(.02)