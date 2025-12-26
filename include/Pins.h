#pragma once
#include <Arduino.h>

#if defined(CONFIG_IDF_TARGET_ESP32C3)
    // --- ESP32-C3 Configuration ---
    // Note: C3 has fewer pins. GPIO 12-17 are usually Flash.
    
    // Display (I2C)
    #define PIN_I2C_SDA 5
    #define PIN_I2C_SCL 6
    
    // Audio Output (I2S)
    #define PIN_I2S_BCLK 0
    #define PIN_I2S_LRC  1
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
    
    // Display (I2C)
    #define PIN_I2C_SDA 8
    #define PIN_I2C_SCL 9
    
    // Audio Output (I2S - Port 0)
    #define PIN_I2S_BCLK 15
    #define PIN_I2S_LRC  16
    #define PIN_I2S_DOUT 17
    
    // Audio Input (I2S - Port 1)
    // Moved from 41/42 (JTAG) to 5/6 to avoid conflict
    #define PIN_I2S_MIC_SCK 5
    #define PIN_I2S_MIC_WS  6
    #define PIN_I2S_MIC_SD  4 // Changed from 2 (Strap Pin) to 4

    // Input Sensors
    #define PIN_INPUT_BTN 0  // Boot button
    #define PIN_TOUCH     12 // TTP223
    #define PIN_VIB       13 // 801S
    #define PIN_TILT_1    14 // HS-S27P
    #define PIN_TILT_2    21 // HS-S27P (2nd Axis if needed)
#endif
