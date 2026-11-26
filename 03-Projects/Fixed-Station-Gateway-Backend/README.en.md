# Fixed Station Gateway Backend

**🌐 Select Language / Pilih Bahasa**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Local IoT telemetry ingestion and monitoring prototype**  
**Development checkpoint:** 26 November 2026  
**Context:** Personal engineering documentation developed during a BRIN internship; not an official BRIN repository.

## Overview

This project develops a local backend for simulated Fixed Station telemetry. A Python publisher sends dummy sensor readings over MQTT to Eclipse Mosquitto. A Python subscriber validates messages, writes them to PostgreSQL, and acknowledges MQTT messages after the storage operation succeeds or the message is intentionally rejected. Grafana reads the stored telemetry through a separate read-only database account.

The current integration is **software-based and local**. Physical sensors, ESP32, SIM800L, cellular connectivity, and production deployment have **not** been demonstrated by the source files in this repository.

## Current architecture

```mermaid
flowchart LR
    A[Python Dummy Publisher] -->|MQTT QoS 1| B[Eclipse Mosquitto]
    B --> C[Python Ingestion Subscriber]
    C -->|Validated SQL transaction| D[(PostgreSQL)]
    D -->|Read-only queries| E[Grafana Dashboard]
```

The planned future path replaces the dummy publisher with physical sensors, an ESP controller, and SIM800L cellular connectivity. That path is not a tested feature of this release.

## Development status

| Area | Status | Evidence / limitation |
|:--|:--|:--|
| Local MQTT publisher and subscriber | Implemented | Code reviewed; previous local test reported |
| JSON validation and MQTT topic checks | Implemented | `subscriber/telemetry_validator.py` |
| PostgreSQL ingestion with duplicate/conflict handling | Implemented | `subscriber/database.py` |
| Retry and manual QoS 1 acknowledgement | Implemented | `database_retry.py`, `mqtt_ingestion.py` |
| Grafana monitoring dashboard | Implemented | 12-panel versioned JSON; checksum verified |
| Database and MQTT failure-recovery testing | Previously reported | See `docs/testing.md`; not rerun during documentation review |
| Physical gateway / SIM800L / production deployment | Planned | Not included in current code |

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
- Hardware connectivity, cellular networking, physical sensor reading, and deployment are planned.

## Author and scope

**Zidan Fadil Yahya** — Computer Engineering graduate, Universitas Brawijaya; PRE / OREI, BRIN internship 2026. This is a personal engineering development record.

### Ownership and Publication Notice

This repository is a personal learning and development portfolio created during my internship at BRIN, not an official institutional repository. Published documentation is limited to personal materials.

[← Back to Engineering Projects](../README.en.md) · [Main Repository](../../README.en.md)
