/*
I2S Sampler Header - Optimized for Real-time Streaming
Manages double-buffered audio capture from I2S microphone
*/

#ifndef __i2s_sampler_h__
#define __i2s_sampler_h__

#include "driver/i2s.h"
#include "esp_heap_caps.h"

class I2SSampler
{
private:
    // Double buffer for continuous capture
    int16_t *m_audio_buffer1;
    int16_t *m_audio_buffer2;
    
    // Current write position in buffer
    int32_t m_audio_buffer_pos = 0;
    
    // Active buffers
    int16_t *m_current_audio_buffer;    // Currently being filled
    int16_t *m_captured_audio_buffer;   // Ready for transmission
    
    // Buffer sizes
    int32_t m_buffer_size_in_bytes;
    int32_t m_buffer_size_in_samples;
    
    // Task handles
    TaskHandle_t m_reader_task_handle;
    TaskHandle_t m_writer_task_handle;
    
    // I2S configuration
    QueueHandle_t m_i2s_queue;
    i2s_port_t m_i2s_port;

protected:
    void processI2SData(uint8_t *i2sData, size_t bytes_read);
    void addSample(int16_t sample);
    
    i2s_port_t getI2SPort()
    {
        return m_i2s_port;
    }

public:
    // Constructor & Destructor
    I2SSampler() {}
    ~I2SSampler();
    
    // Get buffer info
    int32_t getBufferSizeInBytes()
    {
        return m_buffer_size_in_bytes;
    }
    
    int16_t *getCapturedAudioBuffer()
    {
        return m_captured_audio_buffer;
    }
    
    // Start sampling
    void start(i2s_port_t i2sPort, 
               i2s_pin_config_t &i2s_pins, 
               i2s_config_t &i2s_config, 
               int32_t buffer_size_in_bytes, 
               TaskHandle_t writer_task_handle);
    
    // Friend function for reader task
    friend void i2sReaderTask(void *param);
};

#endif