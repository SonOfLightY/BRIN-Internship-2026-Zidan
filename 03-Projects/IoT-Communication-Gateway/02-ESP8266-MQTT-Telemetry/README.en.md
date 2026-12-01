# ESP8266 MQTT Telemetry Integration

[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Device:** Wemos D1 Mini (ESP8266)  
**Firmware:** v0.6.0  
**Development date:** November 30, 2026  
**Status:** Previously tested local dummy-telemetry prototype; this GitHub preparation copy has not been rebuilt.

## Overview

This firmware replaces the Python Dummy Publisher with a **Wemos D1 Mini ESP8266** publishing **simulated sensor data**, not physical sensor measurements, over Wi-Fi and MQTT QoS 1. Mosquitto receives the messages; a Python backend processes them, stores them in PostgreSQL, and Grafana visualizes the results. The backend stays in a separate project so its source code is not duplicated.

```mermaid
flowchart LR
  ESP[Wemos D1 Mini ESP8266] -->|Wi-Fi / MQTT QoS 1| MQTT[Mosquitto MQTT Broker]
  MQTT --> PY[Python Backend Subscriber]
  PY --> PG[(PostgreSQL)]
  PG --> GF[Grafana]
```

[Existing backend documentation](../../Fixed-Station-Gateway-Backend/README.en.md).

## Firmware v0.6.0 features

- Wi-Fi and MQTT connectivity and reconnection, using credentials from a private `include/secrets.h` header.
- NTP time synchronization and ISO 8601 timestamps with the `+07:00` offset.
- Dummy JSON telemetry with `station_id`, `message_id`, `sequence_number`, a 30-second time window, and two simulated sensor values.
- MQTT 3.1.1 QoS 1 `PUBACK` monitoring, manual mode, 10-second Fast Test mode, and 3,600-second Hourly mode.
- LittleFS sequence persistence with temporary-file writing, verification, and recovery from valid state.
- 115200-baud Serial Monitor command interface.

**Important:** The 30-second window is message metadata; the firmware does **not** measure or average physical sensors over 30 seconds. `PUBACK` confirms MQTT broker acknowledgement, not PostgreSQL storage. The client uses `setCleanSession(true)` and does not implement a durable offline queue. Sequence numbers can be reserved before publication succeeds.

## Project files

```text
02-ESP8266-MQTT-Telemetry/
├── README.md
├── README.en.md
├── platformio.ini
├── .gitignore
├── src/
│   └── main.cpp
├── include/
│   └── secrets.example.h
└── docs/
    ├── testing.md
    └── testing.en.md
```

Private `include/secrets.h`, `.pio/`, build files, and real Wi-Fi/MQTT credentials are excluded.

## Setup and run

1. Open this folder with PlatformIO in VS Code and select the `d1_mini` environment.
2. Copy `include/secrets.example.h` to a private local `include/secrets.h`, then fill in your Wi-Fi and MQTT credentials. **Never commit `secrets.h`.**
3. In `src/main.cpp`, replace `BROKER_HOST = "192.0.2.1"` with your actual MQTT broker address. `192.0.2.1` is a **documentation-only** address, not a reachable default. The original local development IP has been removed from this publication copy.
4. Update `upload_port` and `monitor_port` in `platformio.ini` if your USB-serial device is not `COM7`.
5. Ensure the broker accepts the configured MQTT account on port 1883 and grants the required topic permissions.
6. Build and upload with PlatformIO and open the Serial Monitor at **115200 baud**.

```powershell
pio run
pio run -t upload
pio device monitor -b 115200
```

These commands were not rerun as part of preparing this archive. The example configuration needs local adjustments before it can connect.

### Serial commands

| Command | Action |
|---|---|
| `p` | Publish one dummy message |
| `1` | Manual mode |
| `2` | Fast Test mode (10 seconds) |
| `3` | Hourly mode (3,600 seconds) |
| `s` | Print system status |
| `h` | Show command menu |

## Test configuration

| Setting | Firmware value |
|---|---|
| Station ID | `FS-ESP8266-01` |
| Client ID | `FS-ESP8266-PUB-01` |
| MQTT topic | `fixed-station/FS-ESP8266-01/telemetry` |
| MQTT QoS | 1 |
| Payload data type | `dummy` |
| `INITIAL_SEQUENCE` | `7` — checkpoint-specific, **not a universal starting value** |
| MQTT dependency | `bertmelis/espMqttClient@1.7.3` |
| JSON dependency | `bblanchon/ArduinoJson@7.4.3` |

## Previously reported results

The November 30, 2026 test notes reported:

| Metric | Reported result |
|---|---:|
| ESP8266 sequence range | 1–22 |
| ESP8266 messages stored | 22 |
| Sensor readings stored | 44 |
| Missing sequences | 0 |
| Duplicate sequences | 0 |

Wi-Fi, TCP, NTP, MQTT, `PUBACK`, USB power cycle, reconnection, PostgreSQL integration, and Grafana visualization were previously tested during development. These numbers come from **earlier checkpoint notes**, not a rerun against this publication copy. Hourly mode is implemented but **a complete 3,600-second cycle has not been verified**. `INITIAL_SEQUENCE=7` in v0.6.0 does not imply that all sequences 1–22 were generated in one startup of this build.

See [Testing & Limitations](docs/testing.en.md) for details.

## Limitations and safety

- Physical sensors, SIM800L, and cellular communication are not integrated into this firmware.
- The connection uses plain MQTT TCP; TLS is not implemented.
- The GitHub copy has a sanitized broker address; configure a real address privately before uploading firmware.
- Wi-Fi/MQTT recovery does not guarantee exactly-once or database-confirmed delivery.
- Production testing, long-term reliability testing, and a full Hourly cycle have not been demonstrated.

## Ownership and Publication Notice

This repository is a personal learning and development portfolio created during my internship at BRIN, not an official institutional repository. Published documentation is limited to personal materials.
