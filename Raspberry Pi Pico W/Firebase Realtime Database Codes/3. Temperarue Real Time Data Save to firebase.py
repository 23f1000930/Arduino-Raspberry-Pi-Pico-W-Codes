import time
import network
import urequests
import json
import machine

# WiFi credentials
WIFI_SSID = "ccl"
WIFI_PASSWORD = "alpha109"

# Firebase credentials
API_KEY = "AIzaSyBU1X2P83iW6llsSmLDz418QY0-LS06IUw"
DATABASE_URL = "https://temppicow-default-rtdb.asia-southeast1.firebasedatabase.app/"  # Replace with your Firebase Realtime Database URL
FIREBASE_AUTH = "0avkBIfd68SUtRzaf7uilKqRAu2JpqeYhAZIM4Jn"  # Optional for basic security

# Connect to WiFi
def connect_wifi():
    wlan = network.WLAN(network.STA_IF)
    wlan.active(True)
    wlan.connect(WIFI_SSID, WIFI_PASSWORD)
    
    while not wlan.isconnected():
        print("Connecting to WiFi...")
        time.sleep(1)
    
    print("Connected to WiFi")
    print("IP Address:", wlan.ifconfig()[0])

# Send data to Firebase Realtime Database
def send_data(path, data):
    url = f"{DATABASE_URL}/{path}.json"
    if FIREBASE_AUTH:
        url += f"?auth={FIREBASE_AUTH}"

    headers = {"Content-Type": "application/json"}
    
    try:
        response = urequests.put(url, data=json.dumps(data), headers=headers)
        print("Data sent to Firebase")
        print("Response:", response.text)
        response.close()
    except Exception as e:
        print(f"Error sending data: {e}")

# Sensor setup
adcpin = 4
sensor = machine.ADC(adcpin)

def read_temperature():
    adc_value = sensor.read_u16()
    volt = (3.3 / 65535) * adc_value
    temperature = 27 - (volt - 0.706) / 0.001721
    return round(temperature, 1)

def format_time(timestamp):
    tm = time.localtime(timestamp)
    print("TMMMMMMMMM",tm)
    # tm returns a tuple (year, month, day, hour, minute, second, weekday, yearday)
    return "{:04d}-{:02d}-{:02d} {:02d}:{:02d}:{:02d}".format(tm[0], tm[1], tm[2], tm[3], tm[4], tm[5])
# Main function
def main():
    connect_wifi()
    
    while True:
        # Read temperature
        temperature = read_temperature()
        timestamp = int(time.time())  # Get a unique timestamp as an ID
        human_readable_time = format_time(timestamp)

        print(f"Temperature: {temperature}°C at {timestamp}")
        
        # Create a data object with timestamp and temperature
        data = {
            "temperature": temperature,
            "timestamp": timestamp,
            "human_readable_time":human_readable_time
        }
        
        # Send data to Firebase with a unique path based on the timestamp
        send_data(f"Temp/{timestamp}", data)
        
        time.sleep(8)  # Delay of 20 seconds

# Run the main function
main()
