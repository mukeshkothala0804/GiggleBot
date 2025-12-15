# Project Brief: GiggleBot Firmware

## Overview
GiggleBot is a circular desktop robot companion with a single, highly configurable firmware. The system allows users (or developers) to define personalities, emotions, and interactions dynamically via a WiFi-based Web Interface, eliminating the need for hardcoded firmware for each bot variant.

## Core Requirements
- **Hardware Platform:**
  - **Primary Target:** ESP32-S3 (Preferred for RAM/PSRAM and Native USB).
  - **Secondary:** ESP32-C3 (Requires strict memory management).
  - **Peripherals:** 1.3" OLED (SSD1106), I2S Audio (MAX98357A), Capacitive Touch, IMU.

- **Software Architecture:**
  - **Dynamic Engine:** Firmware acts as an engine that plays assets based on a JSON configuration file.
  - **Web Configuration Portal:** Hosted on the ESP32, allowing users to:
    -   Upload Asset Files (Animations, Sounds).
    -   Map Inputs (Tap, Shake) to Outputs (Visual + Audio).
    -   Configure Personality Settings.
  - **Asset Management:** Support for dynamic loading of assets from the internal file system (LittleFS).

## Personalities (The Content)
The firmware supports unlimited personalities. The initial 9 profiles (Astra, Zenzo, etc.) will be created as *Configuration Packs* (JSON + Assets) rather than unique codebases.

## Project Goals
1.  **Single Firmware:** Build one robust binary that runs any personality.
2.  **No-Code Configuration:** Enable the Frontend Team to create new emotions without C++ knowledge.
3.  **Phased Implementation:** Execute in 5 distinct phases to manage complexity (Skeleton -> Engine -> Interface -> Pipeline -> Content).
