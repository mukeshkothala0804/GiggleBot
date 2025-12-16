#pragma once
#include <Arduino.h>
#include <Audio.h>
#include <LittleFS.h>
#include "../include/Pins.h"

class AudioDriver {
private:
    Audio audio;

public:
    void init() {
        audio.setPinout(PIN_I2S_BCLK, PIN_I2S_LRC, PIN_I2S_DOUT);
        audio.setVolume(15); // Start with safe volume
        Serial.println("Audio Initialized");
    }

    void loop() {
        audio.loop();
    }
    
    void playTest() {
        // Use TTS for verification as it doesn't require filesystem assets
        Serial.println("Playing Audio Test...");
        audio.connecttospeech("GiggleBot System Online", "en"); 
    }

    void playFile(const char* path) {
        Serial.printf("Playing file: %s\n", path);
        // Assumes LittleFS is mounted
        audio.connecttoFS(LittleFS, path);
    }
    
    Audio& getAudio() { return audio; }
};
