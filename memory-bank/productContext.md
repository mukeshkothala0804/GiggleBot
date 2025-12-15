# Product Context

## Purpose
GiggleBot is an "emotion-aware AI companion" in a spherical body. It serves as a desktop pet that reacts to the user's presence and touch.

## Dual User Experience

### 1. The End User (Interaction)
The user interacts with the bot physically. The bot is not a passive object; it has a "soul" defined by its selected personality.

### 2. The Creator/Owner (Configuration)
The platform empowers users (and the internal frontend team) to create and modify personalities without coding via a **Web-based Studio** hosted on the bot itself.

## Event Catalog
The system must handle a comprehensive set of events. These are the "Triggers" for the Emotion Engine.

### Physical Input Events (User Actions)
*Parsed from `giggle_bot_actions.xlsx`*
1.  **Touch (General):** Simple contact.
2.  **Tap:** Quick single finger tap.
3.  **Double Tap:** Two quick taps.
4.  **Triple Tap:** Three quick taps.
5.  **Long Touch:** Holding finger for >1s.
6.  **Tap + Hold:** Tap once, then immediately hold.
7.  **Two-Finger Tap:** Tapping with two fingers simultaneously.
8.  **Side Tap:** Tapping the side casing.
9.  **Top Tap:** Tapping the very top.
10. **Swipe Left:** Sliding finger Left.
11. **Swipe Right:** Sliding finger Right.
12. **Swipe Up:** Sliding finger Up.
13. **Swipe Down:** Sliding finger Down.
14. **Rub / Stroke:** Gentle continuous motion.
15. **Tickle:** Rapid, light, randomized taps.
16. **Palm Cover:** Covering the entire face/body.

### Sensor/Motion Events
17. **Shake:** Vigorous back-and-forth motion.
18. **Tilt:** Leaning beyond a threshold angle.
19. **Freefall:** Detected drop (requires safety response).
20. **Roll:** Continuous rotation on a surface.

### System Events (Internal State)
21. **Boot Complete:** Firmware initialized.
22. **Battery Low:** < 20% charge.
23. **Battery Critical:** < 5% charge (Trigger Shutdown).
24. **Charging Start:** USB/Wireless power connected.
25. **Charging Stop:** Power disconnected.
26. **WiFi Connected:** Successfully joined network.
27. **WiFi Disconnected:** Connection lost.
28. **Config Updated:** New personality loaded via Web UI.
29. **Error:** Hardware failure (e.g., SD Card missing).

## Personality Matrix
The initial 9 personalities (Astra, Zenzo, Nix, Melo, Gigi, Bluvi, Sparx, Nova, Bobo) will be implemented as **Configuration Packs** mapped to these events.
