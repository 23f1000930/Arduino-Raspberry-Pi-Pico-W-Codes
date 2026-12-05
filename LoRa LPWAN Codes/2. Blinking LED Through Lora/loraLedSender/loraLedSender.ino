#include <SPI.h>
#include <LoRa.h>

// Define the pins used by the LoRa module
#define ss 5
#define rst 14
#define dio0 2
String message = "0";

void setup() {
  // Initialize Serial Monitor
  Serial.begin(9600);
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
  LoRa.setSpreadingFactor(10);

  Serial.println("LoRa Initialized Successfully!");
  Serial.println("Press the button to toggle the LED.");
}

void loop() {
  if (message!="0"){
    message="0";
  }
  else{
    message="1";
  }
      // Send data over LoRa
      Serial.print("Sending packet: ");
      Serial.println(message);
      LoRa.beginPacket();
      LoRa.print(message);
      LoRa.endPacket();
    // Debounce the button
    delay(3000);
  
}