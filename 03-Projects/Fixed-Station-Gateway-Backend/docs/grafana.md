# Grafana dashboard and recovery

## Artifacts provided

| File | Role |
|:--|:--|
| `grafana/dashboards/fixed_station_monitoring.json` | Versioned 12-panel dashboard export |
| `grafana/dashboards/fixed_station_monitoring.sha256` | SHA256 checksum for the export |
| `grafana/config/custom.ini` | Local Grafana bind address / port |
| `grafana/provisioning/datasources/postgresql.yaml.example` | Example local PostgreSQL data source configuration (not yet proven as automated provisioning) |

The export uses Grafana's `dashboard.grafana.app/v2` resource model with kind `Dashboard`. Preserve this export as supplied; avoid silently converting it to a legacy dashboard JSON structure.

## Dashboard panels

| | |
|:--|:--|
| Data Age | Data Freshness Status |
| Delivery Delay | Latest Sensor 1 |
| Latest Sensor 2 | Latest Sequence Number |
| Total Station Messages | Sensor 1 - Historical Trend |
| Sensor 2 - Historical Trend | Sensor 1 - Gauge |
| Sensor 2 - Gauge | Recent Telemetry History |

The `station_id` query variable selects distinct station IDs from `public.telemetry_messages` **where `data_type='dummy'`**. Panel queries use that filter for the current test workflow.

## Freshness logic

`Data Age` is elapsed seconds between `NOW()` and the most recent `window_end`; `Delivery Delay` is `received_at - window_end` in seconds. Neither metric is a direct measurement of cellular/network latency.

The current SQL implements:

| Code | Label | Rule |
|---:|:--|:--|
| 0 | FRESH | 0 to 3,900 seconds |
| 1 | DELAYED | Over 3,900 to 7,200 seconds |
| 2 | STALE | Over 7,200 seconds |
| 3 | NO DATA | No matching telemetry |
| 4 | CLOCK ERROR | Negative data age |

The thresholds are **local-development settings**, not an official operating specification. The earlier checkpoint reported a 5-second refresh configuration and gap-aware historical graphs, but persistence of refresh settings after recovery was not fully confirmed.

## Check integrity (PowerShell)

Run from the project root:

```powershell
$dashboard = 'grafana\dashboards\fixed_station_monitoring.json'
$expected = (Get-Content 'grafana\dashboards\fixed_station_monitoring.sha256' -Raw).Trim()
$actual = (Get-FileHash -LiteralPath $dashboard -Algorithm SHA256).Hash
if ($actual -ieq $expected) { 'PASS: Dashboard checksum matches' }
else { 'FAIL: Dashboard checksum mismatch' }
```

The checksum was verified during preparation of this documentation against the uploaded file.

## Recovery and import

The previous 26 November 2026 checkpoint reported that an exported dashboard was imported as a temporary dashboard with a different UID, all 12 panels and the dynamic station filter were restored, and the temporary dashboard was removed without overwriting the main dashboard.

For future recovery, restore a compatible Grafana installation and PostgreSQL data source, use Grafana's dashboard import workflow appropriate to the export format, choose a nonconflicting UID/name where offered, verify all panel queries and the `station_id` variable, and compare to the intact export. Do not overwrite an active dashboard without a backup.

The example data-source YAML references `$FIXED_STATION_GRAFANA_PASSWORD` as an environment variable. **Do not replace it with a literal password in a committed file.** Automated provisioning with the YAML template has not been verified by this source archive.
