#pragma once
#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>
#include "../include/Pins.h"
#include "Types.h"

// 1.3" 128x64 OLED Driver (SH1106)
// Note: If using a different controller (e.g. SSD1306), update this line.
// We use SH1106 which is common for monochrome 128x64 1.3" displays.
class DisplayDriver {
private:
    // Full buffer mode for smooth animations
    // Using SH1106 128x64 generic template
    U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2;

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
        Serial.println("Display Initialized (128x64)");
    }

    void showSplash() {
        u8g2.clearBuffer();
        u8g2.setFont(u8g2_font_ncenB14_tr);
        u8g2.drawStr(10, 30, "GiggleBot");
        u8g2.setFont(u8g2_font_5x7_tr);
        u8g2.drawStr(35, 50, "Phase 2");
        u8g2.sendBuffer();
    }

    // Prepare for AssetLoader: Draw a raw bitmap frame
    // Format: Vertical page addressing (standard U8g2 layout)
    void drawFrame(const uint8_t* buffer) {
        if (!buffer) return;
        
        // Direct buffer access for speed
        uint8_t* ptr = u8g2.getBufferPtr();
        // Copy full frame buffer
        memcpy(ptr, buffer, FRAME_BUFFER_SIZE); 
        u8g2.sendBuffer();
    }

    // Clear screen helper
    void clear() {
        u8g2.clearBuffer();
        u8g2.sendBuffer();
    }

    void drawText(int x, int y, const char* text) {
        u8g2.setFont(u8g2_font_ncenB08_tr);
        u8g2.drawStr(x, y, text);
        u8g2.sendBuffer();
    }
    
    // Direct access if needed
    U8G2& getU8G2() { return u8g2; }
};
