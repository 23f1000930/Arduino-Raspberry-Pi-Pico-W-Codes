#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>

// WiFi credentials
const char* WIFI_SSID = "ccl";
const char* WIFI_PASSWORD = "alpha109";

// Firebase credentials
const String DATABASE_URL = "https://botcontrolling-default-rtdb.asia-southeast1.firebasedatabase.app/";  // Replace with your Firebase Realtime Database URL
const String FIREBASE_AUTH = "5lsGlHTkKufVqSp9xHGbEhZAzQokPLeiCfHvbMSv";  // Optional for basic security

WiFiClientSecure wifiClient; // Use WiFiClientSecure for HTTPS

// Connect to WiFi
void connect_wifi() {
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  
  while (WiFi.status() != WL_CONNECTED) {
    Serial.println("Connecting to WiFi...");
    delay(1000);
  }

  Serial.println("Connected to WiFi");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

// Receive data from Firebase Realtime Database
String receive_data(const String& path) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = DATABASE_URL + path + ".json?auth=" + FIREBASE_AUTH;

    // Start HTTP connection with WiFiClientSecure
    wifiClient.setInsecure(); // Use insecure connection; disable SSL verification for testing
    http.begin(wifiClient, url); // Correct HTTPS connection
    
    int httpResponseCode = http.GET();
    
    if (httpResponseCode > 0) {
      String response = http.getString();
      Serial.println("Data received from Firebase:");
      Serial.println(response);
      return response; // Return the received JSON data
    } else {
      Serial.println("Error receiving data. HTTP response code: " + String(httpResponseCode));
    }

    http.end();  // End HTTP connection
  } else {
    Serial.println("WiFi Disconnected");
  }

  return ""; // Return empty string in case of failure
}

void setup() {
  // Initialize Serial Monitor
  Serial.begin(115200);

  connect_wifi();
}

void loop() {
   // Example: Receive data from Firebase
  String data = receive_data("Movement/value");
  Serial.println(data);
  if (data != "") {
    // Parse JSON data (optional)
    StaticJsonDocument<200> doc;
    DeserializationError error = deserializeJson(doc, data);

    if (!error) {
      // Access the received JSON values
      const char* value = doc["value"]; // Replace "key" with the actual key in your JSON
      Serial.print("Value: ");
      Serial.println(value);
    } else {
      Serial.println("Error parsing JSON data");
    }
  }

  delay(5000); // Wait before the next request

}