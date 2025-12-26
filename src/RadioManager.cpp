#include "RadioManager.h"
#include <esp_wifi.h>

RadioManager* RadioManager::instance = nullptr;

RadioManager* RadioManager::getInstance() {
    if (!instance) {
        instance = new RadioManager();
    }
    return instance;
}

void RadioManager::init() {
    // Enable software coexistence
    // This is often default, but ensuring it's set
    // esp_coex_preference_set(ESP_COEX_PREFER_BALANCE); // Default
}

void RadioManager::beginWiFiAP(const char* ssid, const char* password) {
    WiFi.mode(WIFI_AP);
    // Disable power saving to ensure UART/USB stability
    WiFi.setSleep(false);
    
    if (password) {
        WiFi.softAP(ssid, password);
    } else {
        WiFi.softAP(ssid);
    }
    wifiEnabled = true;
    Serial.printf("AP Started: %s IP: %s\n", ssid, WiFi.softAPIP().toString().c_str());
}

void RadioManager::beginWiFiSTA(const char* ssid, const char* password) {
    WiFi.mode(WIFI_STA);
    // Disable power saving to ensure UART/USB stability
    WiFi.setSleep(false);

    WiFi.begin(ssid, password);
    wifiEnabled = true;
    // We don't block here; EventBus or status check handles connection
}

void RadioManager::beginBLE() {
    bleEnabled = true;
    // BLE init is handled by BLEManager, this just marks state
}

void RadioManager::setCoexistence(bool enable) {
   // ESP32 handles this automatically if CONFIG_SW_COEXIST_ENABLE is set in sdkconfig
   // But we can tweak performance if needed.
   // For now, no-op as we rely on default arbitration.
}
