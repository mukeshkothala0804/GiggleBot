# System Patterns

## Architecture
The firmware is designed as a **Data-Driven Engine**. It separates the "Code" (Firmware) from the "Content" (Assets & Logic).

### High-Level Components
1.  **HAL (Hardware Abstraction Layer):**
    -   `DisplayDriver`: Renders raw bitmaps/buffers to the OLED (SSD1106).
    -   `AudioDriver`: Streams raw PCM/WAV data to I2S (MAX98357A).
    -   `InputDriver`: Normalizes Touch/IMU signals into standard `BotEvents`.
    -   `PowerManager`: Handles Battery monitoring and Deep Sleep states.
    -   `FileSystem`: Wrapper around LittleFS for file access.

2.  **Core Engine:**
    -   `ConfigManager`: Loads and parses `personality.json`.
    -   `AssetLoader`: Efficiently streams assets from Flash to RAM.
    -   `EmotionEngine`: The central "Brain" State Machine.
    -   `EventBus`: Publish/Subscribe mechanism for system-wide events.

3.  **Connectivity & Tooling:**
    -   `RadioManager`: Handles WiFi/BLE Coexistence and arbitration.
    -   `WebManager`: Runs the AsyncWebServer for the Studio UI.
    -   `BLEManager`: Runs the NimBLE GATT Server (Command/Control).
    -   `UpdateManager`: OTA Firmware updates.

## System State Machine
The bot operates in one of these primary states:
1.  **BOOT:** Initializing hardware.
2.  **IDLE:** Waiting for input. Plays "Breathing" or "Blinking" animations (defined in Config).
3.  **INTERACTION:** Active response to an event (e.g., Playing "Giggle"). Blocks other inputs until complete (unless interrupted by high-priority event).
4.  **SLEEP:** Screen off, Sensors low-power. Wakes on Touch/Motion.
5.  **CONFIG_MODE:** Web Portal is active. Performance may degrade; main loop prioritizes WiFi.
6.  **ERROR:** Critical failure (e.g., Low Battery). Shows static error icon.

## Event Bus Architecture
All components publish to a central `EventBus`.
-   `InputDriver` -> Publishes `EVENT_TAP`
-   `BLEManager` -> Publishes `EVENT_BLE_CONNECTED`
-   `EmotionEngine` -> Subscribes to *ALL*.
    -   On `EVENT_TAP`: Look up response -> Play "Happy".
    -   On `EVENT_BATTERY_LOW`: Override -> Play "Tired".

## Data Schema (personality.json)
```json
{
  "meta": {
    "name": "Gigi",
    "version": "1.0"
  },
  "idle": {
    "animation": "blink_loop.bin",
    "interval_ms": 5000
  },
  "events": {
    "TAP": {
      "visual": "anim_smile.bin",
      "audio": "snd_giggle.wav",
      "haptic": "pulse_short",
      "priority": 1
    },
    "BATTERY_LOW": {
      "visual": "anim_sad.bin",
      "audio": "snd_low_batt.wav",
      "priority": 10
    }
  }
}
```

## Memory Management Strategy
(Crucial for ESP32)
-   **Assets:** Never load full animations to RAM. Stream frame-by-frame from Flash.
-   **Audio:** Stream via 4KB buffers.
-   **JSON:** Use streaming parser or keep config small.
