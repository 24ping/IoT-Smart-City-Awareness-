/*
Optimized I2S Sampler for Real-time Audio Streaming
- Reduced latency for faster transmission
- Improved buffer management
- Better error handling
*/

#include <Arduino.h>
#include "driver/i2s.h"
#include "I2SSampler.h"

void I2SSampler::addSample(int16_t sample)
{
    // Add sample to current buffer
    m_current_audio_buffer[m_audio_buffer_pos] = sample;
    m_audio_buffer_pos++;
    
    // Check if buffer is full
    if (m_audio_buffer_pos == m_buffer_size_in_samples)
    {
        // Swap buffers atomically
        std::swap(m_current_audio_buffer, m_captured_audio_buffer);
        
        // Reset position
        m_audio_buffer_pos = 0;
        
        // Notify writer task (non-blocking)
        xTaskNotify(m_writer_task_handle, 1, eSetValueWithOverwrite);
    }
}

void I2SSampler::processI2SData(uint8_t *i2sData, size_t bytes_read)
{
    // Cast to 32-bit samples (ICS-43434 format)
    int32_t *samples = (int32_t *)i2sData;
    int num_samples = bytes_read / 4;
    
    for (int i = 0; i < num_samples; i++)
    {
        // Extract and scale 32-bit sample to 16-bit
        // Shift right by 11 to reduce volume and fit into 16-bit range
        // Adjust this value (8-14) based on your microphone sensitivity
        int16_t sample = (int16_t)(samples[i] >> 11);
        addSample(sample);
    }
}

void i2sReaderTask(void *param)
{
    I2SSampler *sampler = (I2SSampler *)param;
    
    // Allocate buffer on stack for better performance
    uint8_t i2s_data[1024];
    
    while (true)
    {
        // Wait for I2S event
        i2s_event_t evt;
        if (xQueueReceive(sampler->m_i2s_queue, &evt, portMAX_DELAY) == pdPASS)
        {
            if (evt.type == I2S_EVENT_RX_DONE)
            {
                size_t bytes_read = 0;
                
                // Read all available data
                do
                {
                    // Read from I2S peripheral
                    esp_err_t result = i2s_read(
                        sampler->getI2SPort(),
                        i2s_data,
                        sizeof(i2s_data),
                        &bytes_read,
                        portMAX_DELAY  // Wait for data
                    );
                    
                    if (result == ESP_OK && bytes_read > 0)
                    {
                        // Process the audio data
                        sampler->processI2SData(i2s_data, bytes_read);
                    }
                    
                } while (bytes_read > 0);
            }
        }
        
        // Small yield to prevent watchdog issues
        vTaskDelay(1);
    }
}

void I2SSampler::start(i2s_port_t i2s_port, i2s_pin_config_t &i2s_pins, 
                       i2s_config_t &i2s_config, int32_t buffer_size_in_bytes, 
                       TaskHandle_t writer_task_handle)
{
    m_i2s_port = i2s_port;
    m_writer_task_handle = writer_task_handle;
    m_buffer_size_in_samples = buffer_size_in_bytes / sizeof(int16_t);
    m_buffer_size_in_bytes = buffer_size_in_bytes;
    
    // Allocate double buffers with proper alignment
    m_audio_buffer1 = (int16_t *)heap_caps_malloc(
        buffer_size_in_bytes, 
        MALLOC_CAP_8BIT | MALLOC_CAP_INTERNAL
    );
    m_audio_buffer2 = (int16_t *)heap_caps_malloc(
        buffer_size_in_bytes, 
        MALLOC_CAP_8BIT | MALLOC_CAP_INTERNAL
    );
    
    // Verify allocation
    if (!m_audio_buffer1 || !m_audio_buffer2)
    {
        Serial.println("ERROR: Failed to allocate audio buffers!");
        return;
    }
    
    // Initialize buffer pointers
    m_current_audio_buffer = m_audio_buffer1;
    m_captured_audio_buffer = m_audio_buffer2;
    m_audio_buffer_pos = 0;
    
    // Install I2S driver with optimized queue size
    esp_err_t err = i2s_driver_install(
        m_i2s_port, 
        &i2s_config, 
        8,  // Increased queue size for smoother operation
        &m_i2s_queue
    );
    
    if (err != ESP_OK)
    {
        Serial.printf("ERROR: I2S driver install failed: %d\n", err);
        return;
    }
    
    // Configure I2S pins
    err = i2s_set_pin(m_i2s_port, &i2s_pins);
    if (err != ESP_OK)
    {
        Serial.printf("ERROR: I2S pin config failed: %d\n", err);
        return;
    }
    
    // Start reader task with high priority
    TaskHandle_t reader_task_handle;
    xTaskCreatePinnedToCore(
        i2sReaderTask,
        "I2S_Reader",
        4096,           // Stack size
        this,
        2,              // Higher priority for time-critical audio capture
        &reader_task_handle,
        1               // Pin to core 1 (core 0 handles WiFi)
    );
    
    Serial.println("✅ I2S Sampler started successfully");
}

I2SSampler::~I2SSampler()
{
    // Cleanup
    if (m_audio_buffer1)
        free(m_audio_buffer1);
    if (m_audio_buffer2)
        free(m_audio_buffer2);
    
    i2s_driver_uninstall(m_i2s_port);
}