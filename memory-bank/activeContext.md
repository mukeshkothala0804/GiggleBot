# Active Context

## Current Status
-   **Architectural Pivot:** Transitioned from static firmware to a **Dynamic Configuration Engine**.
-   **Phase:** Planning Complete. Ready to start **Phase 1: The Skeleton**.

## Recent Decisions
-   **Single Firmware Strategy:** The firmware will not contain personality logic. It will be a generic engine driven by `personality.json`.
-   **Web Interface:** Configuration will be handled via a WiFi-hosted Web UI (ESPAsyncWebServer).
-   **Hardware:** Targeting ESP32-S3 for optimal performance (RAM/Flash), but maintaining compatibility logic for C3 where possible.

## Next Steps (Phase 1)
1.  Initialize PlatformIO project.
2.  Setup LittleFS (File System).
3.  Implement basic HAL (Display, Audio, Input).
4.  Verify drivers with a static test.
