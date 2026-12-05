#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>

#define ENA   14          // Enable/speed motors Right        GPIO14(D5)
#define ENB   12          // Enable/speed motors Left         GPIO12(D6)
#define IN_1  15          // L298N in1 motors Rightx          GPIO15(D8)
#define IN_2  13          // L298N in2 motors Right           GPIO13(D7)
#define IN_3  2           // L298N in3 motors Left            GPIO2(D4)
#define IN_4  0           // L298N in4 motors Left            GPIO0(D3)
int speedCar = 800;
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

void goRight(){ 

      digitalWrite(IN_1, LOW);
      digitalWrite(IN_2, HIGH);
      analogWrite(ENA, speedCar);

      digitalWrite(IN_3, LOW);
      digitalWrite(IN_4, HIGH);
      analogWrite(ENB, speedCar);
  }

void goLeft(){ 
  digitalWrite(IN_1, HIGH);
  digitalWrite(IN_2, LOW);
  analogWrite(ENA, speedCar);

  digitalWrite(IN_3, HIGH);
  digitalWrite(IN_4, LOW);
  analogWrite(ENB, speedCar);
  Serial.println("hjjjjjjjgujjjjjjjjjj");
  }

void goBack(){ 

      digitalWrite(IN_1, HIGH);
      digitalWrite(IN_2, LOW);
      analogWrite(ENA, speedCar);

      digitalWrite(IN_3, LOW);
      digitalWrite(IN_4, HIGH);
      analogWrite(ENB, speedCar);
  }

void goAhead(){

      digitalWrite(IN_1, LOW);
      digitalWrite(IN_2, HIGH);
      analogWrite(ENA, speedCar);

      digitalWrite(IN_3, HIGH);
      digitalWrite(IN_4, LOW);
      analogWrite(ENB, speedCar);
  }
void stopRobot(){  

      digitalWrite(IN_1, LOW);
      digitalWrite(IN_2, LOW);
      analogWrite(ENA, speedCar);

      digitalWrite(IN_3, LOW);
      digitalWrite(IN_4, LOW);
      analogWrite(ENB, speedCar);
 }  
void setup() {
  // Initialize Serial Monitor
  Serial.begin(115200);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);  
  pinMode(IN_1, OUTPUT);
  pinMode(IN_2, OUTPUT);
  pinMode(IN_3, OUTPUT);
  pinMode(IN_4, OUTPUT); 
  connect_wifi();
}

void loop() {
   // Example: Receive data from Firebase
  String data = receive_data("Movement/value");
  int command=data.toInt();
  if (command == 3) goRight();
  else if (command == 2) goLeft();
  else if (command == 1) goAhead();
  else if (command == 4) goBack();
  else if (command == 0) stopRobot();
  Serial.println(command);
  delay(30); // Wait before the next request

}