#include "AssetLoader.h"

void AssetLoader::play(String path, bool loop) {
    stop();
    
    // Check if path starts with /
    if (!path.startsWith("/")) {
        path = "/" + path;
    }

    Serial.printf("AssetLoader: Playing %s (Loop: %d)\n", path.c_str(), loop);
    currentFile = LittleFS.open(path.c_str(), "r");
    
    if (!currentFile) {
        Serial.printf("AssetLoader: Failed to open file %s\n", path.c_str());
        return;
    }
    
    isPlaying = true;
    isLooping = loop;
    lastFrameTime = 0; // Force immediate draw
}

void AssetLoader::stop() {
    if (currentFile) {
        currentFile.close();
    }
    isPlaying = false;
    isLooping = false;
}

void AssetLoader::update() {
    if (!isPlaying) return;

    if (millis() - lastFrameTime >= frameDelay) {
        // Read next frame
        size_t bytesRead = currentFile.read(frameBuffer, FRAME_BUFFER_SIZE);
        
        if (bytesRead < FRAME_BUFFER_SIZE) {
            // End of file or partial frame
            if (isLooping) {
                // Loop: Rewind and try reading again
                currentFile.seek(0);
                bytesRead = currentFile.read(frameBuffer, FRAME_BUFFER_SIZE);
                if (bytesRead < FRAME_BUFFER_SIZE) {
                     // File too small or empty?
                     stop();
                     return;
                }
            } else {
                // Not looping: Stop
                stop();
                // Notify via callback? For now just log.
                Serial.println("AssetLoader: Animation Finished");
                return;
            }
        }

        // Draw the frame
        display->drawFrame(frameBuffer);
        lastFrameTime = millis();
    }
}
