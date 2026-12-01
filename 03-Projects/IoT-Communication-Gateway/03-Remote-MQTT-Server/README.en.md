# Remote MQTT Server Development (Dummy Data)

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Development date:** 1 December 2026  
**Status:** Temporary remote MQTT server prototype tested using a PowerShell publisher and dummy data  
**Scope:** Personal engineering documentation from a BRIN internship; not an official BRIN server or repository.

## Overview

This project documents an experiment that made **Eclipse Mosquitto running on a laptop** accessible through a temporary public endpoint using a **Pinggy reverse TCP tunnel**. Dummy MQTT telemetry sent through the endpoint was handled by an existing Python backend, stored in PostgreSQL, and visualized in Grafana.

The experiment was intended as a preliminary communication step toward a SIM800L-based gateway. **A physical SIM800L, independent cellular-network client, and official BRIN server were not used in this remote test.** The testing publisher was PowerShell.

## Tested architecture

```mermaid
flowchart LR
  P[PowerShell Remote Publisher<br/>Dummy Data] -->|MQTT TCP / Internet| T[Pinggy Reverse TCP Tunnel]
  T -->|SSH reverse forwarding| M[Mosquitto on Laptop<br/>127.0.0.1:1884]
  M --> S[Python Backend Subscriber<br/>Local listener 1883]
  S --> DB[(PostgreSQL)]
  DB --> G[Grafana]
```

**Architecture note:** The MQTT publisher reaches a broker listener through TCP forwarding; the same broker delivers messages to its local subscriber. These are not separate brokers.

| Component | Role during testing |
|---|---|
| Mosquitto Windows Service | Local MQTT broker with automatic startup |
| Listener `127.0.0.1:1883` | Local Python backend connection |
| Listener `127.0.0.1:1884` | TCP tunnel forwarding destination |
| Pinggy | Temporary public TCP endpoint |
| Python backend | Topic/payload validation and PostgreSQL ingestion |
| Grafana | Stored telemetry visualization |

Earlier engineering notes report that the remote listener used MQTT username/password authentication and ACLs. **The read-only audit dated 1 December 2026 detected both listeners but did not independently establish the active authentication or ACL configuration.** Their effective setup still needs confirmation from sanitized config and behavioral tests.

## Reported work and tests

- Windows Mosquitto Service automatic startup and local listeners.
- Username/password authentication and topic ACL; earlier tests reportedly rejected anonymous connections and unauthorized publishing.
- Pinggy reverse TCP tunnel with OpenSSH, host-key checking, DNS and IPv4 connectivity.
- PowerShell dummy telemetry via a public endpoint, Python backend ingestion, PostgreSQL storage, and Grafana display.
- Consecutive/duplicate payloads, malformed JSON, broker recovery, credential rotation, and manual tunnel recovery.
- Configuration/database backups, preserved logs, SHA256 verification, and restore into a separate test database **on the same laptop**.

### 1 December 2026 checkpoint

| Metric | Previously reported |
|---|---:|
| Remote sequences | 1–7 |
| Unique remote messages stored | 7 |
| Remote sensor readings | 14 |
| Missing remote sequences | 0 |
| Duplicate remote sequences in database | 0 |
| Total database telemetry messages | 50 |
| Total database sensor readings | 100 |
| Total stations | 5 |

Backend ingestion checkpoint: `received=9`, `valid=8`, `invalid=1`, `stored=7`, `readings=14`, `duplicates_handled=1`, `conflicts=0`, `database_errors=0`, `processing_errors=0`. An earlier broker restart test indicated **1.004 seconds** for Python backend reconnection based on log timestamps, not a guaranteed recovery bound.

An earlier restore test reportedly yielded 50 messages, 100 readings, five stations, and all 14 remote readings matched. **No such tests were rerun while preparing this documentation package.**

[Testing evidence and limitations](docs/testing.en.md).

## Project files

```text
03-Remote-MQTT-Server/
├── README.md
├── README.en.md
├── config/
│   ├── mosquitto.conf.example
│   └── acl.example
├── scripts/
│   └── audit-mosquitto.ps1
└── docs/
    ├── setup.md
    ├── setup.en.md
    ├── testing.md
    ├── testing.en.md
    ├── operations.md
    └── operations.en.md
```

**Files in `config/` are intentionally inactive documentation examples**, not copies of the running or independently verified settings. Private password and hash files, backups, current tunnel endpoints, raw logs, and database dumps are excluded.

## Documentation

- [Setup and security architecture](docs/setup.en.md)
- [Testing and limitations](docs/testing.en.md)
- [Operations SOP](docs/operations.en.md)
- [Mosquitto configuration example](config/mosquitto.conf.example)
- [ACL example](config/acl.example)
- [Read-only inspection script](scripts/audit-mosquitto.ps1)
- [Previously published backend](../../Fixed-Station-Gateway-Backend/README.en.md)
- [Dummy-data ESP8266 firmware](../02-ESP8266-MQTT-Telemetry/README.en.md)

## Known limitations

- Pinggy endpoints are **dynamic**, tunnel recovery is **manual**, and there is no automatic tunnel recovery or static public endpoint.
- SSH protects the **laptop-to-tunnel** hop, **not necessarily the publisher-to-Mosquitto connection end-to-end**. The tested MQTT publisher used plain TCP without TLS.
- A physical SIM800L, real sensors, independent cellular connection, and official BRIN deployment are untested.
- Prior tests do not establish long-term reliability or production security.
- The installed Mosquitto version has not yet been confirmed. Authentication syntax varies by version; do not apply configuration examples without checking the installed version and plugins.

## Ownership and Publication Notice

This repository is a personal learning and development portfolio created during my internship at BRIN, not an official institutional repository. Published documentation is limited to personal materials.
