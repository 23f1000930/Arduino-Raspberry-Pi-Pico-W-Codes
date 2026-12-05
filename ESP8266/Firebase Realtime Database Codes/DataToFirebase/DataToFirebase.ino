#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>

// WiFi credentials
const char* WIFI_SSID = "ccl";
const char* WIFI_PASSWORD = "alpha109";

// Firebase credentials
const String DATABASE_URL = "https://temppicow-default-rtdb.asia-southeast1.firebasedatabase.app/";  // Replace with your Firebase Realtime Database URL
const String FIREBASE_AUTH = "0avkBIfd68SUtRzaf7uilKqRAu2JpqeYhAZIM4Jn";  // Optional for basic security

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

// Send data to Firebase Realtime Database
void send_data(const String& path, const String& jsonData) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = DATABASE_URL + path + ".json?auth=" + FIREBASE_AUTH;

    // Start HTTP connection with WiFiClientSecure
    wifiClient.setInsecure(); // Use insecure connection; disable SSL verification for testing
    http.begin(wifiClient, url); // Correct HTTPS connection
    
    http.addHeader("Content-Type", "application/json");
    
    int httpResponseCode = http.PUT(jsonData);
    
    if (httpResponseCode > 0) {
      String response = http.getString();
      Serial.println("Data sent to Firebase");
      Serial.println("Response: " + response);
    } else {
      Serial.println("Error sending data. HTTP response code: " + String(httpResponseCode));
    }

    http.end();  // End HTTP connection
  } else {
    Serial.println("WiFi Disconnected");
  }
}

// Sensor setup (dummy sensor data for illustration)
int read_sensor1_data() { return 1; }
int read_sensor2_data() { return 2; }
int read_sensor3_data() { return 3; }
int read_sensor4_data() { return 4; }
int read_sensor5_data() { return 5; }
int read_sensor6_data() { return 6; }

// Format timestamp (in UNIX format) to a readable string
String format_time(unsigned long timestamp) {
  time_t rawTime = timestamp;
  struct tm* timeInfo = localtime(&rawTime);
  char buffer[25];
  strftime(buffer, sizeof(buffer), "%Y-%m-%d//%H:%M:%S", timeInfo);
  return String(buffer);
}

void setup() {
  Serial.begin(115200);
  connect_wifi();
}

void loop() {
  // Read sensor data
  int SENSOR1 = read_sensor1_data();
  int SENSOR2 = read_sensor2_data();
  int SENSOR3 = read_sensor3_data();
  int SENSOR4 = read_sensor4_data();
  int SENSOR5 = read_sensor5_data();
  int SENSOR6 = read_sensor6_data();

  // Get timestamp
  unsigned long timestamp = millis() / 1000;
  String formattedTime = format_time(timestamp);

  // Print sensor data to the Serial Monitor
  Serial.println("SENSOR1: " + String(SENSOR1));
  Serial.println("SENSOR2: " + String(SENSOR2));
  Serial.println("SENSOR3: " + String(SENSOR3));
  Serial.println("SENSOR4: " + String(SENSOR4));
  Serial.println("SENSOR5: " + String(SENSOR5));
  Serial.println("SENSOR6: " + String(SENSOR6));

  // Create JSON data
  DynamicJsonDocument doc(256);
  doc["SENSOR1"] = SENSOR1;
  doc["SENSOR2"] = SENSOR2;
  doc["SENSOR3"] = SENSOR3;
  doc["SENSOR4"] = SENSOR4;
  doc["SENSOR5"] = SENSOR5;
  doc["SENSOR6"] = SENSOR6;
  String jsonData;
  serializeJson(doc, jsonData);

  // Send data to Firebase
  send_data("SensorData/Node1/" + formattedTime, jsonData);

  delay(8000);  // Delay of 8 seconds
}
