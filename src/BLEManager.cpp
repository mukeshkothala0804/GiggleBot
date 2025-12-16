#include "BLEManager.h"

BLEManager::BLEManager() : deviceConnected(false) {}

void BLEManager::init(const std::string& deviceName) {
    NimBLEDevice::init(deviceName);
    
    // Create Server
    pServer = NimBLEDevice::createServer();
    pServer->setCallbacks(this);

    // Create Service
    pService = pServer->createService(SERVICE_UUID);

    // Command Characteristic (Write)
    pCommandChar = pService->createCharacteristic(
        CHAR_COMMAND_UUID,
        NIMBLE_PROPERTY::WRITE | NIMBLE_PROPERTY::WRITE_NR
    );
    pCommandChar->setCallbacks(this);

    // Status Characteristic (Read/Notify)
    pStatusChar = pService->createCharacteristic(
        CHAR_STATUS_UUID,
        NIMBLE_PROPERTY::READ | NIMBLE_PROPERTY::NOTIFY
    );

    // Start Service
    pService->start();

    // Advertise
    NimBLEAdvertising* pAdvertising = NimBLEDevice::getAdvertising();
    pAdvertising->addServiceUUID(SERVICE_UUID);
    pAdvertising->start();
    
    Serial.println("BLE Started. Waiting for connections...");
}

void BLEManager::updateStatus(const String& status) {
    if (deviceConnected) {
        pStatusChar->setValue(status.c_str());
        pStatusChar->notify();
    }
}

void BLEManager::onConnect(NimBLEServer* pServer, NimBLEConnInfo& connInfo) {
    deviceConnected = true;
    Serial.println("BLE Client Connected");
    EventBus::getInstance().publish(BotEvent::WIFI_CONNECTED);
}

void BLEManager::onDisconnect(NimBLEServer* pServer, NimBLEConnInfo& connInfo, int reason) {
    deviceConnected = false;
    Serial.println("BLE Client Disconnected");
    NimBLEDevice::startAdvertising();
}

void BLEManager::onWrite(NimBLECharacteristic* pCharacteristic, NimBLEConnInfo& connInfo) {
    std::string rxValue = pCharacteristic->getValue();
    if (rxValue.length() > 0) {
        String cmd = String(rxValue.c_str());
        Serial.print("BLE RX: ");
        Serial.println(cmd);
        
        // Try to map to event
        BotEvent event = stringToEvent(cmd);
        if (event != BotEvent::NONE) {
            EventBus::getInstance().publish(event);
        } else {
            // Handle other commands (e.g. JSON config updates?)
            // For now, just logging.
        }
    }
}
