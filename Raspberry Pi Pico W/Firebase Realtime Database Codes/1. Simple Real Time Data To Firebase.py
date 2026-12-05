import time
import network
import urequests
import json

# WiFi credentials
WIFI_SSID = "real"
WIFI_PASSWORD = "12345678"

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

# Main function
def main():
    connect_wifi()
    
    count = 0
    while True:
        # Send integer data to Firebase
        send_data("test/int", count)
        print(f"Sent count: {count}")
        
        # Send floating point data to Firebase
        send_data("test/float", round(0.01 + count / 100, 2))
        print(f"Sent float: {round(0.01 + count / 100, 2)}")
        
        count += 1
        time.sleep(15)  # Send data every 15 seconds

# Run the main function
main()
