#include <ezButton.h>
#include <WiFi.h>
#include <ModbusIP_ESP8266.h>

const char* ssid = "Synology_EGXAHJ";     // CHANGE TO YOUR WIFI SSID
const char* password = "synology"; // CHANGE TO YOUR WIFI PASSWORD
IPAddress serverIP(192, 168, 1, 104);  // IP address of Receiver ESP32
const int serverPort = 502; // New port number

ezButton start(27); // create ezButton Start 
ezButton stop(26); // create ezButton  Stop 
ModbusIP mb;

void setup() {
  Serial.begin(115200); 
  start.setDebounceTime(50); // set debounce time to 50 milliseconds 
  stop.setDebounceTime(50); 
  Serial.println("ESP32: TCP CLIENT + A BUTTON/SWITCH");

  // Connect to Wi-Fi network
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected with IP: ");
  Serial.println(WiFi.localIP());

  // Set up Modbus client
  mb.client();
}

void loop() {
  start.loop(); // MUST call the loop() function first 
  stop.loop(); 
  mb.task();

  if (!mb.isConnected(serverIP)) {
    Serial.println("Attempting to connect to Modbus server...");
    if (mb.connect(serverIP, serverPort)) {
      Serial.println("Connected to Modbus server");
    } else {
      Serial.println("Failed to connect to Modbus server");
      delay(1000); // Retry delay
      return;
    }
  }

  if (start.isPressed()) {
    Serial.println("Start button pressed");
    bool result = mb.writeCoil(serverIP, 0, true);
    if (result) {
        Serial.println("Sent command to start motor");
    } else {
        Serial.println("Failed to send start command");
    }
  } 

  if (stop.isPressed()) {
    Serial.println("Stop button pressed");
    bool result = mb.writeCoil(serverIP, 0, false);
    if (result) {
        Serial.println("Sent command to stop motor");
    } else {
        Serial.println("Failed to send stop command");
    }
  }
}
