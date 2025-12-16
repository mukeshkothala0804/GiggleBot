#pragma once
#include <Arduino.h>
#include <WiFi.h>

class RadioManager {
private:
    bool wifiEnabled;
    bool bleEnabled;
    static RadioManager* instance;

    RadioManager() : wifiEnabled(false), bleEnabled(false) {}

public:
    static RadioManager* getInstance();

    void init();
    void beginWiFiAP(const char* ssid, const char* password = nullptr);
    void beginWiFiSTA(const char* ssid, const char* password);
    void beginBLE(); // Handled by BLEManager, but coordinated here if needed
    
    // Coexistence helper
    void setCoexistence(bool enable);
};
