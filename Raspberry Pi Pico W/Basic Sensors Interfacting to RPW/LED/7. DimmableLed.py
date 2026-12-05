from machine import PWM, Pin
from time import sleep
outPin=15
analogOut=PWM(Pin(outPin))
analogOut.freq(20)
analogOut.duty_u16(0)
while True:
    myVoltage=float(input('What Voltage Would You Like? '))
    pwmVal=(65550/3.3)*myVoltage
    analogOut.duty_u16(int(pwmVal))