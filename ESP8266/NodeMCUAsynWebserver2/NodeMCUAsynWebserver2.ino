#include <ESP8266WiFi.h>

// Replace with your network credentials
const char* ssid = "ccl";
const char* password = "alpha109";
// Set GPIO pin for the LED
const int ledPin = D4;
WiFiServer server(80);

// Placeholder sensor data
float temperature = 25.0; // Example temperature value
float humidity = 50.0;    // Example humidity value

void setup() {
  // Initialize the serial communication
  Serial.begin(115200);
  
  // Set LED pin as output
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW); // Initially turn off the LED
  
  // Connect to the Wi-Fi network
  Serial.println();
  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, password);
  
  // Wait for connection
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  
  // Print the IP address
  Serial.println();
  Serial.println("WiFi connected");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
  
  // Start the server
  server.begin();
}

void loop() {
  // Check if a client has connected
  WiFiClient client = server.available();
  if (!client) {
    return;
  }
  
  // Wait until the client sends some data
  Serial.println("New client connected");
  while (!client.available()) {
    delay(1);
  }
  
  // Read the request
  String request = client.readStringUntil('\r');
  Serial.println(request);
  client.flush();
  
  // Handle request to turn LED ON or OFF
  if (request.indexOf("/LED=ON") != -1) {
    digitalWrite(ledPin, LOW); // Turn LED ON (LOW because it’s active-low)
  }
  if (request.indexOf("/LED=OFF") != -1) {
    digitalWrite(ledPin, HIGH); // Turn LED OFF (HIGH because it’s active-low)
  }
  
  // Create the HTTP response with a table for sensor data
  String response = "HTTP/1.1 200 OK\r\n";
  response += "Content-Type: text/html\r\n\r\n";
  response += "<!DOCTYPE HTML>\r\n<html>\r\n";
  response += "<h1>ESP8266 Web Server</h1>";
  response += "<p><button onclick=\"toggleLED('ON')\">Turn LED ON</button></p>";
  response += "<p><button onclick=\"toggleLED('OFF')\">Turn LED OFF</button></p>";
  
  // Add a table for sensor data
  response += "<h2>Sensor Data</h2>";
  response += "<center>";
  response += "<table border='1' style='width:50%;text-align:center;'>";
  response += "<tr><th>Sensor Name</th><th>Sensor Data</th></tr>";
  response += "<tr><td>Temperature</td><td>" + String(temperature) + " &deg;C</td></tr>";
  response += "<tr><td>Humidity</td><td>" + String(humidity) + " %</td></tr>";
  response += "<tr><td>Temperature</td><td>" + String(temperature) + " &deg;C</td></tr>";
  response += "<tr><td>Humidity</td><td>" + String(humidity) + " %</td></tr>";
  response += "<tr><td>Temperature</td><td>" + String(temperature) + " &deg;C</td></tr>";
  response += "<tr><td>Humidity</td><td>" + String(humidity) + " %</td></tr>";
  response += "<tr><td>Temperature</td><td>" + String(temperature) + " &deg;C</td></tr>";
  response += "<tr><td>Humidity</td><td>" + String(humidity) + " %</td></tr>";
  response += "</table>";
   response += "</center>";
  
  // JavaScript code for non-refreshable LED control
  response += "<script>";
  response += "function toggleLED(state) {";
  response += "  var xhr = new XMLHttpRequest();";
  response += "  xhr.open('GET', '/LED=' + state, true);";
  response += "  xhr.send();";
  response += "}";
  response += "</script>";
  
  response += "</html>\r\n";
  
  // Send the response to the client
  client.print(response);
  
  // Close the connection
  client.stop();
  Serial.println("Client disconnected");
}
