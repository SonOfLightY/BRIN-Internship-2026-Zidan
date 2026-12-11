# IoT Communication Gateway — Dummy Data Prototype

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Development period:** November–December 1, 2026  
**Scope:** Personal development portfolio during a BRIN internship (PRE / OREI, KST Serpong).  
**Status:** Dummy-data telemetry prototype, not a production Fixed Station implementation.

## Overview

This project documents four stages of IoT telemetry communication and monitoring development. The first stage used a laptop as both a **dummy publisher** and a local server. The second replaced the Python publisher with a **Wemos D1 Mini ESP8266** sending simulated sensor values over Wi-Fi. The third tested access to laptop-hosted Mosquitto through a **Pinggy reverse TCP tunnel**, with a PowerShell publisher and dummy data. The fourth, on the afternoon of December 1, 2026, tested **dummy telemetry transmitted by a teammate’s physical SIM800L modem over a cellular network** to the same backend.

All four stages share the Python ingestion backend, PostgreSQL, and Grafana. Backend source code remains in the existing [Fixed Station Gateway Backend](../Fixed-Station-Gateway-Backend/README.en.md) project and is not duplicated in each stage.

## Development stages

| Stage | Date | Summary | Documentation |
|---|---|---|---|
| 01 — IoT Backend Development (Dummy Data) | By Nov 26, 2026 | Python dummy publisher → Mosquitto → Python subscriber → PostgreSQL → Grafana | [Stage 01](01-IoT-Backend-Development/README.en.md) |
| 02 — ESP8266 MQTT Telemetry Integration | Nov 30, 2026 | Wemos D1 Mini, Wi-Fi, NTP, MQTT QoS 1, LittleFS; simulated sensor values | [Stage 02](02-ESP8266-MQTT-Telemetry/README.en.md) |
| 03 — Remote MQTT Server Development (Dummy Data) | Dec 1, 2026 (morning) | Mosquitto Windows Service, authenticated listener, Pinggy tunnel, PowerShell dummy publisher | [Stage 03](03-Remote-MQTT-Server/README.en.md) |
| 04 — SIM800L Cellular MQTT Integration (Dummy Data) | Dec 1, 2026 (afternoon) | Teammate’s physical SIM800L modem sent dummy telemetry over a cellular network to the same backend | [Stage 04](README.en.md#sim800l-cellular-mqtt) |

## Overall architecture

```mermaid
flowchart LR
    A[Python Dummy Publisher] --> M[Local Mosquitto MQTT Broker]
    E[Wemos D1 Mini ESP8266<br/>Simulated readings] -->|Wi-Fi / MQTT QoS 1| M
    R[PowerShell Dummy Publisher] -->|Internet / MQTT TCP| T[Pinggy Reverse TCP Tunnel]
    L[Physical SIM800L / Dummy telemetry] -->|GPRS / Internet / MQTT QoS 1| T
    T -->|Forward to authenticated listener| M
    M --> S[Python Backend Subscriber]
    S -->|Validated writes| P[(PostgreSQL)]
    P -->|Read-only queries| G[Grafana Dashboard]
```

This diagram combines **four distinct test configurations**, not evidence that every publisher ran simultaneously. In the remote tests, the tunnel forwarded traffic to the authenticated Mosquitto listener at `127.0.0.1:1884`, while the Python subscriber used the local `127.0.0.1:1883` listener. The Pinggy endpoint was dynamic and manually managed. MQTT traffic to the public endpoint did not have end-to-end TLS.

## Technology stack

Python 3, Paho MQTT, Eclipse Mosquitto, MQTT v3.1.1 QoS 1, PostgreSQL, Grafana, PowerShell, and Windows; Wemos D1 Mini ESP8266 with PlatformIO, Arduino Framework, `espMqttClient`, ArduinoJson, and LittleFS; OpenSSH and Pinggy for remote connectivity testing.

## Previously reported results

| Checkpoint | Total telemetry messages in database | Total sensor readings | Stations |
|---|---:|---:|---:|
| Local backend (by Nov 26, 2026) | 21 | 42 | 3 |
| After ESP8266 integration (Nov 30, 2026) | 43 | 86 | 4 |
| After PowerShell remote test (Dec 1, 2026, morning) | 50 | 100 | 5 |
| After physical SIM800L test (Dec 1, 2026, afternoon) | 69 | 138 | 5 |

The ESP8266 stage reported **22 messages** and **44 sensor readings** for `FS-ESP8266-01`, with **0 missing and 0 duplicate sequences** at its checkpoint. The **morning PowerShell remote test** added **7 unique messages** and **14 sensor readings** for `FS-SIM800L-01` (a simulated station identity, **without a physical modem**). The **afternoon physical SIM800L test** added **19 messages** and **38 readings** under the same station ID. The sessions are distinguished by `message_id` format, not `station_id` alone.

These figures are from historical testing checkpoints, **not tests rerun on the GitHub package**. The database backup/restore for **50/100/5** preceded the physical SIM800L session; a final backup after **69/138/5** has not been confirmed. See each stage for evidence and limitations.

<a id="sim800l-cellular-mqtt"></a>
## Stage 04 — SIM800L Cellular MQTT Integration (Dummy Data)

**Test date:** December 1, 2026 (afternoon). The physical SIM800L modem was **a teammate's device**; its firmware and wiring are not published in this repository. Sensor values remained **simulated dummy data**, not actual sensor measurements.

**Reported path:** SIM800L → GPRS/Internet → Pinggy reverse TCP tunnel → Mosquitto (authenticated `1884` listener) → Python subscriber (local `1883` listener) → PostgreSQL → Grafana. MQTT v3.1.1, QoS 1, topic `fixed-station/FS-SIM800L-01/telemetry`, `schema_version = 1.0`, `data_type = dummy`, `position = null`, and two simulated sensors per message.

| Physical SIM800L session metric | Result |
|---|---:|
| Received / Valid / Invalid | 27 / 21 / 6 |
| Stored / Sensor readings | 19 / 38 |
| Duplicates / Conflicts | 0 / 2 |
| Database errors / Processing errors | 0 / 0 |
| Stored sequences | 1–19 (19 unique) |
| Missing / duplicate sequences in physical subset | 0 / 0 |

Two conflicts involved `FS-SIM800L-01-000001` and `FS-SIM800L-01-000002`: existing message IDs were reused with different content and the backend rejected the conflicting writes. The root cause of ID reuse in the modem firmware has not been established. Some early test messages were not valid JSON; **19 stored messages do not imply 100% delivery success**. The physical subset is distinguished from the morning PowerShell messages by the `message_id` pattern `^FS-SIM800L-01-[0-9]{6}$`.

The session's Grafana screenshot showed latest sequence **19**, dummy sensor readings of **15.25%** and **80.50 °C**, and **26 total station messages** (7 morning PowerShell + 19 physical SIM800L). The sequence-19 delivery delay was **250.776 seconds**, while backend processing after receipt took approximately **74 ms**. Delivery delay means `received_at - window_end` and is **not a pure cellular network latency measurement**; the modem timestamp source was not confirmed.

**Validation boundary:** the historical test demonstrates communication from the teammate's physical modem through the backend to the database and Grafana under the tested conditions. It does **not** validate the self-designed [SIM800L Gateway Carrier Board V0.2](../SIM800L-Gateway-Carrier-Board/README.en.md), a final ESP32-S3 controller, physical sensors, end-to-end TLS, a persistent offline queue, or long-term reliability. MQTT `PUBACK` is not an application-level acknowledgement after PostgreSQL commit.

**Supporting reference:** *Technical Notes — IoT Communication Gateway: ESP8266 & Cellular MQTT Integration (Dummy Data)* (revised), **Chapter 3: SIM800L Cellular MQTT Integration**. The full document is not included in this repository.

## Repository structure

```text
03-Projects/
├── Fixed-Station-Gateway-Backend/         # Existing backend source
└── IoT-Communication-Gateway/
    ├── README.md
    ├── README.en.md
    ├── 01-IoT-Backend-Development/       # Summary + links; no duplicate source
    ├── 02-ESP8266-MQTT-Telemetry/        # ESP8266 firmware and testing notes
    └── 03-Remote-MQTT-Server/            # Morning PowerShell session; stage 04 is in this README
```

## Status and limitations

- The local dummy-data backend was implemented and previously tested, but its archive does not include a reviewed SQL schema/migration for initializing an empty database.
- ESP8266 firmware v0.6.0 was previously tested on a Wemos D1 Mini; the **sanitized GitHub copy has not been rebuilt or retested**. A complete hourly interval was not tested.
- Remote MQTT publishing was previously tested using **PowerShell** and Pinggy. The latest configuration audit confirmed listener directives, but did not independently verify the active authentication/ACL implementation. Public configuration examples are newly prepared, not deployed or retested.
- MQTT `PUBACK` confirms broker acceptance, not successful PostgreSQL storage.
- A separate Stage 04 test **reported physical SIM800L communication over a cellular network** using a teammate’s modem and dummy data; this does not validate the V0.2 carrier PCB or the teammate’s modem firmware.
- **Not demonstrated:** physical sensors, an integrated ESP32 gateway, MQTT TLS for the public endpoint, a persistent offline queue, automatic tunnel recovery, or deployment on an official BRIN server.

## Navigation

- [01 — Backend Development](01-IoT-Backend-Development/README.en.md)
- [02 — ESP8266 MQTT Telemetry](02-ESP8266-MQTT-Telemetry/README.en.md)
- [03 — Remote MQTT Server (PowerShell, morning)](03-Remote-MQTT-Server/README.en.md)
- [04 — SIM800L Cellular MQTT (physical modem, afternoon)](README.en.md#sim800l-cellular-mqtt)
- [Backend source and detailed documentation](../Fixed-Station-Gateway-Backend/README.en.md)
- [Back to Engineering Projects](../README.en.md)

## Ownership and Publication Notice

This repository is a personal learning and development portfolio created during my internship at BRIN, not an official institutional repository. Published documentation is limited to personal materials.
