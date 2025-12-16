#include <Arduino.h>
#include "Pins.h"
#include "FileSystem.h"
#include "DisplayDriver.h"
#include "AudioDriver.h"
#include "InputDriver.h"

// Globals
DisplayDriver display;
AudioDriver audio;
InputDriver input;

void setup() {
    Serial.begin(115200);
    // Brief delay to allow Serial monitor to catch up
    delay(2000); 
    Serial.println("\n--- GiggleBot Firmware Phase 1 ---");

    // 1. Filesystem
    Serial.println("Initializing Filesystem...");
    if(FileSystem::init()) {
        FileSystem::writeFile("/boot.log", "GiggleBot Booted successfully");
        Serial.print("File Test Read: ");
        Serial.println(FileSystem::readFile("/boot.log"));
    }

    // 2. Display
    Serial.println("Initializing Display...");
    display.init();
    display.showSplash();

    // 3. Audio
    Serial.println("Initializing Audio...");
    audio.init();
    audio.playTest();

    // 4. Input
    Serial.println("Initializing Input...");
    input.init();

    Serial.println("System Ready. Waiting for interactions...");
}

void loop() {
    // Critical loops for Audio and Input
    audio.loop();
    input.tick();
    
    // Simple verification heartbeat
    static unsigned long lastStats = 0;
    if (millis() - lastStats > 5000) {
        lastStats = millis();
        Serial.printf("Heartbeat - Free Heap: %d bytes\n", ESP.getFreeHeap());
    }
}
