#include "WebManager.h"
#include <LittleFS.h>
#include <ArduinoJson.h>

WebManager::WebManager() {
    server = new AsyncWebServer(80);
}

void WebManager::init() {
    // Serve static files
    server->serveStatic("/", LittleFS, "/").setDefaultFile("index.html");

    // DNS Server for Captive Portal
    dnsServer.start(53, "*", WiFi.softAPIP());

    // Redirect unknown requests to Captive Portal
    server->onNotFound([](AsyncWebServerRequest *request){
        request->redirect("http://" + WiFi.softAPIP().toString() + "/");
    });

    // API: Status
    server->on("/api/status", HTTP_GET, [](AsyncWebServerRequest *request){
        JsonDocument doc;
        doc["uptime"] = millis();
        doc["heap"] = ESP.getFreeHeap();
        doc["ssid"] = WiFi.SSID();
        doc["ip"] = WiFi.localIP().toString();
        
        String response;
        serializeJson(doc, response);
        request->send(200, "application/json", response);
    });

    // API: Config (POST)
    server->on("/api/config", HTTP_POST, [](AsyncWebServerRequest *request){
        request->send(200, "text/plain", "OK");
    }, NULL, [](AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total){
        // Handle body
        static String jsonBuffer;
        if (index == 0) jsonBuffer = "";
        
        for(size_t i=0; i<len; i++) {
            jsonBuffer += (char)data[i];
        }

        if (index + len == total) {
            Serial.println("Config Received via Web:");
            Serial.println(jsonBuffer);
            
            // Save to file
            FileSystem::writeFile("/personality.json", jsonBuffer.c_str());
            
            // Trigger update
            EventBus::getInstance().publish(BotEvent::CONFIG_UPDATED);
        }
    });

    // CORS (Simple)
    DefaultHeaders::Instance().addHeader("Access-Control-Allow-Origin", "*");
}

void WebManager::begin() {
    server->begin();
    Serial.println("Web Server Started");
}

void WebManager::loop() {
    dnsServer.processNextRequest();
}
