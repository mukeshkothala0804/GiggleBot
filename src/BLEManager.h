#pragma once
#include <Arduino.h>
#include <NimBLEDevice.h>
#include "EventBus.h"

// UUIDs
#define SERVICE_UUID           "6947474C-4542-4F54-0001-000000000001"
#define CHAR_COMMAND_UUID      "6947474C-4542-4F54-0002-000000000001"
#define CHAR_STATUS_UUID       "6947474C-4542-4F54-0003-000000000001"

class BLEManager : public NimBLEServerCallbacks, public NimBLECharacteristicCallbacks {
private:
    NimBLEServer* pServer;
    NimBLEService* pService;
    NimBLECharacteristic* pCommandChar;
    NimBLECharacteristic* pStatusChar;
    bool deviceConnected;

public:
    BLEManager();
    void init(const std::string& deviceName);
    void updateStatus(const String& status);

    // Callbacks
    void onConnect(NimBLEServer* pServer, NimBLEConnInfo& connInfo) override;
    void onDisconnect(NimBLEServer* pServer, NimBLEConnInfo& connInfo, int reason) override;
    void onWrite(NimBLECharacteristic* pCharacteristic, NimBLEConnInfo& connInfo) override;
};
