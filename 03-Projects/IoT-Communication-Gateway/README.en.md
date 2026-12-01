# IoT Communication Gateway — Dummy Data Prototype

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Development period:** November–December 1, 2026  
**Scope:** Personal development portfolio during a BRIN internship (PRE / OREI, KST Serpong).  
**Status:** Dummy-data telemetry prototype, not a production Fixed Station implementation.

## Overview

This project documents three stages of IoT telemetry communication and monitoring development. The first stage used a laptop as both a **dummy publisher** and a local server. The second replaced the Python publisher with a **Wemos D1 Mini ESP8266** sending simulated sensor values over Wi-Fi. The third tested access to laptop-hosted Mosquitto through a **Pinggy reverse TCP tunnel**, with a PowerShell publisher and dummy data.

The stages share the Python ingestion backend, PostgreSQL, and Grafana. Backend source code remains in the existing [Fixed Station Gateway Backend](../Fixed-Station-Gateway-Backend/README.en.md) project and is not duplicated in each stage.

## Development stages

| Stage | Date | Summary | Documentation |
|---|---|---|---|
| 01 — IoT Backend Development (Dummy Data) | By Nov 26, 2026 | Python dummy publisher → Mosquitto → Python subscriber → PostgreSQL → Grafana | [Stage 01](01-IoT-Backend-Development/README.en.md) |
| 02 — ESP8266 MQTT Telemetry Integration | Nov 30, 2026 | Wemos D1 Mini, Wi-Fi, NTP, MQTT QoS 1, LittleFS; simulated sensor values | [Stage 02](02-ESP8266-MQTT-Telemetry/README.en.md) |
| 03 — Remote MQTT Server Development (Dummy Data) | Dec 1, 2026 | Mosquitto Windows Service, authenticated listener, Pinggy tunnel, PowerShell dummy publisher | [Stage 03](03-Remote-MQTT-Server/README.en.md) |

## Overall architecture

```mermaid
flowchart LR
    A[Python Dummy Publisher] --> M[Local Mosquitto MQTT Broker]
    E[Wemos D1 Mini ESP8266<br/>Simulated readings] -->|Wi-Fi / MQTT QoS 1| M
    R[PowerShell Dummy Publisher] -->|Internet / MQTT TCP| T[Pinggy Reverse TCP Tunnel]
    T -->|Forward to authenticated listener| M
    M --> S[Python Backend Subscriber]
    S -->|Validated writes| P[(PostgreSQL)]
    P -->|Read-only queries| G[Grafana Dashboard]
```

This diagram combines **three separate test configurations**, not evidence that all publishers ran concurrently. The Pinggy endpoint was temporary and manually managed. MQTT traffic from the publisher to the public tunnel endpoint did not use TLS.

## Technology stack

Python 3, Paho MQTT, Eclipse Mosquitto, MQTT v3.1.1 QoS 1, PostgreSQL, Grafana, PowerShell, and Windows; Wemos D1 Mini ESP8266 with PlatformIO, Arduino Framework, `espMqttClient`, ArduinoJson, and LittleFS; OpenSSH and Pinggy for remote connectivity testing.

## Previously reported results

| Checkpoint | Total telemetry messages in database | Total sensor readings | Stations |
|---|---:|---:|---:|
| Local backend (by Nov 26, 2026) | 21 | 42 | 3 |
| After ESP8266 integration (Nov 30, 2026) | 43 | 86 | 4 |
| After remote test (Dec 1, 2026) | 50 | 100 | 5 |

For the ESP8266 stage, **22 messages** and **44 sensor readings** were reported for `FS-ESP8266-01`, with **0 missing and 0 duplicate sequences** in the final check. The remote stage added **7 unique messages** and **14 sensor readings** for `FS-SIM800L-01`, with **0 missing and 0 duplicate database sequences**. The remote station ID was used for simulated messages; it **does not establish physical SIM800L modem testing**.

These are records from previous testing checkpoints, **not tests rerun on the GitHub package**. See each stage for evidence and limitations.

## Repository structure

```text
03-Projects/
├── Fixed-Station-Gateway-Backend/         # Existing backend source
└── IoT-Communication-Gateway/
    ├── README.md
    ├── README.en.md
    ├── 01-IoT-Backend-Development/       # Summary + links; no duplicate source
    ├── 02-ESP8266-MQTT-Telemetry/        # ESP8266 firmware and testing notes
    └── 03-Remote-MQTT-Server/            # Tunnel documentation and config examples
```

## Status and limitations

- The local dummy-data backend was implemented and previously tested, but its archive does not include a reviewed SQL schema/migration for initializing an empty database.
- ESP8266 firmware v0.6.0 was previously tested on a Wemos D1 Mini; the **sanitized GitHub copy has not been rebuilt or retested**. A complete hourly interval was not tested.
- Remote MQTT publishing was previously tested using **PowerShell** and Pinggy. The latest configuration audit confirmed listener directives, but did not independently verify the active authentication/ACL implementation. Public configuration examples are newly prepared, not deployed or retested.
- MQTT `PUBACK` confirms broker acceptance, not successful PostgreSQL storage.
- **Not demonstrated:** physical sensors, SIM800L cellular modem integration, an integrated ESP32 gateway, MQTT TLS for the public endpoint, a persistent offline queue, automatic tunnel recovery, or deployment on an official BRIN server.

## Navigation

- [01 — Backend Development](01-IoT-Backend-Development/README.en.md)
- [02 — ESP8266 MQTT Telemetry](02-ESP8266-MQTT-Telemetry/README.en.md)
- [03 — Remote MQTT Server](03-Remote-MQTT-Server/README.en.md)
- [Backend source and detailed documentation](../Fixed-Station-Gateway-Backend/README.en.md)
- [Back to Engineering Projects](../README.en.md)

## Ownership and Publication Notice

This repository is a personal learning and development portfolio created during my internship at BRIN, not an official institutional repository. Published documentation is limited to personal materials.
