#pragma once
#include <Arduino.h>

// Bot Events for the EventBus
enum class BotEvent {
    NONE = 0,
    TAP,
    DOUBLE_TAP,
    TRIPLE_TAP,
    LONG_PRESS,
    TAP_HOLD,
    TWO_FINGER_TAP,
    SIDE_TAP,
    TOP_TAP,
    SWIPE_LEFT,
    SWIPE_RIGHT,
    SWIPE_UP,
    SWIPE_DOWN,
    RUB,
    TICKLE,
    PALM_COVER,
    SHAKE,
    TILT,
    FREEFALL,
    ROLL,
    BATTERY_LOW,
    BATTERY_CRITICAL,
    CHARGING_START,
    CHARGING_STOP,
    WIFI_CONNECTED,
    WIFI_DISCONNECTED,
    CONFIG_UPDATED,
    WAKE_WORD,
    ERROR
};

// Convert string to event for JSON parsing
inline BotEvent stringToEvent(const String& s) {
    if (s == "WAKE_WORD") return BotEvent::WAKE_WORD;
    if (s == "TAP") return BotEvent::TAP;
    if (s == "DOUBLE_TAP") return BotEvent::DOUBLE_TAP;
    if (s == "TRIPLE_TAP") return BotEvent::TRIPLE_TAP;
    if (s == "LONG_PRESS" || s == "LONG_TOUCH") return BotEvent::LONG_PRESS;
    if (s == "TAP_HOLD") return BotEvent::TAP_HOLD;
    if (s == "TWO_FINGER_TAP") return BotEvent::TWO_FINGER_TAP;
    if (s == "SIDE_TAP") return BotEvent::SIDE_TAP;
    if (s == "TOP_TAP") return BotEvent::TOP_TAP;
    if (s == "SWIPE_LEFT") return BotEvent::SWIPE_LEFT;
    if (s == "SWIPE_RIGHT") return BotEvent::SWIPE_RIGHT;
    if (s == "SWIPE_UP") return BotEvent::SWIPE_UP;
    if (s == "SWIPE_DOWN") return BotEvent::SWIPE_DOWN;
    if (s == "RUB") return BotEvent::RUB;
    if (s == "TICKLE") return BotEvent::TICKLE;
    if (s == "PALM_COVER") return BotEvent::PALM_COVER;
    if (s == "SHAKE") return BotEvent::SHAKE;
    if (s == "TILT") return BotEvent::TILT;
    if (s == "FREEFALL") return BotEvent::FREEFALL;
    if (s == "ROLL") return BotEvent::ROLL;
    if (s == "BATTERY_LOW") return BotEvent::BATTERY_LOW;
    if (s == "CHARGING_START") return BotEvent::CHARGING_START;
    if (s == "CHARGING_STOP") return BotEvent::CHARGING_STOP;
    if (s == "WIFI_CONNECTED") return BotEvent::WIFI_CONNECTED;
    if (s == "WIFI_DISCONNECTED") return BotEvent::WIFI_DISCONNECTED;
    if (s == "WAKE_WORD") return BotEvent::WAKE_WORD;
    return BotEvent::NONE;
}

inline String eventToString(BotEvent e) {
    switch(e) {
        case BotEvent::WAKE_WORD: return "WAKE_WORD";
        case BotEvent::TAP: return "TAP";
        case BotEvent::DOUBLE_TAP: return "DOUBLE_TAP";
        case BotEvent::TRIPLE_TAP: return "TRIPLE_TAP";
        case BotEvent::LONG_PRESS: return "LONG_PRESS";
        case BotEvent::TAP_HOLD: return "TAP_HOLD";
        case BotEvent::TWO_FINGER_TAP: return "TWO_FINGER_TAP";
        case BotEvent::SIDE_TAP: return "SIDE_TAP";
        case BotEvent::TOP_TAP: return "TOP_TAP";
        case BotEvent::SWIPE_LEFT: return "SWIPE_LEFT";
        case BotEvent::SWIPE_RIGHT: return "SWIPE_RIGHT";
        case BotEvent::SWIPE_UP: return "SWIPE_UP";
        case BotEvent::SWIPE_DOWN: return "SWIPE_DOWN";
        case BotEvent::RUB: return "RUB";
        case BotEvent::TICKLE: return "TICKLE";
        case BotEvent::PALM_COVER: return "PALM_COVER";
        case BotEvent::SHAKE: return "SHAKE";
        case BotEvent::TILT: return "TILT";
        case BotEvent::FREEFALL: return "FREEFALL";
        case BotEvent::ROLL: return "ROLL";
        case BotEvent::BATTERY_LOW: return "BATTERY_LOW";
        case BotEvent::BATTERY_CRITICAL: return "BATTERY_CRITICAL";
        case BotEvent::CHARGING_START: return "CHARGING_START";
        case BotEvent::CHARGING_STOP: return "CHARGING_STOP";
        case BotEvent::WIFI_CONNECTED: return "WIFI_CONNECTED";
        case BotEvent::WIFI_DISCONNECTED: return "WIFI_DISCONNECTED";
        default: return "UNKNOWN";
    }
}

// Display Constants
#define DISPLAY_WIDTH 128
#define DISPLAY_HEIGHT 64
#define FRAME_BUFFER_SIZE (DISPLAY_WIDTH * DISPLAY_HEIGHT / 8) // 1024 bytes
