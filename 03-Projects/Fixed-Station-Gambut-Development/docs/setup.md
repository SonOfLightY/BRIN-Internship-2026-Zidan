# Local setup and configuration (Windows)

This guide documents the **existing local development path**. It is not a deployment guide for a BRIN production network.

## Required software

- Python 3.13 (3.13.6 recorded at the prior checkpoint).
- Windows PowerShell / Visual Studio Code.
- Eclipse Mosquitto locally accessible at `127.0.0.1:1883`.
- PostgreSQL 18 with an existing `fixed_station` schema and application account.
- Grafana 13 (optional for storage testing; required for dashboard visualization).

## Install dependencies

From the project directory:

```powershell
py -3.13 -m venv .venv
.\.venv\Scripts\Activate.ps1
python -m pip install -r requirements.txt
```

`requirements.txt` reflects the prior checkpoint. Verify installed package versions before declaring a reproducible release (`python -m pip list` or `python -m pip freeze`).

## Store database credentials outside the repository

`subscriber/database.py` and `tests/test_db_connection.py` read the private file located at:

```text
%LOCALAPPDATA%\Fixed-Station-Gateway-Backend\.env
```

PowerShell to locate it without displaying any secrets:

```powershell
$privateDir = Join-Path $env:LOCALAPPDATA 'Fixed-Station-Gateway-Backend'
$privateEnv = Join-Path $privateDir '.env'
New-Item -ItemType Directory -Path $privateDir -Force | Out-Null
if (-not (Test-Path -LiteralPath $privateEnv)) {
    Copy-Item -LiteralPath '.env.example' -Destination $privateEnv
    Write-Host 'New private config template created. Set credentials privately.'
} else {
    Write-Host 'Existing private config preserved. No overwrite performed.'
}
```

The variables are `DB_HOST`, `DB_PORT`, `DB_NAME`, `DB_USER`, and `DB_PASSWORD`. Never publish their real values. The example config includes a placeholder for the database password.

## Database prerequisites

Before starting ingestion, provision (using institution-approved procedures) the database `fixed_station`, tables `public.telemetry_messages` and `public.sensor_readings`, and the expected role `fixed_station_ingest`. The application startup check explicitly checks database name and user. `tests/test_db_connection.py` expects the role to have **SELECT and INSERT**, but not UPDATE or DELETE, on both tables.

**The original ZIP contained no schema or migration file.** Do not invent tables or run `CREATE TABLE` from guessed definitions. Export an approved schema from the actual database in a later documentation step if needed.

## Start order and commands

1. Confirm the local Mosquitto and PostgreSQL services are started. Do not alter their service configurations for the purpose of GitHub publishing.
2. In PowerShell with the Python environment active:

```powershell
python .\tests\test_db_connection.py
python .\tests\test_database_retry.py
```

3. In a dedicated terminal start the subscriber:

```powershell
python .\subscriber\mqtt_ingestion.py
```

4. In another terminal start the publisher:

```powershell
python .\publisher\dummy_publisher.py
```

Choose manual publishing or one of the two automatic modes. `Ctrl+C` stops the automatic publisher or subscriber.

## Grafana

The supplied `grafana/config/custom.ini` binds Grafana to `127.0.0.1:3000`. The JSON dashboard and a sample PostgreSQL data source provisioning template are stored in `grafana/`. See [Grafana documentation](grafana.md).

## Common blockers

- `Private environment file not found`: expected `.env` is missing under `%LOCALAPPDATA%`.
- Startup reports unexpected database/user: check actual `fixed_station` and `fixed_station_ingest` identity.
- Relation does not exist: schema has not been provisioned; SQL migrations are not in this archive.
- Subscriber cannot connect: check local Mosquitto, PostgreSQL, ports, and local auth; do not put credentials into Git.
- Publisher can receive PUBACK even if ingestion fails; verify backend logs and database rows separately.

All commands above are intended for a trusted **local** development machine. Production use needs a separate security and deployment review.
