#include "ConfigManager.h"

bool ConfigManager::load() {
    Serial.println("ConfigManager: Loading personality.json...");
    String json = FileSystem::readFile("/personality.json");
    if(json.length() == 0) {
        Serial.println("ConfigManager: Failed to read config file");
        return false;
    }

    // ArduinoJson v7 uses JsonDocument without size. 
    // If using v6, this might need DynamicJsonDocument doc(4096);
    JsonDocument doc; 
    DeserializationError error = deserializeJson(doc, json);

    if (error) {
        Serial.print("ConfigManager: JSON deserialization failed: ");
        Serial.println(error.c_str());
        return false;
    }

    // Parse Idle
    idleAnimation = doc["idle"]["animation"].as<String>();
    Serial.printf("Config: Idle anim: %s\n", idleAnimation.c_str());

    // Parse Events
    JsonObject events = doc["events"];
    for (JsonPair kv : events) {
        String eventName = kv.key().c_str();
        BotEvent event = stringToEvent(eventName);
        
        if (event != BotEvent::NONE) {
            BotAction action;
            action.visualPath = kv.value()["visual"].as<String>();
            action.audioPath = kv.value()["audio"].as<String>();
            action.priority = kv.value()["priority"] | 1;
            
            eventMap[event] = action;
            Serial.printf("Config: Mapped %s -> V:%s A:%s\n", 
                eventName.c_str(), action.visualPath.c_str(), action.audioPath.c_str());
        }
    }

    return true;
}

BotAction ConfigManager::getAction(BotEvent event) {
    if (eventMap.count(event)) {
        return eventMap[event];
    }
    return BotAction{"", "", 0};
}
