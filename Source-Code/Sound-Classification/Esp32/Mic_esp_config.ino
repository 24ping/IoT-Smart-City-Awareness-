/* 
ESP32 Real-time Audio Streamer - Optimized for CLAP Processing
- Improved WiFi stability
- Optimized buffer sizes for real-time streaming
- Better task management
- Enhanced error handling and reconnection logic
*/

#include <Arduino.h>
#include <WiFi.h>
#include <WebSocketsClient.h>
#include "I2SSampler.h"

// ================= NETWORK CONFIGURATION =================
const char* WIFI_SSID = "XXXXXX";           // Your WiFi SSID
const char* WIFI_PASSWORD = "XXXXXX";       // Your WiFi Password

// Server Address (Raspberry Pi/Ubuntu Machine)
const char* WS_SERVER_HOST = "192.168.1.72"; 
const uint16_t WS_SERVER_PORT = 8765;

// ================= I2S CONFIGURATION =================
// Optimized for ICS-43434 microphone
i2s_config_t i2s_config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
    .sample_rate = 16000,                    // 16kHz for CLAP model
    .bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT,
    .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
    .communication_format = i2s_comm_format_t(I2S_COMM_FORMAT_I2S),
    .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
    .dma_buf_count = 8,                      // Increased for smoother operation
    .dma_buf_len = 512,                      // Optimized size
    .use_apll = false,
    .tx_desc_auto_clear = false,
    .fixed_mclk = 0
};

// I2S Pin Configuration for ESP32 DevKitC V4
i2s_pin_config_t i2s_pins = {
    .bck_io_num = GPIO_NUM_5,      // Bit Clock (SCK)
    .ws_io_num = GPIO_NUM_19,      // Word Select (WS)
    .data_out_num = I2S_PIN_NO_CHANGE,
    .data_in_num = GPIO_NUM_18     // Data Input (SD)
};

// ================= GLOBALS =================
WebSocketsClient webSocket;
I2SSampler *i2s_sampler = NULL;

// Connection state tracking
bool wsConnected = false;
unsigned long lastReconnectAttempt = 0;
const unsigned long RECONNECT_INTERVAL = 5000; // 5 seconds

// Statistics
unsigned long packetsLost = 0;
unsigned long packetsSent = 0;

// ================= WEBSOCKET EVENT HANDLER =================
void webSocketEvent(WStype_t type, uint8_t * payload, size_t length) {
    switch(type) {
        case WStype_DISCONNECTED:
            Serial.println("[WS] ❌ Disconnected from server");
            wsConnected = false;
            break;
            
        case WStype_CONNECTED:
            Serial.printf("[WS] ✅ Connected to: ws://%s:%d\n", WS_SERVER_HOST, WS_SERVER_PORT);
            wsConnected = true;
            packetsSent = 0;
            packetsLost = 0;
            
            // Send ready message
            webSocket.sendTXT("ESP32 Audio Streamer Ready - ICS43434");
            break;
            
        case WStype_TEXT:
            Serial.printf("[WS] 📩 Server: %s\n", payload);
            break;
            
        case WStype_ERROR:
            Serial.printf("[WS] ⚠️ Error: %s\n", payload);
            break;
            
        case WStype_PING:
            // Pong is sent automatically
            break;
            
        case WStype_PONG:
            // Response to ping
            break;
    }
}

