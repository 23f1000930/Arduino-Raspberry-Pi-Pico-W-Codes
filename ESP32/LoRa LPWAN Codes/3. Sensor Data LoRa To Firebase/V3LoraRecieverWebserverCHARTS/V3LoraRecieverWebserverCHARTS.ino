#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include "time.h"
#include <SPI.h>
#include <LoRa.h>

WiFiClientSecure wifiClient;
ESP8266WebServer server(80);  // Create web server on port 80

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
const char* WIFI_SSID = "ccl";
const char* WIFI_PASSWORD = "alpha109";

//For fetching time from ntp server
const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 19800;  // Adjust this to your time zone's GMT offset
const int daylightOffset_sec = 0;  // Adjust for daylight saving if applicable

// Firebase credentials
const String DATABASE_URL = "https://temppicow-default-rtdb.asia-southeast1.firebasedatabase.app/";  // Replace with your Firebase Realtime Database URL
const String FIREBASE_AUTH = "0avkBIfd68SUtRzaf7uilKqRAu2JpqeYhAZIM4Jn";                             // Optional for basic security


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
    wifiClient.setInsecure();     // Use insecure connection; disable SSL verification for testing
    http.begin(wifiClient, url);  // Correct HTTPS connection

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
String printLocalTime() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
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
//---------------------------------------------------------------------------------------------------------HTML CODE & FUNCTION STARTS HERE---------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HTML for Web Server
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <script src="https://code.highcharts.com/highcharts.js"></script>
    <title>NodeMCU Web Server</title>
    <center>
        <h1 style="color: #2C3E50;">NodeMCU Web Server</h1>
        <h2 style="color: #EE5A24;">Monitor Real-Time Data</h2>
    </center>
</head>
<hr color="#d63031" width="50%" align="middle">
<body bgcolor="#ffda79">
    <center>
        <table border="1" width="40%" cellspacing="3" cellpadding="7" bordercolor="#4b4b4b">
            <caption>
                <h3><font color="#000000" style="font-weight: bold; font-size: 26px;">Real Time Agriculture Data From LoRa</font></h3>
            </caption>
            <tr bgcolor="#ff793f">
                <th>S No.</th>
                <th>Parameters</th>
                <th>Realtime Value</th>
            </tr>
            <tr><th>1.</th><th>Soil Moisture</th><th id="Soil_Moisture">-</th></tr>
            <tr><th>2.</th><th>Soil Temperature</th><th id="Soil_Temperature">-</th></tr>
            <tr><th>3.</th><th>Envn. Temperature</th><th id="Env_Temperature">-</th></tr>
            <tr><th>4.</th><th>Envn. Humidity</th><th id="Env_Humidity">-</th></tr>
            <tr><th>5.</th><th>Air Sensor</th><th id="Air_Sensor">-</th></tr>
            <tr><th>6.</th><th>Rain Sensor</th><th id="Rain_Sensor">-</th></tr>
            <tr><th>7.</th><th>Water Level</th><th id="Water_Level">-</th></tr>

        </table>
    </center>
    <center>
      <h2>ESP Weather Station</h2>
      <div id="Soil_Moisture_Graph" class="container"></div>
    </center>
        <script>
    var chartT = Highcharts.chart('Soil_Moisture_Graph', {
    chart: {
        type: 'line'
    },
    title: {
        text: 'Soil Temperature'
    },
    xAxis: {
        type: 'datetime',
        dateTimeLabelFormats: { second: '%H:%M:%S' }
    },
    yAxis: {
        title: {
            text: 'Temperature (°C)'
        }
    },
    plotOptions: {
        line: {
            dataLabels: {
                enabled: true
            },
            enableMouseTracking: true
        },
        series: { color: '#059e8a' }
    },
    series: [{
        showInLegend: false,
         name:"Soil Temperature",
        data: []
    },]
});
        setInterval(() => {
            fetch('/data')
            .then(response => response.json())
            .then(data => {
                document.getElementById('Soil_Moisture').textContent = data.Soil_Moisture;
                document.getElementById('Soil_Temperature').textContent = data.Soil_Temperature;
                document.getElementById('Env_Temperature').textContent = data.Env_Temperature;
                document.getElementById('Env_Humidity').textContent = data.Env_Humidity;
                document.getElementById('Air_Sensor').textContent = data.Air_Sensor;
                document.getElementById('Rain_Sensor').textContent = data.Rain_Sensor;
                document.getElementById('Water_Level').textContent = data.Water_Level;

                var x = (new Date()).getTime()
                y = parseFloat(data.Soil_Moisture)
                if(chartT.series[0].data.length > 40) {
                  chartT.series[0].addPoint([x, y], true, true, true);
                    } 
                else {
                    chartT.series[0].addPoint([x, y], true, false, true);
                    }
            });
            
        }, 20000);  // Update every second
    </script>
