import machine
import time
servoPin1=18
servoPin2=19

servo1=machine.PWM(machine.Pin(servoPin1))
servo2=machine.PWM(machine.Pin(servoPin2))
servo1.freq(50)
servo2.freq(50)
def dualservo(servoName):
    if servoName=='1':servo=servo1
    elif servoName=='2':servo=servo2
    angle=int(input('What Angle do You Desire for servo 1? '))
    writeVal=6553/180*angle+1638
    servo.duty_u16(int(writeVal))
    time.sleep(.04)
    
while True:
    dualservo(input("Which servo you want to operate?"))
    time.sleep(.04)