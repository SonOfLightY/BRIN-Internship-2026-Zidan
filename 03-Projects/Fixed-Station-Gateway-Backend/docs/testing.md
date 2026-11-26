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

## Remaining verification before production

- Supply, review, and test actual PostgreSQL schema/migration files and backups.
- Repeat unit tests and full integration tests on an approved clean environment.
- Evaluate failure handling under broker restarts, network interruption, duplicates, and timestamp drift.
- Validate MQTT authentication, TLS, and secrets management for any network-accessible deployment.
- Perform long-duration reliability testing and quantitative monitoring.
- Verify physical ESP32, SIM800L, actual sensors, and cellular connectivity when hardware is available.
- Obtain publication clearance for code, screenshots, and institutional research details.
