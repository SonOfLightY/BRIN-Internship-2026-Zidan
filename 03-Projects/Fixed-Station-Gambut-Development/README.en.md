# Fixed Station Gateway Backend

**🌐 Select Language / Pilih Bahasa**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Local IoT telemetry ingestion and monitoring prototype**  
**Development checkpoint:** 26 November 2026  
**Context:** Personal engineering documentation developed during a BRIN internship; not an official BRIN repository.

## Overview

This project develops a local backend for simulated Fixed Station telemetry. A Python publisher sends dummy sensor readings over MQTT to Eclipse Mosquitto. A Python subscriber validates messages, writes them to PostgreSQL, and acknowledges MQTT messages after the storage operation succeeds or the message is intentionally rejected. Grafana reads the stored telemetry through a separate read-only database account.

The **source code in this repository snapshot** documents a local backend and Python dummy publisher; the source files alone do not establish physical sensor, ESP32, or modem integration. However, the **same local backend** was later used in a separate **December 1, 2026** test receiving dummy telemetry from a **teammate’s physical SIM800L modem** via cellular connectivity and a Pinggy tunnel. Full Fixed Station integration and production deployment have not been demonstrated.

## Current architecture

```mermaid
flowchart LR
    A[Python Dummy Publisher] -->|MQTT QoS 1| B[Eclipse Mosquitto]
    B --> C[Python Ingestion Subscriber]
    C -->|Validated SQL transaction| D[(PostgreSQL)]
    D -->|Read-only queries| E[Grafana Dashboard]
```

Later development replaced the Python dummy publisher with an ESP8266 for Wi-Fi testing and, in a separate milestone, a teammate’s physical SIM800L modem for dummy-data cellular testing. This diagram continues to represent the **November 26 local backend checkpoint**, not every later test configuration.

## Development status

