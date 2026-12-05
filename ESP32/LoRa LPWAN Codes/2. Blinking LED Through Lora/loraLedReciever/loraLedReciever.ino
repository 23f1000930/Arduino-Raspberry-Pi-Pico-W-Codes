#include <SPI.h>
#include <LoRa.h>

// Define the pins used by the LoRa module
#define ss 15
#define rst 16
#define dio0 2
#define ledg D3
void setup() {
  pinMode(ledg, OUTPUT);
  digitalWrite(ledg, LOW);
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

  // Change sync word (0xF3) to match the sender
  LoRa.setSyncWord(0xF3);
  LoRa.setSpreadingFactor(10);

  Serial.println("LoRa Initialized Successfully!");
  Serial.println("Waiting for messages...");
}

void loop() {
  // Try to parse packet
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    // Received a packet
    Serial.print("Received packet: '");

    // Read packet
    String receivedMessage = "";
    while (LoRa.available()) {
      receivedMessage += (char)LoRa.read();
    }
    Serial.print(receivedMessage);
    if (receivedMessage=="0"){
      delay(200);
      digitalWrite(ledg,HIGH);
    }
    else{
      delay(200);
      digitalWrite(ledg,LOW);
    }
    // Print RSSI of packet
    Serial.print("' with RSSI ");
    Serial.println(LoRa.packetRssi());
  }
}