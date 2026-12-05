from machine import Pin, PWM
import utime

# Define pin numbers
SERVO_PIN = 0
ULTRASONIC_SENSOR_TRIG = 2
ULTRASONIC_SENSOR_ECHO = 3
MAX_REGULAR_MOTOR_SPEED = 150
MAX_MOTOR_ADJUST_SPEED = 200
DISTANCE_TO_CHECK = 30

# Right motor
enableRightMotor = PWM(Pin(4))
rightMotorPin1 = Pin(6, Pin.OUT)
rightMotorPin2 = Pin(7, Pin.OUT)

# Left motor
enableLeftMotor = PWM(Pin(5))
leftMotorPin1 = Pin(8, Pin.OUT)
leftMotorPin2 = Pin(9, Pin.OUT)

# Servo motor
servo = PWM(Pin(SERVO_PIN))

def ultra(trigger, echo):
    trigger.low()
    utime.sleep_us(2)
    trigger.high()
    utime.sleep_us(5)
    trigger.low()
    while echo.value() == 0:
        signaloff = utime.ticks_us()
    while echo.value() == 1:
        signalon = utime.ticks_us()
    timepassed = signalon - signaloff
    distance = (timepassed * 0.0343) / 2
    print("The distance from object is ", distance, "cm")
    return distance

def servoRot(ang):
    writeVal = 6553 / 180 * ang + 1638
    servo.duty_u16(int(writeVal))
    utime.sleep(.02)

def rotateMotor(rightMotorSpeed, leftMotorSpeed):
    if rightMotorSpeed < 0:
        rightMotorPin1.low()
        rightMotorPin2.high()
    elif rightMotorSpeed >= 0:
        rightMotorPin1.high()
        rightMotorPin2.low()

    if leftMotorSpeed < 0:
        leftMotorPin1.low()
        leftMotorPin2.high()
    elif leftMotorSpeed >= 0:
        leftMotorPin1.high()
        leftMotorPin2.low()

    enableRightMotor.duty_u16(abs(rightMotorSpeed))
    enableLeftMotor.duty_u16(abs(leftMotorSpeed))

def setup():
    rightMotorPin1.value(0)
    rightMotorPin2.value(0)
    leftMotorPin1.value(0)
    leftMotorPin2.value(0)

    servo.freq(50)
    servoRot(90)
    rotateMotor(0, 0)

def loop():
    distance = ultra(Pin(ULTRASONIC_SENSOR_TRIG, Pin.OUT), Pin(ULTRASONIC_SENSOR_ECHO, Pin.IN))

    if 0 < distance < DISTANCE_TO_CHECK:
        rotateMotor(0, 0)
        utime.sleep_ms(500)

        rotateMotor(-MAX_MOTOR_ADJUST_SPEED, -MAX_MOTOR_ADJUST_SPEED)
        utime.sleep_ms(200)

        rotateMotor(0, 0)
        utime.sleep_ms(500)

        servoRot(180)
        utime.sleep_ms(500)
        distanceLeft = ultra(Pin(ULTRASONIC_SENSOR_TRIG, Pin.OUT), Pin(ULTRASONIC_SENSOR_ECHO, Pin.IN))

        servoRot(0)
        utime.sleep_ms(500)
        distanceRight = ultra(Pin(ULTRASONIC_SENSOR_TRIG, Pin.OUT), Pin(ULTRASONIC_SENSOR_ECHO, Pin.IN))

        servoRot(90)
        utime.sleep_ms(500)

        if distanceLeft == 0:
            rotateMotor(-MAX_MOTOR_ADJUST_SPEED, MAX_MOTOR_ADJUST_SPEED)
            utime.sleep_ms(200)
        elif distanceRight == 0:
            rotateMotor(MAX_MOTOR_ADJUST_SPEED, -MAX_MOTOR_ADJUST_SPEED)
            utime.sleep_ms(200)
        elif distanceLeft >= distanceRight:
            rotateMotor(-MAX_MOTOR_ADJUST_SPEED, MAX_MOTOR_ADJUST_SPEED)
            utime.sleep_ms(200)
        else:
            rotateMotor(MAX_MOTOR_ADJUST_SPEED, -MAX_MOTOR_ADJUST_SPEED)
            utime.sleep_ms(200)
        rotateMotor(0, 0)
        utime.sleep_ms(200)
    else:
        rotateMotor(MAX_REGULAR_MOTOR_SPEED, MAX_REGULAR_MOTOR_SPEED)

setup()
while True:
    loop()