| Area | Status | Evidence / limitation |
|:--|:--|:--|
| Local MQTT publisher and subscriber | Implemented | Code reviewed; previous local test reported |
| JSON validation and MQTT topic checks | Implemented | `subscriber/telemetry_validator.py` |
| PostgreSQL ingestion with duplicate/conflict handling | Implemented | `subscriber/database.py` |
| Retry and manual QoS 1 acknowledgement | Implemented | `database_retry.py`, `mqtt_ingestion.py` |
| Grafana monitoring dashboard | Implemented | 12-panel versioned JSON; checksum verified |
| Database and MQTT failure-recovery testing | Previously reported | See `docs/testing.md`; not rerun during documentation review |
| Physical SIM800L cellular test | Reported in a separate milestone | Teammate’s modem; dummy data into the same backend, Dec 1, 2026; [Stage 04 details](../IoT-Communication-Gateway/README.en.md#sim800l-cellular-mqtt) |
| Physical sensors / final ESP32 / production deployment | Not validated | Not established by this backend snapshot |

**Important:** an MQTT publisher acknowledgement confirms broker acceptance at the MQTT protocol level; it does not confirm successful PostgreSQL storage. Subscriber logs and database checks are needed for end-to-end confirmation. A publisher sequence number can advance before a publish succeeds.

## Technology stack

- Windows, PowerShell, VS Code; Python 3.13.6 used in the previous development checkpoint.
- Eclipse Mosquitto, MQTT 3.1.1, QoS 1 on `127.0.0.1:1883`.
- PostgreSQL 18 and `psycopg` 3.x, local `fixed_station` database.
- Grafana OSS 13.3.2, bound to `127.0.0.1:3000` in the included `custom.ini`.
- `paho-mqtt`, `python-dotenv`, and Python standard-library modules.

Dependency versions in `requirements.txt` are based on the previously reported local environment and require re-verification on the source laptop.

## Files

```text
Fixed-Station-Gateway-Backend/
├── publisher/
│   └── dummy_publisher.py
├── subscriber/
│   ├── database.py
│   ├── database_retry.py
│   ├── logging_config.py
│   ├── mqtt_ingestion.py
│   └── telemetry_validator.py
├── tests/
│   ├── test_database_retry.py
│   └── test_db_connection.py
├── grafana/
│   ├── config/custom.ini
│   ├── dashboards/fixed_station_monitoring.json
│   ├── dashboards/fixed_station_monitoring.sha256
│   └── provisioning/datasources/postgresql.yaml.example
├── docs/
├── .env.example
├── .gitignore
├── requirements.txt
└── CHANGELOG.md
```

The runtime files `.env`, `.venv/`, publisher sequence state, logs, and caches are intentionally excluded.

## Run locally (Windows)

### Prerequisites

1. Python 3.13 (previously reported version: 3.13.6).
2. Eclipse Mosquitto accessible on local TCP port 1883.
3. PostgreSQL 18 with the **existing schema** `public.telemetry_messages` and `public.sensor_readings` and account `fixed_station_ingest`.
4. Grafana 13 if dashboard visualization is needed.

**Database bootstrap is not fully reproducible from this archive:** no reviewed SQL schema/migration file was provided. Do not run the ingestion program against an empty database and expect it to create the tables.

### Prepare Python environment

In VS Code PowerShell, with the current directory set to this project:

```powershell
py -3.13 -m venv .venv
.\.venv\Scripts\Activate.ps1
python -m pip install -r requirements.txt
```

### Configure private database credentials

`subscriber/database.py` reads credentials from:

```text
%LOCALAPPDATA%\Fixed-Station-Gateway-Backend\.env
```

It does **not** read `.env` in the project root. Create the private directory if necessary and copy `.env.example` there only if the target file does not already exist. Fill in the local credentials privately. Never commit or share this file.

### Start and test

Start the existing local Mosquitto and PostgreSQL services first. In separate PowerShell terminals, with the virtual environment active:

```powershell
# Terminal 1: verify DB connectivity and permissions
python .\tests\test_db_connection.py

# Terminal 1 or another terminal: start backend ingestion
python .\subscriber\mqtt_ingestion.py

# Terminal 2: select publisher mode interactively
python .\publisher\dummy_publisher.py
```

Publisher modes: manual, 10-second Fast Test, and 3,600-second Hourly. The publisher creates **simulated random values**, labels each message with a 30-second measurement window, and does not sample or average physical sensors over that window.

For isolated unit tests of retry behavior (database operations are mocked):

```powershell
python .\tests\test_database_retry.py
```

Full setup, safety conditions, and troubleshooting are in [Local setup](docs/setup.md) and [Testing](docs/testing.md).

## Grafana monitoring

The [Grafana dashboard export](grafana/dashboards/fixed_station_monitoring.json) defines **12 panels** and a dynamic `station_id` filter. Dashboard queries in this checkpoint select `data_type = 'dummy'`. The export uses `dashboard.grafana.app/v2` and is accompanied by a matching SHA256 file.

See [Grafana dashboard and recovery](docs/grafana.md). A sample data-source provisioning template is included but its automated provisioning has **not** been independently validated in this archive.

## Later Physical SIM800L Test Milestone (December 1, 2026)

In subsequent testing outside this backend source checkpoint, dummy telemetry from a **teammate’s physical SIM800L modem** passed through GPRS/Internet → Pinggy reverse TCP tunnel → Mosquitto → Python subscriber → PostgreSQL → Grafana. The same backend and existing database schema were reused. The historical physical-session result was **19 stored messages and 38 readings**, bringing the cumulative database checkpoint to **69 messages / 138 readings / 5 stations**. The backend rejected **2 Message ID conflicts**; not all attempts succeeded.

See [Stage 04 — SIM800L Cellular MQTT](../IoT-Communication-Gateway/README.en.md#sim800l-cellular-mqtt) and [backend testing notes](docs/testing.md) for test-session separation and validation limits. The modem firmware, teammate-owned source, and a fabricated carrier PCB are not part of this backend snapshot.

## Further documentation

- [Architecture and message lifecycle](docs/architecture.md)
- [Telemetry payload and validation](docs/telemetry.md)
- [Local setup and configuration](docs/setup.md)
- [Grafana dashboard and recovery](docs/grafana.md)
- [Testing, evidence, and limitations](docs/testing.md)
- [Security and publication checklist](docs/security.md)
- [Development checkpoint / changelog](CHANGELOG.md)

## Known limitations

- Local-only MQTT and database connections; no MQTT authentication or TLS in the supplied source.
- Database schema and provisioning scripts are not supplied.
- `fixed_station` and `fixed_station_ingest` are currently required by subscriber startup checks.
- The persistent MQTT session and DB recovery design were exercised in a previous local test, but broad failure coverage, broker restart behavior, and production durability are not established.
- Physical SIM800L cellular connectivity **was reported in a separate dummy-data test using a teammate’s modem**. Real sensors, the self-designed carrier PCB, final ESP32 firmware, and production deployment remain unvalidated.

## Author and scope

**Zidan Fadil Yahya** — Computer Engineering graduate, Universitas Brawijaya; PRE / OREI, BRIN internship 2026. This is a personal engineering development record.

### Ownership and Publication Notice

This repository is a personal learning and development portfolio created during my internship at BRIN, not an official institutional repository. Published documentation is limited to personal materials.

[← Back to Engineering Projects](../README.en.md) · [Main Repository](../../README.en.md)


## Fixed Station Gambut — Development Checkpoint Phase 10.9

The latest Development checkpoint covers the MQTT Data Contract, PostgreSQL ingestion, Application ACK, an SQLite-backed Station Simulator with offline recovery, a 24-panel Grafana Dashboard, and 7 Grafana alert rules.

This is a **Development checkpoint using simulated telemetry**, not a production Fixed Station deployment.

**Technical documentation:**
- [English — Phase 10.9 Development Checkpoint](docs/phase-10-9-development-checkpoint.en.md)
- [Bahasa Indonesia — Phase 10.9 Development Checkpoint](docs/phase-10-9-development-checkpoint.md)

## Grafana Dashboard Preview

The development history is documented through two dashboard versions.

### Development Dashboard — Phase 10.9

The latest dashboard contains **24 monitoring panels**, including 4 Business Charts, and **7 Grafana Alert Rules**.

[![Grafana Phase 10.9 — Overview](assets/grafana/phase-10-9/01-overview.webp)](docs/grafana-preview.en.md)

[**View the complete Phase 10.9 dashboard gallery**](docs/grafana-preview.en.md)

### Legacy Dashboard — V1

The original dashboard provides a visual reference for the earlier monitoring implementation.

[![Grafana Legacy V1 — Overview](assets/grafana/legacy-v1/01-overview.webp)](docs/grafana-preview.en.md)

[**Compare with the first dashboard version**](docs/grafana-preview.en.md)

### Grafana Dashboard JSON

- [Development Dashboard JSON](grafana/fixed_station_gambut_dev.json)
- [Portable Dashboard JSON](grafana/fixed_station_gambut_portable.json)
- [Grafana Alert Rules JSON](grafana/fixed_station_gambut_alert_rules_dev.json)

Screenshots are static previews, not a publicly hosted Grafana instance. JSON exports require a properly configured Grafana environment and datasource.

[**Phase 10.9 Technical Documentation**](docs/phase-10-9-development-checkpoint.en.md)
