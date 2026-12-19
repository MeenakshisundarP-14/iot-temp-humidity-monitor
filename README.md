# Project 01: IoT Temperature & Humidity Monitor

## Objective
Build a cloud-connected sensor node that reads ambient temperature and humidity and uploads the readings to ThingSpeak every 15 seconds for live cloud graphing.

## Live Simulation
- **Wokwi Simulation:** [Open Live Simulation](https://wokwi.com/projects/483836300301265921)
-

## Platform & Components
> **Simulation Note:** The GlowLogics handbook targets an **ESP8266 NodeMCU + DHT11/DHT22**. For Wokwi browser simulation, this build uses an **ESP32 DevKit C V4** with built-in virtual Wi-Fi (`Wokwi-GUEST`) and a **DHT22** sensor.

| Component | Qty | Purpose |
| :--- | :---: | :--- |
| ESP32 DevKit C V4 | 1 | Wi-Fi microcontroller |
| DHT22 Sensor | 1 | Digital temperature and humidity sensor |
| Jumper Wires | 3 | Connections (`VCC`, `GND`, `SDA`) |

## Wiring
| DHT22 Pin | ESP32 Pin |
| :--- | :--- |
| `VCC` | `3V3` |
| `GND` | `GND` |
| `SDA` | `GPIO15` |

## Software & Libraries
- `DHT sensor library` (Adafruit)
- `Adafruit Unified Sensor`
- `ThingSpeak`
- ThingSpeak channel with **Field 1** (`Temperature (C)`) and **Field 2** (`Humidity (%)`)

## How to Run
1. Open the Wokwi simulation link above (or import `sketch.ino`, `diagram.json`, and `libraries.txt` into Wokwi).
2. Create a free ThingSpeak channel with Field 1 = Temperature (C) and Field 2 = Humidity (%).
3. Replace `channelID` and `apiKey` in `sketch.ino` with your own Channel ID and Write API Key:
   ```cpp
   unsigned long channelID = YOUR_CHANNEL_ID;
   const char* apiKey = "YOUR_THINGSPEAK_WRITE_API_KEY";
