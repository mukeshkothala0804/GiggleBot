#pragma once
#include <Arduino.h>
#include "../include/Pins.h"
#include "EventBus.h"

class TiltDriver {
private:
    uint8_t pin1;
    uint8_t pin2;
    
    bool state1;
    bool state2;
    
    uint32_t lastDebounceTime1;
    uint32_t lastDebounceTime2;
    
    bool lastReading1;
    bool lastReading2;

    const uint32_t DEBOUNCE_DELAY = 200; // ms to confirm tilt
    const uint32_t COOLDOWN = 1000;

    uint32_t lastEventTime;

public:
    TiltDriver() : pin1(PIN_TILT_1), pin2(PIN_TILT_2), 
                   state1(LOW), state2(LOW), 
                   lastDebounceTime1(0), lastDebounceTime2(0),
                   lastReading1(LOW), lastReading2(LOW),
                   lastEventTime(0) {}

    void init() {
        if (pin1 != (uint8_t)-1) pinMode(pin1, INPUT_PULLUP);
        if (pin2 != (uint8_t)-1) pinMode(pin2, INPUT_PULLUP);
        Serial.println("Tilt Driver Initialized");
    }

    void tick() {
        checkPin(pin1, lastReading1, state1, lastDebounceTime1, BotEvent::TILT);
        checkPin(pin2, lastReading2, state2, lastDebounceTime2, BotEvent::ROLL);
    }

private:
    void checkPin(uint8_t pin, bool &lastReading, bool &currentState, uint32_t &lastDebounceTime, BotEvent event) {
        if (pin == (uint8_t)-1) return;

        bool reading = digitalRead(pin);

        // If switch noise reset timer
        if (reading != lastReading) {
            lastDebounceTime = millis();
        }
        lastReading = reading;

        if ((millis() - lastDebounceTime) > DEBOUNCE_DELAY) {
            // State has been stable
            if (reading != currentState) {
                currentState = reading;
                
                // State changed. 
                // Determine which state is "Tilted". 
                // Usually these switches are Closed (LOW) when upright and Open (HIGH) when tilted, or vice versa.
                // We'll trigger on ONE of the edges. Let's assume HIGH = Tilted (Open circuit).
                // Or just trigger on any stable change for now as "Interaction".
                
                // Let's assume HIGH is the "Active/Tilted" state for typical ball switches (circuit breaks).
                if (currentState == HIGH) { 
                    if (millis() - lastEventTime > COOLDOWN) {
                         Serial.printf("EVENT: %s Detected!\n", eventToString(event).c_str());
                         EventBus::getInstance().publish(event);
                         lastEventTime = millis();
                    }
                }
            }
        }
    }
};
