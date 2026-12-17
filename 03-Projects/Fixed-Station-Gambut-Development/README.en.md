<div align="center">

# Fixed Station Gambut
### IoT Communication Gateway, Backend & Grafana Monitoring

**Development Portfolio — Phase 10.9**

**Python · MQTT · PostgreSQL · SQLite · Grafana**

**English** | [Bahasa Indonesia](README.md)

</div>

---

## About This Project

This project documents personal IoT communication and data-processing development undertaken during an internship at BRIN, using **Fixed Station Gambut** as an experimental case study.

The focus is a telemetry pipeline capable of receiving, validating, storing, and visualizing sensor measurements while supporting communication interruptions through persistent offline queuing and Application ACK.

**Status:** Phase 10.9 Development checkpoint with simulated/dummy telemetry. The system is not claimed to be production-ready or physically integrated end-to-end.

## Project Highlights

| Component | Development Achievement |
| :--- | :--- |
| MQTT Backend | Data Contract, validation, ingestion, reconnect and retry |
| PostgreSQL | `samples` and `device_events` storage |
| Application ACK | Successful ACK after database COMMIT |
| Station Simulator | SQLite persistent queue and offline recovery |
| Grafana Dashboard | **24 panels**, including 4 Business Charts |
| Grafana Alerting | **7 alert rules** |
| Unit Testing | **164 PASS** in the previously documented checkpoint |

## Grafana Dashboard Preview

### Phase 10.9 — Development Dashboard

The latest dashboard visualizes station status, peat soil moisture, wind measurements, power, system health, and alert information.

[![Phase 10.9 Grafana Dashboard](assets/grafana/phase-10-9/01-overview.webp)](docs/grafana-preview.en.md)

**[Open the complete Phase 10.9 and Legacy V1 gallery](docs/grafana-preview.en.md)**

| Wind & Power | System Health |
| :---: | :---: |
| [![Wind & Power](assets/grafana/phase-10-9/02-wind-and-power.webp)](docs/grafana-preview.en.md) | [![System Health](assets/grafana/phase-10-9/03-system-health.webp)](docs/grafana-preview.en.md) |

[![Grafana Alert Rules](assets/grafana/phase-10-9/04-alert-rules.webp)](docs/grafana-preview.en.md)

### Legacy V1 — Initial Dashboard

The original dashboard is retained as a visual reference showing how the monitoring implementation evolved.

[![Grafana Legacy V1](assets/grafana/legacy-v1/01-overview.webp)](docs/grafana-preview.en.md)

**[Compare the first and latest dashboard versions](docs/grafana-preview.en.md)**

> All previews are static screenshots. This repository does not expose the local Development Grafana instance or database to the public internet.

### Grafana Exports

- [Development Dashboard JSON](grafana/fixed_station_gambut_dev.json)
- [Portable Dashboard JSON](grafana/fixed_station_gambut_portable.json)
- [Grafana Alert Rules JSON](grafana/fixed_station_gambut_alert_rules_dev.json)

## System Architecture

```mermaid
flowchart TD
    A["Python Station Simulator"] --> B["SQLite Persistent Queue"]
    B --> C["MQTT Broker - Development"]
    C --> D["Python MQTT Subscriber"]
    D --> E["Validation & Processing"]
    E --> F[("PostgreSQL - Development")]
    F --> G["Application ACK after COMMIT"]
    G --> C
    C --> B
    F --> H["Grafana Dashboard"]
    F --> I["Grafana Alert Rules"]
```

Telemetry without a successful Application ACK remains eligible for retry by the simulator. MQTT PUBACK alone does not confirm successful database persistence.

**Note:** This diagram depicts the Development testing architecture, not a production deployment.

## Development Progress

| Phase | Focus | Checkpoint Status |
| :--- | :--- | :--- |
| 10.0 | Stable and Development isolation | Completed |
| 10.1 | MQTT Data Contract | Tested; contract still Draft |
| 10.2–10.4 | PostgreSQL, validation, ingestion | Completed in Development |
| 10.5 | Post-COMMIT Application ACK | Completed in Development |
| 10.6–10.7 | Station Simulator and offline recovery | Completed in Development |
| 10.8 | Grafana Dashboard, 24 panels | Completed in Development |
| 10.9 | Grafana Alerting, 7 rules | Completed in Development |

ESP32-S3 and Cloudflare work in Phase 10.10 is tracked separately and is not claimed as completed here.

## Repository Structure

```text
Fixed-Station-Gambut-Development/
├── publisher/          # Dummy publisher and station simulator
├── subscriber/         # MQTT ingestion, validation, ACK, storage
├── sql/migrations/     # PostgreSQL migrations
├── tests/              # Automated tests
├── grafana/            # Dashboard and alert rule exports
├── assets/grafana/     # V1 and Phase 10.9 screenshots
├── docs/               # Technical notes and gallery
├── requirements.txt
├── README.md
└── README.en.md
```

## Development Setup

**Prerequisites:** Python, PostgreSQL, Mosquitto, and Grafana. The documented checkpoint used Python 3.13.6 and PostgreSQL 18 on Windows.

1. Clone the repository and navigate to this project directory.
2. Create a virtual environment and install dependencies:

```powershell
python -m venv .venv
.\.venv\Scripts\python.exe -m pip install -r requirements.txt
```

3. Provision a **separate Development database**, never the Stable or production database. Apply migrations `001`, `002`, and `003` in order, using the appropriate Development roles.
4. Configure the Development MQTT broker and private connection settings through environment variables.
5. Start the subscriber and simulator according to the selected local configuration.
6. Import the Grafana dashboard JSON and configure the Development datasource.

Never publish real passwords, `.env` files, runtime SQLite data, database backups, or service tokens.

For additional details, consult the [Phase 10.9 Technical Documentation](docs/phase-10-9-development-checkpoint.en.md).

## Testing and Validation

Previously documented Development checkpoint results:

| Test | Recorded Result |
| :--- | :--- |
| Python compilation | PASS |
| Dependency check | PASS |
| Unit tests | 164 PASS |
| SQLite integrity | PASS |
| Dashboard JSON export | PASS |
| Alert rule export | PASS |
| Application ACK and offline recovery | Tested |

Run the unit-test suite in an isolated environment:

```powershell
.\.venv\Scripts\python.exe -m unittest discover -s tests -q
```

The **164 PASS** result comes from a previously documented Development checkpoint, not from a new test run during this README update. Integration tests may require configured Development services.

## Known Limitations

Final Data Contract approval, physical end-to-end station integration, production authentication, full database restore testing, and complete resolved-notification verification remain outstanding.

This is a **personal technical portfolio created in the context of a BRIN internship**, not an official BRIN product or repository.

---

<div align="center">

**Development Checkpoint: Phase 10.9**

[Technical Documentation](docs/phase-10-9-development-checkpoint.en.md) · [Grafana Preview](docs/grafana-preview.en.md) · [Bahasa Indonesia](README.md)

</div>
