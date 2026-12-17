# Grafana Dashboards — Development Preview

> **Simulated/dummy data, not field measurements.** These are static screenshots from the development environment, not a live hosted dashboard or a production deployment.

[Back to project README](../README.en.md)

## Phase 10.9 — Latest Development Dashboard

*Fixed Station Gambut - Development* contains 24 dashboard panels, including four Business Charts panels, and seven configured Grafana alert rules. The following captures document the tested development interface.

[![Development dashboard overview](../assets/grafana/phase-10-9/01-overview.webp)](../assets/grafana/phase-10-9/01-overview.webp)

[![Wind and power monitoring](../assets/grafana/phase-10-9/02-wind-and-power.webp)](../assets/grafana/phase-10-9/02-wind-and-power.webp)

[![System health monitoring](../assets/grafana/phase-10-9/03-system-health.webp)](../assets/grafana/phase-10-9/03-system-health.webp)

[![Alert rule list and station data notes](../assets/grafana/phase-10-9/04-alert-rules.webp)](../assets/grafana/phase-10-9/04-alert-rules.webp)

**Grafana exports:** [Development dashboard JSON](../grafana/fixed_station_gambut_dev.json) · [Portable dashboard JSON](../grafana/fixed_station_gambut_portable.json) · [Alert rules JSON](../grafana/fixed_station_gambut_alert_rules_dev.json)

These JSON files can be inspected and imported into a compatible Grafana instance after configuring the required data source and plugins. They are **not** links to a live interactive dashboard.

## Legacy/V1 — Earlier Dashboard

The *Fixed Station Monitoring Dashboard - BRIN* interface below records the earlier simulated-telemetry development stage. It is shown for historical comparison and is not the latest dashboard.

[![Legacy V1 dashboard overview](../assets/grafana/legacy-v1/01-overview.webp)](../assets/grafana/legacy-v1/01-overview.webp)

[![Legacy V1 sensor trends and telemetry history](../assets/grafana/legacy-v1/02-telemetry-history.webp)](../assets/grafana/legacy-v1/02-telemetry-history.webp)

The `STALE` indicator and numeric readings in the legacy screenshots reflect a historical test snapshot, not the system's current operational status.
