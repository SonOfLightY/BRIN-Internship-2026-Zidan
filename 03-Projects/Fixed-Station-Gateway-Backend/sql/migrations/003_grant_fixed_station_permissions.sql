-- Fixed Station Gambut - Development Migration 003
-- Database roles and permissions
-- Date: 2026-12-14
-- Target database: fixed_station_dev

DO $$
BEGIN
    IF current_database() <> 'fixed_station_dev' THEN
        RAISE EXCEPTION
            'Migration blocked: incorrect target database';
    END IF;
END
$$;

-- Remove unintended permissions on new tables.

REVOKE ALL PRIVILEGES
ON TABLE public.samples, public.device_events
FROM PUBLIC,
     fixed_station_ingest,
     fixed_station_grafana,
     fixed_station_ingest_dev,
     fixed_station_grafana_dev;

REVOKE ALL PRIVILEGES
ON SEQUENCE public.device_events_id_seq
FROM PUBLIC,
     fixed_station_ingest,
     fixed_station_grafana,
     fixed_station_ingest_dev,
     fixed_station_grafana_dev;

-- Python backend: read and insert only.

GRANT SELECT, INSERT
ON TABLE public.samples, public.device_events
TO fixed_station_ingest_dev;

GRANT USAGE
ON SEQUENCE public.device_events_id_seq
TO fixed_station_ingest_dev;

-- Grafana: read only.

GRANT SELECT
ON TABLE public.samples, public.device_events
TO fixed_station_grafana_dev;
