# 01 — IoT Backend Development (Dummy Data)

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Checkpoint:** November 26, 2026  
**Status:** Local backend implementation using a Python publisher and dummy sensor data.

## Overview

The first stage developed a local telemetry pipeline for message delivery, validation, storage, and visualization, using a laptop as both the simulated publisher and local server.

```mermaid
flowchart LR
    A[Python Dummy Publisher] -->|MQTT QoS 1| B[Mosquitto]
    B --> C[Python Backend Subscriber]
    C --> D[(PostgreSQL)]
    D --> E[Grafana]
```

Implemented components included JSON/topic/timestamp validation, unique message identity, persistent sequence numbers, duplicate and conflict handling, database retries, manual MQTT acknowledgement, logging, three publishing modes (manual, 10 seconds, 3,600 seconds), and a 12-panel Grafana dashboard.

The initial checkpoint recorded **21 telemetry messages, 42 sensor readings, and 3 stations**. All readings were simulated; this stage did not use physical sensors or SIM800L.

## Source code location

**Backend source code is not duplicated in this directory.** Refer to the existing published project:

- [Fixed Station Gateway Backend — English README](../../Fixed-Station-Gateway-Backend/README.en.md)
- [Backend setup](../../Fixed-Station-Gateway-Backend/docs/setup.md)
- [Architecture and message lifecycle](../../Fixed-Station-Gateway-Backend/docs/architecture.md)
- [Testing and limitations](../../Fixed-Station-Gateway-Backend/docs/testing.md)
- [Grafana dashboard](../../Fixed-Station-Gateway-Backend/grafana/dashboards/fixed_station_monitoring.json)

Backend documentation reflects the implementation currently available in the repository. Some files may include improvements made after the initial checkpoint; this directory **does not claim to contain a historical source snapshot from November 26**.

## Relationship to later stages

- [ESP8266 MQTT Telemetry Integration](../02-ESP8266-MQTT-Telemetry/README.en.md) replaces the Python dummy publisher with a Wemos D1 Mini while retaining simulated readings.
- [Remote MQTT Server Development](../03-Remote-MQTT-Server/README.en.md) tests temporary public broker access through Pinggy.
- [Back to the IoT Communication Gateway overview](../README.en.md).

## Ownership and Publication Notice

This repository is a personal learning and development portfolio created during my internship at BRIN, not an official institutional repository. Published documentation is limited to personal materials.
