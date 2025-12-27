#include "EmotionEngine.h"

void EmotionEngine::init(DisplayDriver* d, AudioDriver* a) {
    display = d;
    audio = a;
    assets = new AssetLoader(display);

    if (config.load()) {
        Serial.println("Engine: Config Loaded");
    } else {
        Serial.println("Engine: Config Load Failed");
    }

    // Subscribe to events
    EventBus::getInstance().subscribe([this](BotEvent e) {
        this->onEvent(e);
    });

    enterIdle();
}

void EmotionEngine::enterIdle() {
    state = EngineState::IDLE;
    String idleAnim = config.getIdleAnimation();
    if (idleAnim.length() > 0) {
        assets->play(idleAnim, true); // Loop
    }
}

void EmotionEngine::onEvent(BotEvent event) {
    if (event == BotEvent::CONFIG_UPDATED) {
        Serial.println("Engine: Config updated, reloading...");
        if (config.load()) {
            enterIdle();
        }
        return;
    }

    BotAction action = config.getAction(event);
    
    // Always react - if action is invalid, playReaction handles debug display
    Serial.printf("Engine: Reacting to event %s\n", eventToString(event).c_str());
    playReaction(action, event);
}

void EmotionEngine::playReaction(BotAction action, BotEvent event) {
    state = EngineState::INTERACTION;
    
    // Play Visual
    bool visualPlayed = false;
    if (action.visualPath.length() > 0) {
        assets->play(action.visualPath, false); // Play once
        visualPlayed = true;
        debugTimer = 0; // Reset debug timer since we have a real asset
    }

    // Debug: If no visual, show event name
    if (!visualPlayed && display) {
        assets->stop(); // Ensure idle animation stops
        display->clear();
        String text = "EVENT: " + eventToString(event);
        display->drawText(0, 35, text.c_str());
        debugTimer = millis(); // Set timer to hold display
    }

    // Play Audio
    if (action.audioPath.length() > 0) {
        audio->playFile(action.audioPath.c_str());
    }
}

void EmotionEngine::loop() {
    if (assets) assets->update();

    // Check for interaction end
    if (state == EngineState::INTERACTION) {
        // If we are playing an asset, wait for it
        if (assets->isBusy()) {
            return;
        }

        // If we are in debug mode (no asset), wait for timer
        if (debugTimer > 0) {
            if (millis() - debugTimer < 2000) {
                return; // Keep showing debug text
            }
            debugTimer = 0; // Timer expired
        }

        Serial.println("Engine: Interaction done, returning to idle");
        enterIdle();
    }
}
