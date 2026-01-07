#include <WiFi.h>

const char* ssid = "Synology_EGXAHJ";     // CHANGE TO YOUR WIFI SSID
const char* password = "synology"; // CHANGE TO YOUR WIFI PASSWORD

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected.");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  // Nothing needed here
}
