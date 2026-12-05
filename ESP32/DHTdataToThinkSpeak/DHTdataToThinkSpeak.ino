#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>

#define DHTPIN 4        // GPIO pin where the DHT11 data pin is connected
#define DHTTYPE DHT11   // DHT 11 sensor type

const char* ssid = "ccl";         // Enter your WiFi name
const char* password = "alpha109"; // Enter your WiFi password
const char* server = "http://api.thingspeak.com/update";
const String apiKey = "BUL8ULUUTJG4DOKB"; // Enter ThingSpeak Write API Key

DHT dht(DHTPIN, DHTTYPE); // Correctly initialized DHT object

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);

  // Wait for WiFi connection
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }

  Serial.println("Connected to WiFi");
  dht.begin();
}

void loop() {
  // Read temperature and humidity from DHT11 sensor
  float temp = dht.readTemperature();
  float humidity = dht.readHumidity();

  // Check if any reading failed and exit loop
  if (isnan(temp) || isnan(humidity)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  // Check WiFi connection before sending data
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;

    // Create the URL with temperature and humidity data
    String url = String(server) + "?api_key=" + apiKey + "&field1=" + String(temp) + "&field2=" + String(humidity);
    
    http.begin(url); // Initialize HTTP connection
    int httpResponseCode = http.GET(); // Send the GET request

    // Check the response from the server
    if (httpResponseCode > 0) {
      Serial.print("Data sent, response code: ");
      Serial.println(httpResponseCode);
    } else {
      Serial.print("Error sending data: ");
      Serial.println(httpResponseCode);
    }

    http.end(); // Close the HTTP connection
  } else {
    Serial.println("WiFi not connected");
  }

  delay(5000); // Delay for 5 seconds between readings
}
