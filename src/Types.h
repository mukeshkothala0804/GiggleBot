#pragma once
#include <Arduino.h>

// Bot Events for the EventBus
enum class BotEvent {
    NONE = 0,
    TAP,
    DOUBLE_TAP,
    LONG_PRESS,
    SHAKE,
    BATTERY_LOW,
    BATTERY_CRITICAL,
    CHARGING_START,
    CHARGING_STOP,
    WIFI_CONNECTED,
    WIFI_DISCONNECTED,
    CONFIG_UPDATED,
    ERROR
};

// Convert string to event for JSON parsing
inline BotEvent stringToEvent(const String& s) {
    if (s == "TAP") return BotEvent::TAP;
    if (s == "DOUBLE_TAP") return BotEvent::DOUBLE_TAP;
    if (s == "LONG_PRESS") return BotEvent::LONG_PRESS;
    if (s == "SHAKE") return BotEvent::SHAKE;
    if (s == "BATTERY_LOW") return BotEvent::BATTERY_LOW;
    return BotEvent::NONE;
}

// Display Constants
#define DISPLAY_WIDTH 128
#define DISPLAY_HEIGHT 128
#define FRAME_BUFFER_SIZE (DISPLAY_WIDTH * DISPLAY_HEIGHT / 8) // 2048 bytes
