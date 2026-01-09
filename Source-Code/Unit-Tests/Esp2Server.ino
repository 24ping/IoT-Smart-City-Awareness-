/*
    Esp2Server.ino - Unit test for ESP32 WebSocket client connecting to a Python WebSocket server.
    This code connects the ESP32 to a WiFi network and establishes a WebSocket connection to a python server running on Ubuntu.
    It sends and receives messages to validate the WebSocket functionality.
*/

#include <WiFi.h>
#include <WebSocketsClient.h>

// WiFi Settings
const char* ssid     = "XXXXXX";
const char* password = "XXXXXX";

// Server Settings
const char* ws_host = "X.X.X.X"; // Your Ubuntu IP
const uint16_t ws_port = 8765;

WebSocketsClient webSocket;

void webSocketEvent(WStype_t type, uint8_t * payload, size_t length) {
  switch(type) {
    case WStype_DISCONNECTED:
      Serial.println("[WS] Disconnected!");
      break;
    case WStype_CONNECTED:
      Serial.println("[WS] Connected to Ubuntu Server!");
      webSocket.sendTXT("Hello from ESP32!");
      break;
    case WStype_TEXT:
      Serial.printf("[WS] Server says: %s\n", payload);
      break;
  }
}

void setup() {
  Serial.begin(115200);
  
  // Connect to WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");

  // WebSocket initialization
  webSocket.begin(ws_host, ws_port, "/");
  webSocket.onEvent(webSocketEvent);
  
  // Reconnect every 5 seconds if connection drops
  webSocket.setReconnectInterval(5000);
}

void loop() {
  webSocket.loop();

  // Send a heartbeat every 5 seconds
  static unsigned long lastTime = 0;
  if (millis() - lastTime > 5000) {
    lastTime = millis();
    if (WiFi.status() == WL_CONNECTED) {
      webSocket.sendTXT("ESP32 Heartbeat");
    }
  }
}