#pragma once
#include <Arduino.h>

#if defined(CONFIG_IDF_TARGET_ESP32C3)
    // --- ESP32-C3 Configuration ---
    // Note: C3 has fewer pins. GPIO 12-17 are usually Flash.
    
    // Display (I2C)
    #define PIN_I2C_SDA 5
    #define PIN_I2C_SCL 6
    
    // Audio (I2S)
    #define PIN_I2S_BCLK 0
    #define PIN_I2S_LRC  1
    #define PIN_I2S_DOUT 3 // GPIO 2 is often strap
    
    // Input
    #define PIN_INPUT_BTN 9 // Boot button on C3-DevKitM-1
    
#else
    // --- ESP32-S3 Configuration ---
    
    // Display (I2C) - Adjust for your board
    #define PIN_I2C_SDA 8
    #define PIN_I2C_SCL 9
    
    // Audio (I2S)
    #define PIN_I2S_BCLK 15
    #define PIN_I2S_LRC  16
    #define PIN_I2S_DOUT 17
    
    // Input
    #define PIN_INPUT_BTN 0 // Boot button on S3-DevKitC-1
#endif