</body>
</html>
)rawliteral";

// Handle root path to serve HTML
void handleRoot() {
  //"text/html" (indicating HTML content), and the HTML page stored in index_html.
  server.send(200, "text/html", index_html);
}

// Send JSON data to the client
void handleData() {
  DynamicJsonDocument doc(256);
  // Check to avoid division by zero
  float divisor = (counter == 0) ? 1 : counter;

  // Populate JSON with divided values
  doc["Soil_Moisture"] = static_cast<float>(Soil_Moisture) / divisor;
  doc["Soil_Temperature"] = static_cast<float>(Soil_Temperature) / divisor;
  doc["Env_Temperature"] = static_cast<float>(Env_Temperature) / divisor;
  doc["Env_Humidity"] = static_cast<float>(Env_Humidity) / divisor;
  doc["Air_Sensor"] = static_cast<float>(Air_Sensor) / divisor;
  doc["Rain_Sensor"] = static_cast<float>(Rain_Sensor) / divisor;
  doc["Water_Level"] = static_cast<float>(Water_Level) / divisor;

  String json;
  serializeJson(doc, json);
  server.send(200, "application/json", json); //"application/json" tell the client type of data follows JSON formatting—key-value pairs enclosed in braces, arrays, etc. 
  //JSON-formatted data, and sends the JSON string stored in json.
}
//----------------------------------------------------------------------HTML CODE & FUNCTION ENDS HERE---------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void setup() {
  pinMode(ledg, OUTPUT);
  digitalWrite(ledg, LOW);
  // Initialize Serial Monitor
  Serial.begin(115200);

  connect_wifi();

  //This line registers the handleData function to the route "/"" on the ESP8266 web server.
  //It tells the web server to call handleData whenever a client requests the URL "http://<ESP8266_IP>/".
  server.on("/", handleRoot);

  //This line registers the handleData function to the route "/data" on the ESP8266 web server.
  //It tells the web server to call handleData whenever a client requests the URL "http://<ESP8266_IP>/data".
  server.on("/data", handleData);

  //starts the web server and listens for incoming client requests.
  //It initializes the server to continuously listen for requests, even though setup() itself only runs once.
  server.begin();
  Serial.println("HTTP server started");

  // Initialize and get the time from NTP
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  printLocalTime();

  while (!Serial)
    ;

  // Setup LoRa transceiver module
  LoRa.setPins(ss, rst, dio0);

  // Attempt to start LoRa module
  while (!LoRa.begin(433E6)) {  // Use 433E6, 866E6, or 915E6 based on your region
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
  //constantly checks if any new HTTP requests are made to the server, including requests to "/data".
  //When the JavaScript fetch('/data') is called on the client side, it sends an HTTP GET request to the server at /data.
  //"server.handleClient()" detects this request and, since "/data" is registered with the "handleData" function, it calls "handleData".
  //In your HTML page, JavaScript uses "fetch('/data')"" in "setInterval()"", sending a GET request to "/data" every second.
  //Each time JavaScript "fetch" is executed, it triggers the "handleData" function on the ESP8266, which then returns the current sensor data in JSON format.
  server.handleClient();

  int pos1, pos2, pos3, pos4, pos5, pos6, pos7;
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

    if (Soil_Moisture == 1) {
      delay(100);
      digitalWrite(ledg, HIGH);
    }
    delay(500);
    digitalWrite(ledg, LOW);

    // Print RSSI of packet
    Serial.print("' with RSSI ");
    Serial.println(LoRa.packetRssi());
    Serial.println();
  }
}