#pragma once
#include <Arduino.h>

#if defined(CONFIG_IDF_TARGET_ESP32C3)
    // --- ESP32-C3 Configuration ---
    // Note: C3 has fewer pins. GPIO 12-17 are usually Flash.
    
    // Display (I2C)
    #define PIN_I2C_SDA 5
    #define PIN_I2C_SCL 6
    
    // Audio Output (I2S) - Remapped for XIAO C3 (Native USB leaves 20/21 free)
    #define PIN_I2S_BCLK 20
    #define PIN_I2S_LRC  21
    #define PIN_I2S_DOUT 3 
    
    // Audio Input (I2S) - Disabled on C3 (No pins left / Code limited)
    #define PIN_I2S_MIC_SCK -1
    #define PIN_I2S_MIC_WS  -1 
    #define PIN_I2S_MIC_SD  -1 

    // Input Sensors
    #define PIN_INPUT_BTN 9 // Boot button
    #define PIN_TOUCH     4
    #define PIN_VIB       7
    #define PIN_TILT_1    10 // Moved from 18 (USB D-)
    #define PIN_TILT_2    8  // Moved from 19 (USB D+). GPIO 8 is Strap (High=Log), ensure not held Low at boot.

#else
    // --- ESP32-S3 Configuration ---
    // Remapped for Seeed Studio XIAO ESP32S3
    
    // Display (I2C)
    #define PIN_I2C_SDA 5 // D4
    #define PIN_I2C_SCL 6 // D5
    
    // Audio Output (I2S - Port 0)
    #define PIN_I2S_BCLK 1 // D0
    #define PIN_I2S_LRC  2 // D1
    #define PIN_I2S_DOUT 3 // D2
    
    // Audio Input (I2S - Port 1)
    #define PIN_I2S_MIC_SCK 7 // D8
    #define PIN_I2S_MIC_WS  8 // D9
    #define PIN_I2S_MIC_SD  9 // D10

    // Input Sensors
    #define PIN_INPUT_BTN 0  // Internal Boot Button
    #define PIN_TOUCH     4  // D3
    #define PIN_VIB       43 // D6
    #define PIN_TILT_1    44 // D7
    #define PIN_TILT_2    -1 // Disabled (No pins left)
#endif
