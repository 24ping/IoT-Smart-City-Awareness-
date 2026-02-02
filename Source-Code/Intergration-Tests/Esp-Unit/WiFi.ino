#include <WiFi.h>
/*

This is a script to test the connection of the ESP32 to the Local WiFi Network.

*/

// Replace with your network credentials
const char* ssid     = "WIFI_NAME";
const char* password = "WIFI_PASSWORD";

void setup() {

  Serial.begin(115200);
  delay(1000); 

  Serial.println("\n--- WiFi Connection Test ---");
  Serial.print("Connecting to: ");
  Serial.println(ssid);

  // Start the WiFi connection
  WiFi.begin(ssid, password);

  // Check connection status every 500ms
  int attempt = 0;
  while (WiFi.status() != WL_CONNECTED && attempt < 20) {
    delay(500);
    Serial.print(".");
    attempt++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n[SUCCESS] WiFi Connected!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
    Serial.print("Signal Strength (RSSI): ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm");
  } else {
    Serial.println("\n[FAILED] Could not connect. Check SSID/Password.");
  }
}

void loop() {
  // Monitor connection stability
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Connection lost! Reconnecting...");
    WiFi.begin(ssid, password);
  }
  delay(5000);
}