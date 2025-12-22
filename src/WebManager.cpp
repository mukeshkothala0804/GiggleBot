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

    // API: Config (GET)
    server->on("/api/config", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send(LittleFS, "/personality.json", "application/json");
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

    // API: List Files
    server->on("/api/files", HTTP_GET, [](AsyncWebServerRequest *request){
        JsonDocument doc;
        JsonArray array = doc.to<JsonArray>();
        
        File root = LittleFS.open("/");
        if(!root){
            request->send(500, "application/json", "{\"error\":\"Failed to open root\"}");
            return;
        }
        
        File file = root.openNextFile();
        while(file){
            JsonObject obj = array.add<JsonObject>();
            obj["name"] = String(file.name());
            obj["size"] = file.size();
            file = root.openNextFile();
        }
        
        String response;
        serializeJson(doc, response);
        request->send(200, "application/json", response);
    });

    // API: Delete File
    server->on("/api/files", HTTP_DELETE, [](AsyncWebServerRequest *request){
        if(request->hasParam("name")){
            String filename = request->getParam("name")->value();
            if(!filename.startsWith("/")) filename = "/" + filename;
            
            if(LittleFS.remove(filename)){
                request->send(200, "text/plain", "Deleted");
            } else {
                request->send(500, "text/plain", "Failed to delete");
            }
        } else {
            request->send(400, "text/plain", "Missing name param");
        }
    });

    // API: Upload File
    server->on("/api/upload", HTTP_POST, 
    [](AsyncWebServerRequest *request){
        request->send(200, "text/plain", "OK");
    }, 
    [](AsyncWebServerRequest *request, String filename, size_t index, uint8_t *data, size_t len, bool final){
        if(!filename.startsWith("/")) filename = "/" + filename;
        
        File file;
        if(index == 0) {
            Serial.printf("Upload Start: %s\n", filename.c_str());
            file = LittleFS.open(filename, "w"); // Truncate
        } else {
            file = LittleFS.open(filename, "a"); // Append
        }
        
        if(file){
            file.write(data, len);
            file.close();
        }
        
        if(final){
             Serial.printf("Upload End: %s\n", filename.c_str());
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
