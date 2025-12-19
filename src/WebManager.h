#pragma once
#include <Arduino.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>
#include <DNSServer.h>
#include "FileSystem.h"
#include "EventBus.h"

class WebManager {
private:
    AsyncWebServer* server;
    DNSServer dnsServer;

public:
    WebManager();
    void init();
    void begin();
    void loop();
};
