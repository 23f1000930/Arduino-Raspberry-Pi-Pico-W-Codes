from machine import Pin, PWM
from time import sleep

# Motor pins
in1 = Pin(3, Pin.OUT)  # IN3 connected to GPIO 14
in2 = Pin(4, Pin.OUT)  # IN4 connected to GPIO 15
enb1 = PWM(Pin(2))
enb1.freq(1000)
in3 = Pin(6, Pin.OUT)  # IN3 connected to GPIO 14
in4 = Pin(7, Pin.OUT)  # IN4 connected to GPIO 15
enb2 = PWM(Pin(8))      # ENB connected to GPIO 13 for PWM control
enb2.freq(1000)          # Set PWM frequency to 1 kHz
# Motor functions
def motor_forward(speed):
    in1.low()         
    in2.high() 
    in3.high()          
    in4.low()          
    enb1.duty_u16(speed) 
    enb2.duty_u16(speed)
def motor_backward(speed):
    in1.high()         
    in2.low() 
    in3.low()          
    in4.high()          
    enb1.duty_u16(speed) 
    enb2.duty_u16(speed)
def motor_right(speed):
    in1.low()         
    in2.high() 
    in3.low()          
    in4.high()          
    enb1.duty_u16(speed) 
    enb2.duty_u16(speed)
def motor_left(speed):
    in1.high()         
    in2.low() 
    in3.high()          
    in4.low()          
    enb1.duty_u16(speed) 
    enb2.duty_u16(speed) 
def motor_stop():
    in1.low()         
    in2.low() 
    in3.low()          
    in4.low()          
    enb1.duty_u16(0) 
    enb2.duty_u16(0) # Main loop to test motor# Main loop to test motor
try:
    while True:
        i=int(input("Enter Move:"))
        if i==1:
            print("Moving forward")
            motor_forward(32768)  # Set speed to 50% (PWM value)
        elif i==0:    
            print("Stopping")
            motor_stop()
        elif i== 2:
            print("Moving backward")
            motor_backward(32768)  # Set speed to 50% (PWM value)
        elif i== 5:
            print("Moving right")
            motor_right(32768)  # Set speed to 50% (PWM value)
        elif i== 4:
            print("Moving left")
            motor_left(32768)  # Set speed to 50% (PWM value)     
except KeyboardInterrupt:
    motor_stop()
    print("Program stopped")
#f---------ri
    #b===========l
    


