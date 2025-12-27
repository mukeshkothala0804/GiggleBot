#pragma once
#include <Arduino.h>
#include "Types.h"
#include "ConfigManager.h"
#include "AssetLoader.h"
#include "AudioDriver.h"
#include "EventBus.h"

enum class EngineState {
    BOOT,
    IDLE,
    INTERACTION
};

class EmotionEngine {
private:
    ConfigManager config;
    AssetLoader* assets;
    AudioDriver* audio;
    DisplayDriver* display;
    
    EngineState state;
    unsigned long stateStartTime;
    unsigned long debugTimer;

    void enterIdle();
    void playReaction(BotAction action, BotEvent event);
    void onEvent(BotEvent event);

public:
    EmotionEngine() : assets(nullptr), audio(nullptr), display(nullptr), state(EngineState::BOOT), debugTimer(0) {}
    
    void init(DisplayDriver* d, AudioDriver* a);
    void loop();
};
