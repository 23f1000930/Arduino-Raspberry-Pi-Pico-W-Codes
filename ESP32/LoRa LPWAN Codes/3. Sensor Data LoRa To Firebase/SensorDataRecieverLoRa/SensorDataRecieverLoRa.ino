#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include "time.h"
#include <SPI.h>
#include <LoRa.h>

// Define the pins used by the LoRa module
#define ss 15
#define rst 16
#define dio0 2
#define ledg D3

//Sensor Data Initialization
int counter = 0;
int Soil_Moisture = 0;
int Soil_Temperature = 0;
int Env_Temperature = 0;
int Env_Humidity = 0;
int Air_Sensor = 0;
int Rain_Sensor = 0;
int Water_Level = 0;

// WiFi credentials
const char* WIFI_SSID = "real";
const char* WIFI_PASSWORD = "12345678";

//For fetching time from ntp server
const char* ntpServer = "pool.ntp.org";
const long  gmtOffset_sec = 19800;           // Adjust this to your time zone's GMT offset
const int   daylightOffset_sec = 0;      // Adjust for daylight saving if applicable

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

//Fetching time thorugh NTP servers
String printLocalTime()
{
   struct tm timeinfo;
   if(!getLocalTime(&timeinfo)){
      Serial.println("Failed to obtain time");
      return "";
   }

   // Create a buffer to hold the formatted time
   char timeStringBuff[64];
   
   // Format the time into the buffer
   strftime(timeStringBuff, sizeof(timeStringBuff), "%d-%b-%Y//%H:%M:%S", &timeinfo);

   // Print the formatted time
   Serial.println(timeStringBuff);
   return String(timeStringBuff);
}
void setup() {
  pinMode(ledg, OUTPUT);
  digitalWrite(ledg, LOW);
  // Initialize Serial Monitor
  Serial.begin(115200);

  connect_wifi();

  // Initialize and get the time from NTP
   configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
   printLocalTime();

  while (!Serial);

  // Setup LoRa transceiver module
  LoRa.setPins(ss, rst, dio0);

  // Attempt to start LoRa module
  while (!LoRa.begin(433E6)) { // Use 433E6, 866E6, or 915E6 based on your region
    Serial.println("LoRa initialization failed. Trying again...");
    delay(500);
  }

  // Change sync word (0xF3) to match the sender
  LoRa.setSyncWord(0xF3);
  LoRa.setSpreadingFactor(7);

  Serial.println("LoRa Initialized Successfully!");
  Serial.println("Waiting for messages...");
}

void loop() {
  int pos1, pos2, pos3, pos4, pos5,pos6,pos7;
  // Try to parse packet
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    // received a packet
    Serial.print("Received packet:  ");
    String LoRaData = LoRa.readString();
    Serial.print(LoRaData);
    // read packet
    while (LoRa.available()) {
      Serial.println((char)LoRa.read());
    }

    pos1 = LoRaData.indexOf('*');
    pos2 = LoRaData.indexOf('!');
    pos3 = LoRaData.indexOf('@');
    pos4 = LoRaData.indexOf('#');
    pos5 = LoRaData.indexOf('$');
    pos6 = LoRaData.indexOf('%');
    pos7 = LoRaData.indexOf('^');

    counter = LoRaData.substring(0, pos1).toInt();
    Soil_Moisture = LoRaData.substring(pos1 + 1, pos2).toInt();
    Soil_Temperature = LoRaData.substring(pos2 + 1, pos3).toInt();
    Env_Temperature = LoRaData.substring(pos3 + 1, pos4).toInt();
    Env_Humidity = LoRaData.substring(pos4 + 1, pos5).toInt();
    Air_Sensor = LoRaData.substring(pos5 + 1, pos6).toInt();
    Rain_Sensor = LoRaData.substring(pos6 + 1, pos7).toInt();
    Water_Level = LoRaData.substring(pos7 + 1, LoRaData.length()).toInt();

    //0
    Serial.print("Packet No. :");
    Serial.println(counter);
    //1
    Serial.print("Soil_Moisture: ");
    Serial.println(Soil_Moisture);
    //2
    Serial.print("Soil_Temperature: ");
    Serial.println(Soil_Temperature);
    //3
    Serial.print("Env_Temperature: ");
    Serial.println(Env_Temperature);
    //4
    Serial.print("Env_Humidity: ");
    Serial.println(Env_Humidity);
    //5
    Serial.print("Air_Sensor: ");
    Serial.println(Air_Sensor);
    //6
    Serial.print("Rain_Sensor: ");
    Serial.println(Rain_Sensor);
    //7
    Serial.print("Water_Level: ");
    Serial.println(Water_Level);

    // Get timestamp
    String formattedTime = printLocalTime();

    // Create JSON data
    DynamicJsonDocument doc(256);
    doc["Soil_Moisture"] = Soil_Moisture;
    doc["Soil_Temperature"] = Soil_Temperature;
    doc["Env_Temperature"] = Env_Temperature;
    doc["Env_Humidity"] = Env_Humidity;
    doc["Air_Sensor"] = Air_Sensor;
    doc["Rain_Sensor"] = Rain_Sensor;
    doc["Water_Level"] = Water_Level;
    String jsonData;
    serializeJson(doc, jsonData);

    // Send data to Firebase
    send_data("SensorData/Node1/" + formattedTime, jsonData);
    
    if (Soil_Moisture==1){
      delay(100);
      digitalWrite(ledg,HIGH);
    }
    delay(500);
    digitalWrite(ledg,LOW);
    
    // Print RSSI of packet
    Serial.print("' with RSSI ");
    Serial.println(LoRa.packetRssi());
    Serial.println();
  }
}