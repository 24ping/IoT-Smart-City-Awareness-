/* 
ESP32 and ICS-43434 Microphone - WebSocket Streamer
Collects the audio samples from the I2S microphone
Transmits them via ESP32 to the WebSockets on the Python Server
Saves the audio data on the server for further processing and validation in directory
*/

#include <Arduino.h>
#include <WiFi.h>
#include <WebSocketsClient.h>
#include "I2SSampler.h"

// ================= NETWORK CONFIGURATION =================
const char* WIFI_SSID = "XXXXXX";
const char* WIFI_PASSWORD = "XXXXXX";

// Server Address (Ubuntu Machine IP/Raspberry Pi)
const char* WS_SERVER_HOST = "192.168.1.72"; 
const uint16_t WS_SERVER_PORT = 8765;

// ================= I2S CONFIGURATION =================
// Configuration for ICS-43434
i2s_config_t i2s_config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
    .sample_rate = 16000,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT, // ICS-43434 uses 32-bit slots
    .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
    .communication_format = i2s_comm_format_t(I2S_COMM_FORMAT_I2S),
    .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
    .dma_buf_count = 4,
    .dma_buf_len = 1024,
    .use_apll = false,
    .tx_desc_auto_clear = false,
    .fixed_mclk = 0
};

// Pin Config
i2s_pin_config_t i2s_pins = {
    .bck_io_num = GPIO_NUM_5,
    .ws_io_num = GPIO_NUM_19,
    .data_out_num = I2S_PIN_NO_CHANGE,
    .data_in_num = GPIO_NUM_18
};

// ================= GLOBALS =================
WebSocketsClient webSocket;
I2SSampler *i2s_sampler = NULL;

// WebSocket Event Handler
void webSocketEvent(WStype_t type, uint8_t * payload, size_t length) {
    switch(type) {
        case WStype_DISCONNECTED:
            Serial.println("[WS] Disconnected!");
            break;
        case WStype_CONNECTED:
            Serial.println("[WS] Connected to Server!");
            webSocket.sendTXT("ESP32 Audio Streamer Ready");
            break;
        case WStype_TEXT:
            Serial.printf("[WS] Server: %s\n", payload);
            break;
    }
}

// Task: Read from I2S Buffer and Send via WebSocket
void i2sWriterTask(void *param) {
    I2SSampler *sampler = (I2SSampler *)param;
    const TickType_t xMaxBlockTime = pdMS_TO_TICKS(100);

    while (true) {
        // Wait for notification that audio buffer is full
        uint32_t ulNotificationValue = ulTaskNotifyTake(pdTRUE, xMaxBlockTime);

        if (ulNotificationValue > 0) {
            // Only send if WebSocket is connected
            if (webSocket.isConnected()) {
                // Send raw binary data (PCM)
                webSocket.sendBIN(
                    (uint8_t *)sampler->getCapturedAudioBuffer(), 
                    sampler->getBufferSizeInBytes()
                );
            }
        }
    }
}

void setup() {
    Serial.begin(115200);
    delay(1000);

    // 1. Connect to WiFi
    Serial.print("Connecting to WiFi: ");
    Serial.println(WIFI_SSID);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nWiFi Connected");
    Serial.println(WiFi.localIP());

    // 2. Start WebSocket Client
    // Ensure the IP matches your Python server
    webSocket.begin(WS_SERVER_HOST, WS_SERVER_PORT, "/");
    webSocket.onEvent(webSocketEvent);
    webSocket.setReconnectInterval(5000);

    // 3. Initialize I2S Sampler
    i2s_sampler = new I2SSampler();

    // 4. Create Writer Task
    // This task handles sending data to the server
    TaskHandle_t writer_task_handle;
    xTaskCreate(i2sWriterTask, "I2S Writer", 4096, i2s_sampler, 1, &writer_task_handle);

    // 5. Start Sampling
    // Reduced buffer size to 16384 bytes (approx 0.5 sec of audio) 
    // to ensure WebSocket stability
    i2s_sampler->start(I2S_NUM_1, i2s_pins, i2s_config, 16384, writer_task_handle);
    
    Serial.println("Audio sampling started...");
}

void loop() {
    // WebSocket housekeeping must run in the main loop
    webSocket.loop();
    // No delay here to ensure high-speed socket processing
}