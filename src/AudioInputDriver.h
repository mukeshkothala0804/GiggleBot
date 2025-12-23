#pragma once
#include <Arduino.h>
#include <driver/i2s.h>
#include "../include/Pins.h"
#include "EventBus.h"

class AudioInputDriver {
private:
#if defined(CONFIG_IDF_TARGET_ESP32C3)
    const i2s_port_t I2S_PORT = I2S_NUM_0; // C3 only has I2S0
#else
    const i2s_port_t I2S_PORT = I2S_NUM_1; // S3 has I2S0 and I2S1
#endif

    const int BLOCK_SIZE = 128;
    int32_t samples[128]; // Buffer
    
    // Config
    const uint32_t SAMPLE_RATE = 16000;
    // Threshold needs tuning. 
    // INMP441 is 24-bit, but often read as 32-bit. Quiet might be low, loud is high.
    // 32-bit signed max is 2^31.
    // We'll normalize or check raw magnitude.
    const int32_t VOLUME_THRESHOLD = 5000000; // Determine experimentally
    const uint32_t TRIGGER_COOLDOWN = 3000;   // ms
    const int EVENTS_REQUIRED = 3;            // Consecutive loud frames

    uint32_t lastTriggerTime = 0;
    int consecutiveLoudFrames = 0;

public:
    void init() {
        #if defined(CONFIG_IDF_TARGET_ESP32C3)
        // C3 might not support 2 I2S channels or has limitations. Skip for now.
        return; 
        #endif

        if (PIN_I2S_MIC_SCK == -1) return;

        i2s_config_t i2s_config = {
            .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
            .sample_rate = SAMPLE_RATE,
            .bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT,
            .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT, // Or RIGHT depending on Mic wiring (L/R pin)
            .communication_format = I2S_COMM_FORMAT_STAND_I2S,
            .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
            .dma_buf_count = 4,
            .dma_buf_len = BLOCK_SIZE,
            .use_apll = false,
            .tx_desc_auto_clear = false,
            .fixed_mclk = 0
        };

        i2s_pin_config_t pin_config = {
            .bck_io_num = PIN_I2S_MIC_SCK,
            .ws_io_num = PIN_I2S_MIC_WS,
            .data_out_num = I2S_PIN_NO_CHANGE,
            .data_in_num = PIN_I2S_MIC_SD
        };

        esp_err_t err = i2s_driver_install(I2S_PORT, &i2s_config, 0, NULL);
        if (err != ESP_OK) {
            Serial.printf("Failed to install I2S driver: %d\n", err);
            return;
        }

        err = i2s_set_pin(I2S_PORT, &pin_config);
        if (err != ESP_OK) {
            Serial.printf("Failed to set I2S pins: %d\n", err);
            return;
        }

        Serial.println("Audio Input (Mic) Initialized");
    }

    void tick() {
        #if defined(CONFIG_IDF_TARGET_ESP32C3)
        return;
        #endif

        if (PIN_I2S_MIC_SCK == -1) return;

        size_t bytesRead = 0;
        // Non-blocking read (timeout = 0)
        // Check if data is available first or just try reading
        // We'll read one block. If not enough data, it returns fewer bytes or 0.
        esp_err_t err = i2s_read(I2S_PORT, &samples, sizeof(samples), &bytesRead, 0);
        
        if (err == ESP_OK && bytesRead > 0) {
            // Process samples
            int samplesRead = bytesRead / sizeof(int32_t);
            int64_t sumSq = 0;
            
            for (int i = 0; i < samplesRead; i++) {
                // Determine sample value. 
                // I2S 32-bit read from 24-bit mic usually shifts data.
                // We just want Magnitude.
                int32_t val = samples[i] >> 8; // Adjust if needed
                sumSq += (int64_t)val * val;
            }
            
            if (samplesRead > 0) {
                float rms = sqrt(sumSq / samplesRead);
                
                // Debug occasionally
                // if (millis() % 1000 == 0) Serial.printf("Mic RMS: %.0f\n", rms);

                if (rms > VOLUME_THRESHOLD) {
                    consecutiveLoudFrames++;
                } else {
                    consecutiveLoudFrames = 0;
                }
            }
        }

        // Trigger Event
        if (consecutiveLoudFrames > EVENTS_REQUIRED) {
            if (millis() - lastTriggerTime > TRIGGER_COOLDOWN) {
                Serial.println("EVENT: Wake Word (Loud Noise) Detected!");
                EventBus::getInstance().publish(BotEvent::WAKE_WORD);
                lastTriggerTime = millis();
                consecutiveLoudFrames = 0;
            }
        }
    }
};
