# GiggleBot
A Companion and Innovative AI Response driven Bot for your Desk

## Documentation
Full project documentation and requirements are maintained in the [Memory Bank](memory-bank/).

- [Project Brief](memory-bank/projectbrief.md)
- [Product Context](memory-bank/productContext.md)
- [System Patterns](memory-bank/systemPatterns.md)
- [Tech Context](memory-bank/techContext.md)
- [Active Context](memory-bank/activeContext.md)
- [Progress](memory-bank/progress.md)

## Getting Started

### Prerequisites
- **VS Code** with **PlatformIO** extension.
- **Git**.

### Building & Flashing
1.  Open the project in VS Code.
2.  Select your environment (e.g., `esp32-s3-devkitc-1` or `esp32-c3-devkitm-1`).
3.  Click the **PlatformIO: Build** checkmark.
4.  Connect your device via USB.
5.  Click **PlatformIO: Upload** arrow.
6.  To upload filesystem (assets/config):
    -   Click **PlatformIO: Icon** (Alien) -> **Project Tasks** -> **[Environment]** -> **Platform** -> **Upload Filesystem Image**.

### Connectivity & Testing (Phase 3)
The device now supports WiFi and BLE.

**WiFi Access Point:**
-   **SSID:** `GiggleBot-Setup`
-   **Password:** (None)
-   **IP Address:** `192.168.4.1`
-   **Web Interface:** Connect to the AP, then navigate to `http://192.168.4.1` in your browser. You should see a status page.
-   **API:**
    -   `GET /api/status`: Returns device health JSON.
    -   `POST /api/config`: Uploads `personality.json`.

**BLE Service:**
-   **Device Name:** `GiggleBot`
-   **Service UUID:** `6947474C-4542-4F54-0001-000000000001`
-   **Command Char (Write):** `...0002...` - Write strings (e.g., "TAP", "SHAKE") to trigger events.
-   **Status Char (Notify):** `...0003...` - Receive updates.
