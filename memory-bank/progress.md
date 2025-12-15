# Progress

## Phase 1: The Skeleton (HAL & Core Loop)
*Goal: A "dumb" bot that proves the hardware works.*
- [ ] **Task 1.1:** Initialize PlatformIO Project (ESP32-S3/C3).
    - *Validation:* Project compiles. `partitions.csv` allocates 6MB for LittleFS.
- [ ] **Task 1.2:** Implement `FileSystem` & LittleFS.
    - *Validation:* Can write a file `test.txt` and read it back on boot.
- [ ] **Task 1.3:** Implement `DisplayDriver` (SSD1106).
    - *Validation:* OLED shows "GiggleBot Splash" for 3s.
- [ ] **Task 1.4:** Implement `AudioDriver` (I2S).
    - *Validation:* Plays a hardcoded 1kHz sine wave test tone.
- [ ] **Task 1.5:** Implement `InputDriver` (Basic).
    - *Validation:* Serial Monitor prints "TAP DETECTED" when GPIO is touched.

## Phase 2: The Engine (Data-Driven Logic)
*Goal: A bot that acts based on a Config File.*
- [ ] **Task 2.1:** Implement `ConfigManager` (ArduinoJson).
    - *Validation:* Reads `config.json` and parses "Gigi" name.
- [ ] **Task 2.2:** Implement `AssetLoader` (Streaming).
    - *Validation:* Can read a `.bin` image file from LittleFS and push it to DisplayDriver buffer.
- [ ] **Task 2.3:** Build `EventBus` & `EmotionEngine` State Machine.
    - *Validation:* `EVENT_TAP` triggers the Engine to switch state to `INTERACTION`.
- [ ] **Task 2.4:** Connect Engine to Drivers.
    - *Validation:* Modifying `config.json` changes the response to a Tap without recompiling.

## Phase 3: Connectivity & Interface (WiFi + BLE)
*Goal: User-friendly configuration via Web/BLE.*
- [ ] **Task 3.1:** Implement `RadioManager` (Coexistence).
    - *Validation:* Can maintain a BLE Connection while scanning WiFi.
- [ ] **Task 3.2:** Implement `BLEManager` (NimBLE).
    - *Validation:* Can connect via nRF Connect App and read "Battery Level".
- [ ] **Task 3.3:** Setup `WebManager` (AsyncWebServer).
    - *Validation:* Can access `http://gigglebot.local` from a browser.
- [ ] **Task 3.4:** Build Config API (`/api/config`) & File Manager.
    - *Validation:* POST request updates the active personality.

## Phase 4: Optimization & Refinement
- [ ] **Task 4.1:** Asset Converter Tool (Web-side).
    - *Validation:* UI converts uploaded PNG -> Raw Binary automatically.
- [ ] **Task 4.2:** Deep Sleep & Power Management.
    - *Validation:* Current drops to <100uA in Sleep. Wakes on Touch.

## Phase 5: Personality Content Integration
*Goal: The 9 Bots.*
- [ ] **Task 5.1:** Create "Astra" Config Pack (JSON + Assets).
- [ ] **Task 5.2:** Create "Zenzo" Config Pack.
- [ ] **Task 5.3:** Create "Nix" Config Pack.
- [ ] **Task 5.4:** Create "Melo" Config Pack.
- [ ] **Task 5.5:** Create "Gigi" Config Pack.
- [ ] **Task 5.6:** Create "Bluvi" Config Pack.
- [ ] **Task 5.7:** Create "Sparx" Config Pack.
- [ ] **Task 5.8:** Create "Nova" Config Pack.
- [ ] **Task 5.9:** Create "Bobo" Config Pack.
