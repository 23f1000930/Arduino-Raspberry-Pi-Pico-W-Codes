import machine
import time

# Define the ADC pin
adc = machine.ADC(28)

# Define a function to read the sensor value
def read_sensor():
    sensor_value = adc.read_u16()  # Read the analog value
    return sensor_value

# Main loop
while True:
    sensor_value = read_sensor()
    print("Sensor Value:", sensor_value)
    time.sleep(1)  # Wait for 1 second before the next reading