// ================= I2S WRITER TASK =================
void i2sWriterTask(void *param) {
    I2SSampler *sampler = (I2SSampler *)param;
    const TickType_t xMaxBlockTime = pdMS_TO_TICKS(200);
    
    unsigned long lastStatsPrint = 0;
    const unsigned long STATS_INTERVAL = 10000; // Print stats every 10s
    
    Serial.println("[TASK] I2S Writer task started");

    while (true) {
        // Wait for buffer full notification
        uint32_t ulNotificationValue = ulTaskNotifyTake(pdTRUE, xMaxBlockTime);

        if (ulNotificationValue > 0) {
            // Buffer is ready
            if (wsConnected && webSocket.isConnected()) {
                // Send audio data via WebSocket
                bool sent = webSocket.sendBIN(
                    (uint8_t *)sampler->getCapturedAudioBuffer(), 
                    sampler->getBufferSizeInBytes()
                );
                
                if (sent) {
                    packetsSent++;
                } else {
                    packetsLost++;
                    Serial.println("[TASK] ⚠️ Failed to send audio packet");
                }
                
                // Print statistics periodically
                if (millis() - lastStatsPrint > STATS_INTERVAL) {
                    Serial.printf("[STATS] Sent: %lu | Lost: %lu | Success Rate: %.1f%%\n",
                        packetsSent, packetsLost, 
                        (float)packetsSent / (packetsSent + packetsLost) * 100.0);
                    lastStatsPrint = millis();
                }
            } else {
                // Not connected, skip this buffer
                packetsLost++;
            }
        }
        
        // Yield to other tasks
        vTaskDelay(1);
    }
}

// ================= WIFI CONNECTION =================
void connectWiFi() {
    Serial.println("\n[WiFi] Connecting to: " + String(WIFI_SSID));
    
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
        delay(500);
        Serial.print(".");
        attempts++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\n[WiFi] ✅ Connected!");
        Serial.print("[WiFi] IP Address: ");
        Serial.println(WiFi.localIP());
        Serial.print("[WiFi] Signal Strength: ");
        Serial.print(WiFi.RSSI());
        Serial.println(" dBm");
    } else {
        Serial.println("\n[WiFi] ❌ Connection failed!");
    }
}

// ================= SETUP =================
void setup() {
    Serial.begin(115200);
    delay(1000);
    
    Serial.println("\n");
    Serial.println("╔════════════════════════════════════════════╗");
    Serial.println("║  ESP32 Real-time Audio Streamer for CLAP  ║");
    Serial.println("║  Microphone: ICS-43434                     ║");
    Serial.println("╚════════════════════════════════════════════╝");
    
    // 1. Connect to WiFi
    connectWiFi();
    
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("[ERROR] Cannot proceed without WiFi. Restarting...");
        delay(5000);
        ESP.restart();
    }
    
    // 2. Configure WebSocket
    Serial.printf("\n[WS] Connecting to: ws://%s:%d\n", WS_SERVER_HOST, WS_SERVER_PORT);
    webSocket.begin(WS_SERVER_HOST, WS_SERVER_PORT, "/");
    webSocket.onEvent(webSocketEvent);
    webSocket.setReconnectInterval(RECONNECT_INTERVAL);
    webSocket.enableHeartbeat(15000, 3000, 2); // Ping every 15s, timeout 3s, disconnect after 2 missed
    
    // 3. Initialize I2S Sampler
    Serial.println("\n[I2S] Initializing sampler...");
    i2s_sampler = new I2SSampler();
    
    if (!i2s_sampler) {
        Serial.println("[ERROR] Failed to create I2S sampler!");
        return;
    }
    
    // 4. Create Writer Task (high priority)
    TaskHandle_t writer_task_handle;
    BaseType_t result = xTaskCreatePinnedToCore(
        i2sWriterTask,
        "I2S_Writer",
        4096,              // Stack size
        i2s_sampler,
        1,                 // Priority
        &writer_task_handle,
        0                  // Pin to core 0 (WiFi core)
    );
    
    if (result != pdPASS) {
        Serial.println("[ERROR] Failed to create writer task!");
        return;
    }
    
    // 5. Start Audio Sampling
    // Buffer size: 8192 bytes = ~0.25 seconds of audio
    // This provides good balance between latency and stability
    Serial.println("[I2S] Starting audio capture...");
    i2s_sampler->start(I2S_NUM_1, i2s_pins, i2s_config, 8192, writer_task_handle);
    
    Serial.println("\n✅ System initialized successfully!");
    Serial.println("🎙️ Audio streaming active...\n");
}

// ================= MAIN LOOP =================
void loop() {
    // Handle WebSocket events
    webSocket.loop();
    
    // Check WiFi connection
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("[WiFi] ⚠️ Connection lost! Reconnecting...");
        connectWiFi();
    }
    
    // Small delay to prevent watchdog issues
    delay(10);
}