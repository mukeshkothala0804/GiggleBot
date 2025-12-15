# Tech Context

## Hardware
-   **MCU:** ESP32-S3 (Preferred) or ESP32-C3.
-   **Display:** SSD1106 OLED (128x128).
-   **Audio:** MAX98357A I2S Mono Amp.
-   **Storage:** Internal Flash (LittleFS) or External SD Card (SPI).

## Radio & Connectivity
-   **WiFi:** SoftAP + Station Mode (Web Server, OTA).
-   **Bluetooth:** BLE 5.0 (GATT Server, Beacons).
-   **Coexistence:** Enabled (`CONFIG_ESP32_WIFI_SW_COEXIST_ENABLE`).
    -   *Constraint:* Simultaneous heavy WiFi throughput and BLE Audio/Connection stability is challenging. We must prioritize Audio (I2S DMA) > BLE > WiFi.

## Development Environment
-   **Platform:** PlatformIO (VS Code).
-   **Framework:** Arduino (with ESP-IDF primitives where needed).
-   **Language:** C++ (Firmware), HTML/JS/React (Frontend).

## Key Libraries
-   **Core:** `ArduinoJson` (Config), `LittleFS`.
-   **Connectivity:**
    -   `ESPAsyncWebServer` (Web UI).
    -   `NimBLE-Arduino` (Lightweight BLE stack, saves ~30KB RAM vs Bluedroid).
-   **Display:** `u8g2` (OLED).
-   **Audio:** `ESP32-audioI2S` (Audio playback).
-   **Input:** `OneButton`.

## Project Structure
-   `firmware/`: PlatformIO project.
    -   `src/`: C++ Source.
    -   `data/`: Default filesystem image.
-   `frontend/`: React/Vite project for the Web UI.
