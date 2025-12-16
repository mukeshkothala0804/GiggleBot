#pragma once
#include <Arduino.h>
#include <OneButton.h>
#include "../include/Pins.h"
#include "EventBus.h"

class InputDriver {
private:
    OneButton btn;

public:
    InputDriver() : btn(PIN_INPUT_BTN, true) {} // active low

    void init() {
        // Attach callback using lambda to capture 'this'
        btn.attachClick([](void *scope) {
            ((InputDriver*)scope)->onClick();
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
};
