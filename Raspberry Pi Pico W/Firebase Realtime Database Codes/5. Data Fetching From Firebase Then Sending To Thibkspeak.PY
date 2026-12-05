import time
import urequests  # Use requests instead of urequests
import json

# Firebase credentials
DATABASE_URL = "https://botcontrolling-default-rtdb.asia-southeast1.firebasedatabase.app"
FIREBASE_AUTH = "5lsGlHTkKufVqSp9xHGbEhZAzQokPLeiCfHvbMSv"

# ThingSpeak credentials
THINGSPEAK_API_KEY = "V2CY35ZQ9Y2VIRAH"  # Replace with your ThingSpeak Write API Key
THINGSPEAK_URL = "https://api.thingspeak.com/update"

# Retrieve data from Firebase
def retrieve_data(path):
    url = f"{DATABASE_URL}/{path}.json"
    if FIREBASE_AUTH:
        url += f"?auth={FIREBASE_AUTH}"

    try:
        response = requests.get(url)  # Use requests.get instead of urequests.get
        print("Data retrieved from Firebase")
        data = json.loads(response.text)
        response.close()
        return data
    except Exception as e:
        print(f"Error retrieving data: {e}")
        return None

# Send temperature data to ThingSpeak
def send_to_thingspeak(temperature):
    try:
        payload = {
            'api_key': THINGSPEAK_API_KEY,
            'field1': temperature
        }
        response = requests.get(THINGSPEAK_URL, params=payload)  # Use requests.get
        print(f"Data sent to ThingSpeak: {response.text}")
        response.close()
    except Exception as e:
        print(f"Error sending data to ThingSpeak: {e}")

# Main function
def main():
    while True:
        # Retrieve temperature data from Firebase
        data = retrieve_data("Temp")
        print(data)
        # Iterate through the Firebase data and send it to ThingSpeak
        if data:
            for timestamp, entry in data.items():
                temperature = entry.get("temperature")
                print(f"Temperature: {temperature}°C at {timestamp}")
                
                # Send data to ThingSpeak
                send_to_thingspeak(temperature)
                
                time.sleep(20)  # ThingSpeak allows updates every 15-20 seconds

# Run the main function
main()
