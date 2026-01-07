#include <WiFi.h>
#include <ModbusIP_ESP8266.h>
#include <driver/ledc.h>  // Include the LEDC library

#define LED_PIN 18       // ESP32 pin GPIO18 connected to LED
#define SERVER_PORT 502  // New port number
int motor1Pin1 = 27;
int motor1Pin2 = 26;
int enable1Pin = 14;

// Setting PWM properties
const int freq = 30000;
const int pwmChannel = 0;
const int resolution = 8;
int dutyCycle = 200;

const char* ssid = "Synology_EGXAHJ";  // CHANGE TO YOUR WIFI SSID
const char* password = "synology";     // CHANGE TO YOUR WIFI PASSWORD
IPAddress local_IP(xxx, xxx, x, xxx);  // Static IP address for Receiver ESP32
IPAddress gateway(192, 168, 0, 1);
IPAddress subnet(255, 255, 255, 0);
ModbusIP mb;

void setup() {
  // Set up for motor
  pinMode(motor1Pin1, OUTPUT);
  pinMode(motor1Pin2, OUTPUT);
  pinMode(enable1Pin, OUTPUT);


  Serial.begin(115200);
  Serial.println("ESP32 #2: TCP SERVER");

  // Connect to Wi-Fi network with static IP
  if (!WiFi.config(local_IP, gateway, subnet)) {
    Serial.println("STA Failed to configure");
  }
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected with IP: ");
  Serial.println(WiFi.localIP());

  // Set up Modbus server
  mb.server();
  mb.addCoil(0);  // Add Modbus coil here in setup
  Serial.println("Modbus server started on port 502");
}

void loop() {
  mb.task();

  // Check if there are any clients connected
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("WiFi is connected");
  } else {
    Serial.println("WiFi is disconnected");
  }

  // Check the status of the Modbus coil
  if (mb.Coil(0) == true) {
    dutyCycle = 200;  // You can modify this as needed
    // Move DC motor forward
    digitalWrite(motor1Pin1, HIGH);
    digitalWrite(motor1Pin2, LOW);
    ledcWrite(pwmChannel, dutyCycle);
    Serial.print("Forward with duty cycle: ");
    Serial.println(dutyCycle);
  } else if (mb.Coil(0) == false) {
    Serial.println("Turning off Motor");
    digitalWrite(motor1Pin1, LOW);
    digitalWrite(motor1Pin2, LOW);
    dutyCycle = 0;
  }
  Serial.print("Coil status: ");
  Serial.println(mb.Coil(0));
}
