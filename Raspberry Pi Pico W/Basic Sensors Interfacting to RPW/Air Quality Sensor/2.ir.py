import machine
import time

# Define the pin for the IR flame sensor
ir_pin = machine.Pin(16, machine.Pin.IN)

# Define a function to read the sensor value
def read_sensor():
    return ir_pin.value()  # Read the digital value

# Main loop
while True:
    flame_detected = read_sensor()
    if flame_detected:
        print("Fire detected!")
    else:
        print("No fire detected")
    time.sleep(1)  # Wait for 1 second before the next reading
