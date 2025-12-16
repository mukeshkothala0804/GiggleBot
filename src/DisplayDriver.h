#pragma once
#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>
#include "../include/Pins.h"

// SSD1106 128x64 Driver (often compatible with 1.3" OLEDs)
// Using HW I2C
// Note: Changed to SSD1306 temporarily for compilation verification. 
// If using SSD1106, ensure U8G2_SSD1106_128X64_NONAME_F_HW_I2C is supported by your U8g2 version.
class DisplayDriver {
private:
    // Full buffer mode for smooth animations
    // Fallback to SSD1306 for compatibility checking
    U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2;

public:
    // Initialize with specific I2C pins
    DisplayDriver() : u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE, /* clock=*/ PIN_I2C_SCL, /* data=*/ PIN_I2C_SDA) {}

    void init() {
        u8g2.begin();
        u8g2.setPowerSave(0); // Wake up
        u8g2.clearBuffer();
        u8g2.setFont(u8g2_font_ncenB08_tr);
        u8g2.drawStr(0, 10, "GiggleBot Init...");
        u8g2.sendBuffer();
        Serial.println("Display Initialized");
    }

    void showSplash() {
        u8g2.clearBuffer();
        u8g2.setFont(u8g2_font_ncenB14_tr);
        u8g2.drawStr(10, 30, "GiggleBot");
        u8g2.setFont(u8g2_font_5x7_tr);
        u8g2.drawStr(35, 50, "Phase 1");
        u8g2.sendBuffer();
    }

    // Prepare for AssetLoader: Draw a raw bitmap frame (1024 bytes for 128x64)
    // Format: Vertical page addressing (standard SSD1306/SSD1106)
    void drawFrame(const uint8_t* buffer) {
        if (!buffer) return;
        
        // Direct buffer access for speed
        uint8_t* ptr = u8g2.getBufferPtr();
        // 128 * 64 bits = 8192 bits = 1024 bytes
        memcpy(ptr, buffer, 1024); 
        u8g2.sendBuffer();
    }

    // Clear screen helper
    void clear() {
        u8g2.clearBuffer();
        u8g2.sendBuffer();
    }
    
    // Direct access if needed
    U8G2& getU8G2() { return u8g2; }
};
