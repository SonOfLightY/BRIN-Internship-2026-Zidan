# Fixed Station Gambut — Development Checkpoint Phase 10.9

**Status:** Development checkpoint completed  
**Scope:** Backend, MQTT, PostgreSQL, Station Simulator, Grafana Dashboard, and Grafana Alerting  
**Data:** Simulated / dummy telemetry  
**Production readiness:** Not production-ready

> This document describes an experimental development checkpoint recorded during a personal internship portfolio project. It is not an official BRIN document. Previously reported test results have not been rerun as part of this GitHub integration.

## 1. Objectives

Develop an isolated Development environment for Fixed Station Gambut telemetry, covering MQTT publication, validation, PostgreSQL ingestion, Application ACK, offline queue recovery, dashboard visualization, and alert evaluation.

## 2. Development Architecture

```mermaid
flowchart TD
    A["Python Station Simulator"] --> B["SQLite Persistent Queue"]
    B --> C["Mosquitto Development :1885"]
    C --> D["Python MQTT Subscriber"]
    D --> E["Data Contract & Validation"]
    E --> F["PostgreSQL fixed_station_dev"]
    F --> G["Application ACK after COMMIT"]
    G --> C
    C --> B
    F --> H["Grafana Development Dashboard"]
    F --> I["Grafana Alert Rules"]
    I --> J["Local Test Webhook"]
```

This diagram represents the Development testing workflow, not a deployed production architecture.

## 3. Stable and Development Separation

| Parameter | Stable | Development |
|---|---|---|
| Database | fixed_station | fixed_station_dev |
| MQTT | 127.0.0.1:1883 | 127.0.0.1:1885 |
| Purpose | Preserved baseline | Isolated experimentation |
| Legacy telemetry messages at checkpoint | 69 | 72 |
| Legacy sensor readings at checkpoint | 138 | 144 |
| samples and device_events | Absent at checkpoint | Available |

Separate PostgreSQL ingestion and Grafana roles are used in Development. Private configurations, logs, actual SQLite queues, and backup archives are excluded from the public repository.

## 4. Phase 10.0 — Development Isolation

The Python environment, database, Mosquitto broker, MQTT client identity, test station identity, and logging directories were separated from Stable.

Earlier Development testing indicated that telemetry submitted to Development did not modify the Stable database record counts.

## 5. Phase 10.1 — MQTT Data Contract

The reference is Fixed Station Gambut Data Contract v0.2, which remains a **Draft** pending final team approval.

| Parameter | Configuration |
|---|---|
| Schema version | 1 |
| DATA | fs/{station_id}/data |
| STATUS | fs/{station_id}/status |
| Application ACK | fs/{station_id}/ack |
| DATA subscription | fs/+/data |
| STATUS subscription | fs/+/status |
| QoS | 1 |
| Retain | false |
| Legacy topic | fixed-station/+/telemetry |

Main DATA payload fields: `v`, `st`, `sid`, `seq`, `ts`, `soil`, `wind`, `bat`, `box`, `flags`, and `dev`.

Validation includes station identity, UTC timestamps, payload size, JSON round-trip, NULL preservation, and rejection of NaN and Infinity. A tested simulated payload was approximately 460 bytes.

Relevant modules:

- [Data Contract](../subscriber/fixed_station_contract.py)
- [Payload Builder](../publisher/fixed_station_payload.py)
- [Validation](../subscriber/fixed_station_validator.py)

## 6. Phase 10.2–10.4 — PostgreSQL and Ingestion

Development migrations introduce `public.samples` (31 columns) and `public.device_events` (7 columns).

The samples table covers sample identity, sequence, timestamps, soil moisture at 10/25/40 cm, soil current, wind measurements, battery, enclosure readings, validity flags, device health, and raw JSONB.

The device_events table stores STATUS and device events.

Ingestion capabilities include DATA/STATUS validation, duplicate detection, sample conflict rejection, delayed and out-of-order telemetry, transaction handling, database retry, and MQTT reconnection.

Migrations:

- [001 — Create Tables](../sql/migrations/001_create_fixed_station_tables.sql)
- [002 — Constraints](../sql/migrations/002_add_fixed_station_constraints.sql)
- [003 — Permissions](../sql/migrations/003_grant_fixed_station_permissions.sql)

## 7. Phase 10.5 — Application ACK

Application ACK is distinct from MQTT PUBACK.

A successful ACK must be sent **only after PostgreSQL COMMIT succeeds** and the storage outcome is known.

New sample:

```json
{"sid":"FS-GBT-TEST-01-000412","ok":true}
```

Identical duplicate:

```json
{"sid":"FS-GBT-TEST-01-000412","ok":true,"dup":true}
```

Invalid JSON, sample conflicts, and COMMIT failures must not generate successful Application ACK. STATUS messages are stored without Application ACK.

[Application ACK module](../subscriber/fixed_station_ack.py)

## 8. Phase 10.6–10.7 — Station Simulator

The Python station simulator uses station ID `FS-GBT-SIM-01` and a persistent SQLite queue.

