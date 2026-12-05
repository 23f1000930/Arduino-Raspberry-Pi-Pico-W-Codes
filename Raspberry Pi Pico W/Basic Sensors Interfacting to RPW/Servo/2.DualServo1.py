import machine
import time
servoPin1=18
servoPin2=19

servo1=machine.PWM(machine.Pin(servoPin1))
servo2=machine.PWM(machine.Pin(servoPin2))
servo1.freq(50)
servo2.freq(50)
while True:
    which=int(input("Which servo you want to operate?"))
    if which==1:
        angle=int(input('What Angle do You Desire for servo 1? '))
        writeVal=6553/180*angle+1638
        servo1.duty_u16(int(writeVal))
        time.sleep(.02)
    elif which==2:
        angle=int(input('What Angle do You Desire for servo 2? '))
        writeVal=6553/180*angle+1638
        servo2.duty_u16(int(writeVal))
        time.sleep(.02)