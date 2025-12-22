#pragma once
#include <Arduino.h>
#include "../include/Pins.h"
#include "EventBus.h"

class VibrationDriver {
private:
    uint8_t pin;
    uint32_t lastTriggerTime;
    uint32_t shakeCount;
    bool lastState;
    
    // Config
    const uint32_t SHAKE_WINDOW = 1000; // ms
    const uint32_t SHAKE_THRESHOLD = 3;  // pulses to trigger shake
    const uint32_t COOLDOWN = 2000;      // ms between shakes

    uint32_t lastShakeEventTime = 0;

public:
    VibrationDriver() : pin(PIN_VIB), lastTriggerTime(0), shakeCount(0), lastState(LOW) {}

    void init() {
        if (pin == (uint8_t)-1) return; // Not configured
        pinMode(pin, INPUT); // 801S module usually drives high/low
        lastState = digitalRead(pin);
        Serial.println("Vibration Driver Initialized");
    }

    void tick() {
        if (pin == (uint8_t)-1) return;

        bool currentState = digitalRead(pin);
        
        // Detect Edge
        if (currentState != lastState) {
            lastState = currentState;
            
            // If it's the "active" edge (let's count both transitions for sensitivity)
            uint32_t now = millis();
            
            // Check window
            if (now - lastTriggerTime > SHAKE_WINDOW) {
                shakeCount = 0; // Reset if too slow
            }
            
            lastTriggerTime = now;
            shakeCount++;

            // Trigger Event
            if (shakeCount >= SHAKE_THRESHOLD) {
                if (now - lastShakeEventTime > COOLDOWN) {
                    Serial.println("EVENT: Shake Detected!");
                    EventBus::getInstance().publish(BotEvent::SHAKE);
                    lastShakeEventTime = now;
                    shakeCount = 0; // Reset
                }
            }
        }
    }
};
