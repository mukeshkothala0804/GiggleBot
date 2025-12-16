#pragma once
#include <Arduino.h>
#include <LittleFS.h>
#include "DisplayDriver.h"
#include "Types.h"

class AssetLoader {
private:
    DisplayDriver* display;
    File currentFile;
    bool isPlaying;
    bool isLooping;
    unsigned long lastFrameTime;
    int frameDelay;
    
    // Buffer for one frame
    uint8_t frameBuffer[FRAME_BUFFER_SIZE];

public:
    AssetLoader(DisplayDriver* d) : display(d), isPlaying(false), isLooping(false), lastFrameTime(0), frameDelay(33) {}

    void play(String path, bool loop = false);
    void stop();
    void update();
    bool isBusy() { return isPlaying; }
};
