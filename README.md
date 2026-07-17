# Garage Door Status Monitor (ESP8266 Companion Device)

A small ESP8266-based wall-mounted status panel and remote toggle for the [ESP32 Smart Garage Door Controller](https://github.com/adilsondias-engineer/ESP32-Smart-Garage-Door_Controller) — polls the main controller's REST API and displays door status via two LEDs, with a physical button to trigger open/close.

## Overview

This device doesn't control the garage door directly — it's a lightweight client that talks to the main garage door controller over HTTP. It polls `/status` for the current door state, drives two LEDs to show open/closed at a glance, and lets a single physical button toggle the door (open if closed, close if open) via a GET request to the controller's `/openDoor` or `/closeDoor` endpoints.

Runs on a custom PCB, wall-mounted in the kitchen.

## Features

- **Status polling** — periodically GETs `/status` from the main controller and parses the `DoorStatus` field
- **Dual LED indicator** — one LED for OPEN/OPENING, one for CLOSED (mutually exclusive)
- **Physical toggle button** — debounced input; on press, calls `/closeDoor` if currently OPEN or `/openDoor` if currently CLOSED
- **Light sleep power management** — disconnects WiFi and enters ESP8266 light sleep between polls to reduce power draw, waking on its own timer to reconnect and poll again

## Hardware

| Function | GPIO |
|---|---|
| Open/Close toggle button | 14 |
| Open status LED | 13 |
| Closed status LED | 15 |

Custom PCB (EasyEDA), wall-mounted.

## How It Works

```
loop()
 ├── read toggle button (debounced)
 │     └── on press: GET /openDoor or /closeDoor (based on last known status)
 ├── GET /status → parse JSON "DoorStatus"
 │     ├── OPEN/OPENING  → Open LED on,  Closed LED off
 │     └── otherwise     → Closed LED on, Open LED off
 └── light_sleep() → WiFi disconnect, ESP8266 light sleep, wake, reconnect, repeat
```

## Configuration

Set your WiFi credentials and controller address before flashing:

```cpp
const char* ssid = "<YOUR_WIFI>";
const char* password = "<YOUR_WIFI_PASSWORD>";
String serverName = "http://garagedooropener/status";
```

## Companion Project

This device is the monitoring/control front-end for the [ESP32 Smart Garage Door Controller](https://github.com/adilsondias-engineer/ESP32-Smart-Garage-Door_Controller), which handles the actual relay-based door triggering and reed-switch position sensing. See that repo for the controller side of the system, including why MQTT/OTA are intentionally disabled there.

## Status

In continuous personal use, wall-mounted in the kitchen.

## License

CC0-1.0 (public domain).
