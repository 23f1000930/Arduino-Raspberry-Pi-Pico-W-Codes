import time
import network
import urequests
import json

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
    print("URRRRRRRRRRRLLLL",url)

    headers = {"Content-Type": "application/json"}
    print("HEADERRRRR",headers)
    
    try:
        response = urequests.put(url, data=json.dumps(data), headers=headers)
        print("RESPONSEEEEE",response)
        print("Data sent to Firebase")
        print("Response:", response.text)
        response.close()
    except Exception as e:
        print(f"Error sending data: {e}")



adcpin = 4
sensor = machine.ADC(adcpin)
def ReadTemperature():
    adc_value = sensor.read_u16()
    volt = (3.3/65535) * adc_value
    temperature = 27 - (volt - 0.706)/0.001721
    return round(temperature, 1)
  
  
  
# Main function
def main():
    connect_wifi()
    
    count = 0
    while True:
        # Send integer data to Firebase
        
        
        temperature = ReadTemperature()
        print(temperature)
        send_data("Temp", temperature)
        time.sleep(2)  # Send data every 2 seconds

# Run the main function
main()

