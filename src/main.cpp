#include <Arduino.h>
#include "Pins.h"
#include "FileSystem.h"
#include "DisplayDriver.h"
#include "AudioDriver.h"
#include "InputDriver.h"
#include "EmotionEngine.h"
#include "RadioManager.h"
#include "BLEManager.h"
#include "WebManager.h"

// Globals
DisplayDriver display;
AudioDriver audio;
InputDriver input;
EmotionEngine engine;
BLEManager ble;
WebManager web;

void setup() {
    Serial.begin(115200);
    // Brief delay to allow Serial monitor to catch up
    delay(2000); 
    Serial.println("\n--- GiggleBot Firmware Phase 3 ---");

    // 1. Filesystem
    Serial.println("Initializing Filesystem...");
    if(FileSystem::init()) {
        Serial.println("FS Mounted");
    }

    // 2. Display
    Serial.println("Initializing Display...");
    display.init();
    display.showSplash();
    
    // 3. Audio
    Serial.println("Initializing Audio...");
    audio.init();

    // 4. Input
    Serial.println("Initializing Input...");
    input.init();

    // 5. Connectivity
    Serial.println("Initializing Connectivity...");
    RadioManager::getInstance()->init();
    
    // Start WiFi AP
    RadioManager::getInstance()->beginWiFiAP("GiggleBot-Setup");

    // Start BLE
    RadioManager::getInstance()->beginBLE(); // Sets flag
    ble.init("GiggleBot");

    // Start Web
    web.init();
    web.begin();

    // 6. Engine (Last, so it can subscribe to events)
    Serial.println("Initializing Emotion Engine...");
    engine.init(&display, &audio);

    Serial.println("System Ready. Waiting for interactions...");
}

void loop() {
    // Critical loops
    audio.loop();
    input.tick();
    engine.loop();
    web.loop();
    
    // Simple verification heartbeat
    static unsigned long lastStats = 0;
    if (millis() - lastStats > 5000) {
        lastStats = millis();
        // Serial.printf("Heartbeat - Free Heap: %d bytes\n", ESP.getFreeHeap());
    }
}
