#pragma once
#include <Arduino.h>
#include <OneButton.h>
#include "../include/Pins.h"
#include "EventBus.h"

class InputDriver {
private:
    OneButton btn;

public:
    // TTP223 is usually Active High (Output goes HIGH on touch).
    // OneButton(pin, activeLow) -> activeLow=false for Active High.
    InputDriver() : btn(PIN_TOUCH, false) {} 

    void init() {
        // OneButton sets pin mode, but for TTP223 we might want INPUT (floating) or INPUT_PULLDOWN if not built-in
        // The library handles input mode based on activeLow (INPUT_PULLUP if activeLow).
        // If activeHigh, it uses INPUT. TTP223 drives the pin, so INPUT is fine.
        
        // Attach callback using lambda to capture 'this'
        btn.attachClick([](void *scope) {
            ((InputDriver*)scope)->onClick();
        }, this);
        
        btn.attachDoubleClick([](void *scope) {
            ((InputDriver*)scope)->onDoubleClick();
        }, this);

        btn.attachLongPressStart([](void *scope) {
            ((InputDriver*)scope)->onLongPress();
        }, this);

        Serial.println("Input Initialized");
    }

    void tick() {
        btn.tick();
    }

    void onClick() {
        Serial.println("EVENT: Tap Detected!");
        EventBus::getInstance().publish(BotEvent::TAP);
    }

    void onDoubleClick() {
        Serial.println("EVENT: Double Tap Detected!");
        EventBus::getInstance().publish(BotEvent::DOUBLE_TAP);
    }

    void onLongPress() {
        Serial.println("EVENT: Long Press Detected!");
        EventBus::getInstance().publish(BotEvent::LONG_PRESS);
    }
};
