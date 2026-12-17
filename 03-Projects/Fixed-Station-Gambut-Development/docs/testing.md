# Testing, evidence, and limitations

## Review of the submitted source archive

The following checks were performed without contacting the user's local MQTT, PostgreSQL, or Grafana services:

| Check | Result |
|:--|:--|
| ZIP membership and safe extraction | PASS |
| Python source parsing (all eight `.py` files) | PASS |
| Grafana dashboard JSON parsing | PASS |
| Dashboard SHA256 matches supplied `.sha256` file | PASS |
| Dashboard panel inventory | 12 panels identified |
| Real MQTT–PostgreSQL–Grafana execution | NOT RUN during documentation review |

The archive contains two test scripts:

- `tests/test_database_retry.py`: mock-based unit tests for retry outcomes; no real database changes expected from this script.
- `tests/test_db_connection.py`: **live** database connection, account identity, record count, and privilege verification; requires a configured PostgreSQL database.

Syntax checks are not a substitute for running the tests. We do **not** claim a fresh PASS result for the eight Python files beyond parsing, or for live integration tests, in the documentation-review environment.

## Previously reported development checkpoint (26 November 2026)

These figures are from the development record, **not** new tests performed while preparing this GitHub documentation:

| Metric | Prior reported value |
|:--|--:|
| Stored telemetry messages | 21 |
| Stored sensor readings | 42 |
| Test station IDs | 3 |
| Latest sequence for FS-TEST-01 | 34 |
| Dashboard panels | 12 |

The record reported seven additional Fast Test messages (sequences 28–34), with two sensor readings each. PostgreSQL totals changed from 14 messages / 28 readings to 21 messages / 42 readings.

### Database outage recovery (reported test, 25 November)

During a controlled interruption of PostgreSQL, the publisher sent sequence 26 and Mosquitto remained available. The subscriber retried database storage, withheld the MQTT acknowledgement when storage failed, and stopped for recovery. After PostgreSQL and the subscriber were restarted, sequence 26 was reportedly delivered again and stored as one telemetry message with two sensor readings, followed by acknowledgement. The observed delivery delay was approximately eight minutes and 38 seconds.

This shows recovery in **one tested local failure scenario**. It does not establish zero data loss under all outages, persistence across all broker resets, or production readiness.

### Grafana validation (reported test)

A separate dashboard import/recovery was reported as successful, with 12 panels and the `station_id` filter restored. The Freshness SQL test had 10 generated cases, but only seven visible PASS rows were verified in the checkpoint; three were not individually confirmed.

## Subsequent physical SIM800L telemetry milestone (reported December 1, 2026)

This section records a **later historical test**, not a rerun of the November 26 backend archive or a new integration test of the GitHub snapshot. The same local Python subscriber, PostgreSQL database, and Grafana dashboard received **dummy telemetry** from a **teammate’s physical SIM800L modem** over GPRS/Internet through Pinggy reverse TCP forwarding and an authenticated Mosquitto listener.

| Checkpoint | Telemetry messages | Sensor readings | Stations |
|:--|--:|--:|--:|
| Local backend (November 26) | 21 | 42 | 3 |
| ESP8266 (November 30) | 43 | 86 | 4 |
| Remote PowerShell (December 1, morning) | 50 | 100 | 5 |
| Physical SIM800L (December 1, afternoon) | 69 | 138 | 5 |

For the **physical SIM800L subset** identified by the message ID pattern `^FS-SIM800L-01-[0-9]{6}$`, the prior tests reported **19 stored messages** with unique sequences **1–19**, **0 missing** and **0 duplicate sequences**, and **two dummy sensor readings per message (38 readings)**. A separate aggregate SQL `COUNT` for all 38 readings was not confirmed, but 19 per-message records with two readings each were inspected. The ingestion-session statistics were **27 received / 21 valid / 6 invalid / 19 stored / 0 duplicates / 2 conflicts / 0 database errors / 0 processing errors**. Conflicting IDs `FS-SIM800L-01-000001` and `FS-SIM800L-01-000002` were rejected; the cause of reuse in the modem firmware was not established.

This test used the same `FS-SIM800L-01` station identifier as the morning **PowerShell** experiment but different message ID formats. The **26 messages** shown for that station on the later Grafana screenshot comprise **7 morning PowerShell + 19 afternoon physical SIM800L** messages, not 26 physical modem messages. The recorded sequence-19 delivery delay was **250.776 seconds** (`received_at - window_end`), versus approximately **74 ms** for backend processing after receipt; the former is not a measured cellular network latency because the modem timestamp source was not verified.

The documented backup/restore result **50/100/5** was completed **before** the physical session. A final backup/restore after **69/138/5** has not been confirmed. This test did **not** validate the self-designed carrier PCB V0.2, an integrated final ESP32, actual sensors, end-to-end TLS, an application-level acknowledgement, or long-term reliability.

See the [Stage 04 — SIM800L cellular MQTT integration summary](../../IoT-Communication-Gateway/README.en.md#sim800l-cellular-mqtt). The separate *Technical Notes — IoT Communication Gateway: ESP8266 & Cellular MQTT Integration (Dummy Data)* (revised), **Chapter 3**, contains the historical step-by-step evidence and is not included in this repository.

## Remaining verification before production

- Supply, review, and test actual PostgreSQL schema/migration files and backups.
- Repeat unit tests and full integration tests on an approved clean environment.
- Evaluate failure handling under broker restarts, network interruption, duplicates, and timestamp drift.
- Validate MQTT authentication, TLS, and secrets management for any network-accessible deployment.
- Perform long-duration reliability testing and quantitative monitoring.
- Revalidate cellular SIM800L operation in a controlled setup and evaluate the self-designed PCB carrier, final ESP32 firmware, and actual sensors separately; the historical teammate-modem test does not establish these results.
- Obtain publication clearance for code, screenshots, and institutional research details.