Capabilities include unique sample IDs, hourly measurement slots, sequence tracking, `PENDING` and `RETIRED` records, offline retention, automatic retry, QoS 1 publishing, and ACK-based retirement.

The simulator also supports automatic hourly generation, delayed telemetry, hourly slot deduplication, and cumulative missed cycle counter inheritance.

Previously recorded SQLite checkpoint: 12 records, 12 RETIRED, 0 PENDING, next sequence 13, missed_total 2.

The actual SQLite database is runtime data and is not published.

Modules:

- [Queue Simulator](../publisher/fixed_station_simulator.py)
- [Transport](../publisher/fixed_station_simulator_transport.py)
- [Automatic Simulation](../publisher/fixed_station_simulator_auto.py)

## 9. Phase 10.8 — Grafana Dashboard

Dashboard: **Fixed Station Gambut - Development**

| Parameter | Checkpoint |
|---|---|
| UID | ad8487v |
| Data source | Fixed-Station-Gambut-Dev |
| Database | fixed_station_dev |
| Time zone | Asia/Jakarta |
| Default station | FS-GBT-SIM-01 |
| Panels | 24 |
| Business Charts panels | 4 |
| Station selector | 1 |

The six sections are Station Status Overview; Peat Soil Moisture Monitoring; Wind Monitoring and Wind Rose; Power and Enclosure Conditions; System Health, Queue and Storage; and Alert Monitoring and Station Data Notes.

Previous tests covered station selection, valid and invalid readings, optional missing sensors, invalid flag mapping, and no-data behavior.

Exports:

- [Development Dashboard](../grafana/fixed_station_gambut_dev.json)
- [Portable Dashboard](../grafana/fixed_station_gambut_portable.json)

The portable export has one datasource input. Import testing in a separate Grafana environment remains pending.

## 10. Phase 10.9 — Grafana Alerting

Seven Development alert rules were recorded:

| Alert rule | Severity |
|---|---|
| DEV - Station Offline | critical |
| DEV - Flash and Storage Fault | critical |
| DEV - RTC Fault | critical |
| DEV - Sensor INVALID | warning |
| DEV - Cycle Missed | warning |
| DEV - High Delivery Latency | warning |
| DEV - Transmission Failure | warning |

Example thresholds include: no DATA for more than 150 minutes, flash utilization at least 85%, the same INVALID flag across three consecutive hourly samples, and at least three consecutive transmission failures.

The exact High Delivery Latency threshold must be verified against the exported rule definition.

All seven rules underwent Firing-condition tests. A Station Offline resolved notification was confirmed using a local webhook. This does not establish that every resolved notification has been verified.

[Grafana Alert Rules Export](../grafana/fixed_station_gambut_alert_rules_dev.json)

The local test contact point configuration is excluded from this public checkpoint. Notification receivers must be recreated for the intended environment.

## 11. Regression Testing

Previously recorded Phase 10.9 checkpoint:

| Test | Recorded outcome |
|---|---|
| Python compilation | PASS |
| Python dependency check | PASS |
| Unit tests | 164 PASS |
| SQLite integrity | PASS |
| Simulator counter inheritance | PASS |
| Grafana dashboard export | PASS |
| Grafana alert rules export | PASS |
| Grafana contact point export | PASS |
| PostgreSQL backup archive inventory | PASS |
| SHA256 manifest | PASS |

Commands used for testing in the isolated Development environment:

```powershell
python -m unittest discover -s tests -q
python -m compileall -q publisher subscriber tests
python -m pip check
```

These are reproduction references, not commands executed during this GitHub update. Tests requiring database or MQTT services need valid isolated Development configuration.

Backup archive inspection is not equivalent to a completed full database restore test.

## 12. Reproduction Requirements

Previously used stack:

- Windows and PowerShell.
- Python 3.13.6 with a virtual environment.
- PostgreSQL 18.
- Eclipse Mosquitto.
- Grafana with Business Charts.
- SQLite for persistent simulator records.

Use separate Development credentials and services. Treat `.env.example` as a placeholder reference only, never as a location for real secrets.

A typical setup requires installing dependencies from `requirements.txt`, provisioning a separate Development database, applying ordered SQL migrations, configuring the Development MQTT broker and subscriber, then starting the simulator and Grafana.

Actual SQLite queues, private configuration, logs, and database backups are intentionally excluded.

## 13. Known Limitations

- Final team approval of the data contract remains pending.
- Battery warning and critical thresholds are not finalized.
- Oldest pending record age and remaining storage estimate are incomplete.
- Priority drain telemetry is not implemented.
- Complete resolved notification validation is outstanding.
- Full PostgreSQL restore testing is outstanding.
- Portable dashboard import validation remains outstanding.
- Production authentication, TLS, VPN/APN architecture, and deployment are not finalized.
- Physical Fixed Station integration is not demonstrated end-to-end.

Phase 10.10 ESP32-S3 and Cloudflare development is tracked separately and is not claimed as completed in this checkpoint.

---

**Checkpoint:** Phase 10.9 Development  
**Classification:** Experimental prototype with simulated telemetry  
**Publication:** Personal technical portfolio, not an official BRIN product or repository
