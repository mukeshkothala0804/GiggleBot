#pragma once
#include <Arduino.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>
#include "FileSystem.h"
#include "EventBus.h"

class WebManager {
private:
    AsyncWebServer* server;

public:
    WebManager();
    void init();
    void begin();
};
