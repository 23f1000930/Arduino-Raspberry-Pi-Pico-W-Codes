#include <ESP8266WiFi.h>
#include "time.h"

const char* ssid       = "ccl";
const char* password   = "alpha109";
const char* ntpServer = "pool.ntp.org";
const long  gmtOffset_sec = 19800;           // Adjust this to your time zone's GMT offset
const int   daylightOffset_sec = 0;      // Adjust for daylight saving if applicable

void printLocalTime()
{
   struct tm timeinfo;
   if(!getLocalTime(&timeinfo)){
      Serial.println("Failed to obtain time");
      return;
   }

   // Create a buffer to hold the formatted time
   char timeStringBuff[64];
   
   // Format the time into the buffer
   strftime(timeStringBuff, sizeof(timeStringBuff), "%A, %B %d %Y %H:%M:%S", &timeinfo);

   // Print the formatted time
   Serial.println(timeStringBuff);
}

void setup()
{
   Serial.begin(115200);
  
   // Connect to WiFi
   Serial.printf("Connecting to %s ", ssid);
   WiFi.begin(ssid, password);
   while (WiFi.status() != WL_CONNECTED) {
      delay(500);
      Serial.print(".");
   }
   Serial.println(" CONNECTED");
  
   // Initialize and get the time from NTP
   configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
   printLocalTime();

   // Optionally disconnect WiFi if no longer needed
   WiFi.disconnect(true);
   WiFi.mode(WIFI_OFF);
}

void loop() {
  delay(5000);
  printLocalTime();  // Print the time every second
}
