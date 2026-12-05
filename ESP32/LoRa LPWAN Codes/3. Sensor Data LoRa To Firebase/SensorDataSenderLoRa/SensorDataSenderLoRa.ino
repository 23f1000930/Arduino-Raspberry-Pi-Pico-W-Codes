#include <SPI.h>
#include <LoRa.h>

// Define the pins used by the LoRa module
#define ss 5
#define rst 14
#define dio0 2

String LoRaMessage = "";
int counter = 0;

//sensor values initialization
float Soil_Moisture = 0.0;
float Soil_Temperature = 0.0;
float Env_Temperature = 0.0;
float Env_Humidity = 0.0;
float Air_Sensor = 0.0;
float Rain_Sensor = 0.0;
float Water_Level = 0.0;

void setup() {
  // Initialize Serial Monitor
  Serial.begin(115200);
  while (!Serial);

  // Setup LoRa transceiver module
  LoRa.setPins(ss, rst, dio0);

  // Attempt to start LoRa module
  while (!LoRa.begin(433E6)) { // Use 433E6, 866E6, or 915E6 based on your region
    Serial.println("LoRa initialization failed. Trying again...");
    delay(500);
  }

  // Change sync word (0xF3) to match the receiver
  LoRa.setSyncWord(0xF3);
  LoRa.setSpreadingFactor(7);

  Serial.println("LoRa Sendr Initialized Successfully!");
  Serial.println("Press the button to toggle the LED.");
}
// Sensor setup (dummy sensor data for illustration)
float Soil_Moisture_data() { return 1.1; }
float Soil_Temperature_data() { return 2.2; }
float Env_Temperature_data() { return 3.3; }
float Env_Humidity_data() { return 4.4; }
float Air_Sensor_data() { return 5.5; }
float Rain_Sensor_data() { return 6.6; }
float Water_Level_data() { return 7.7; }
void loop() {
  Soil_Moisture=Soil_Moisture_data();
  Soil_Temperature=Soil_Temperature_data();
  Env_Temperature=Env_Temperature_data();
  Env_Humidity=Env_Humidity_data();
  Air_Sensor=Air_Sensor_data();
  Rain_Sensor=Rain_Sensor_data();
  Water_Level=Water_Level_data();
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

LoRaMessage = String(counter) + "*" + String(Soil_Moisture) +"!" + String(Soil_Temperature) + "@" + String(Env_Temperature)
                + "#" + String(Env_Humidity) + "$" + String(Air_Sensor) + "%" + String(Rain_Sensor) + "^" +  String(Water_Level);

  // Send data over LoRa
  Serial.print("Sending packet: ");
  Serial.println(LoRaMessage);
  LoRa.beginPacket();
  LoRa.print(LoRaMessage);
  LoRa.endPacket();
  // Debounce the button
  delay(20000);
  counter++;
  
}