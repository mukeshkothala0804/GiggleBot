#pragma once
#include <Arduino.h>
#include <ArduinoJson.h>
#include <map>
#include "Types.h"
#include "FileSystem.h"

struct BotAction {
    String visualPath;
    String audioPath;
    int priority;
    bool isValid() { return visualPath.length() > 0 || audioPath.length() > 0; }
};

class ConfigManager {
private:
    std::map<BotEvent, BotAction> eventMap;
    String idleAnimation;

public:
    bool load();
    BotAction getAction(BotEvent event);
    String getIdleAnimation() { return idleAnimation; }
};
