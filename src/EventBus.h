#pragma once
#include <Arduino.h>
#include <vector>
#include <functional>
#include "Types.h"

using EventCallback = std::function<void(BotEvent)>;

class EventBus {
private:
    std::vector<EventCallback> listeners;
    
public:
    // Get singleton instance
    static EventBus& getInstance() {
        static EventBus instance;
        return instance;
    }

    void subscribe(EventCallback callback) {
        listeners.push_back(callback);
    }

    void publish(BotEvent event) {
        Serial.printf("BUS: Event %d\n", (int)event);
        for(auto& listener : listeners) {
            listener(event);
        }
    }
};
