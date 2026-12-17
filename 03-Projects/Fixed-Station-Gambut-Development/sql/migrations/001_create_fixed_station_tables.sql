-- Fixed Station Gambut - Development Migration 001
-- Reference: Data Fixed Station Gambut v0.2
-- Date: 2026-12-14
-- Target database: fixed_station_dev

-- =====================================================
-- DATABASE SAFETY GUARD
-- =====================================================

DO $$
BEGIN
    IF current_database() <> 'fixed_station_dev' THEN
        RAISE EXCEPTION
            'Migration blocked: incorrect target database';
    END IF;
END
$$;

-- =====================================================
-- TABLE: SAMPLES
-- =====================================================

CREATE TABLE public.samples (

    -- Sample identity and timestamps

    sample_id       TEXT PRIMARY KEY,
    station_id      TEXT NOT NULL,
    seq             BIGINT NOT NULL,
    ts              TIMESTAMPTZ NOT NULL,
    received_at     TIMESTAMPTZ NOT NULL DEFAULT now(),
    schema_ver      SMALLINT NOT NULL,

    -- Soil moisture measurements

    soil_pct_10     REAL,
    soil_ma_10      REAL,
    soil_pct_25     REAL,
    soil_ma_25      REAL,
    soil_pct_40     REAL,
    soil_ma_40      REAL,

    -- Wind measurements

    wind_ms         REAL,
    wind_gust       REAL,
    wind_dir        SMALLINT,

    -- Battery and enclosure

    vbat            REAL,
    box_temp        REAL,
    box_rh          REAL,

    -- Sensor validity

    flags           SMALLINT NOT NULL,

    -- Device health

    dev_fw              TEXT,
    dev_flash_pct       SMALLINT,
    dev_pending         BIGINT,
    dev_missed_total    BIGINT,
    dev_wr_retry_total  BIGINT,
    dev_rtc_osf         BOOLEAN,
    dev_reset           TEXT,
    dev_prev_sess_s     BIGINT,
    dev_prev_fail       TEXT,
    dev_fail_streak     BIGINT,
    dev_prev_rssi       SMALLINT,

    -- Original JSON object for auditing

    raw             JSONB NOT NULL
);

CREATE INDEX samples_station_ts
ON public.samples (
    station_id,
    ts DESC
);

-- =====================================================
-- TABLE: DEVICE EVENTS
-- =====================================================

CREATE TABLE public.device_events (

    id              BIGSERIAL PRIMARY KEY,
    station_id      TEXT NOT NULL,
    ts              TIMESTAMPTZ,
    received_at     TIMESTAMPTZ NOT NULL DEFAULT now(),
    event           TEXT NOT NULL,
    detail          TEXT,
    raw             JSONB NOT NULL
);

CREATE INDEX device_events_station_ts
ON public.device_events (
    station_id,
    received_at DESC
);

-- =====================================================
-- TABLE DOCUMENTATION
-- =====================================================

COMMENT ON TABLE public.samples IS
'Fixed Station Gambut DATA records';

COMMENT ON TABLE public.device_events IS
'Fixed Station Gambut STATUS events';

COMMENT ON COLUMN public.samples.ts IS
'Scheduled measurement timestamp from station RTC';

COMMENT ON COLUMN public.samples.received_at IS
'Server reception timestamp';

COMMENT ON COLUMN public.samples.flags IS
'Sensor validity bitmask; set bits indicate invalid channels';

COMMENT ON COLUMN public.samples.raw IS
'Original decoded DATA JSON object';

COMMENT ON COLUMN public.device_events.ts IS
'Device event timestamp; nullable when RTC is invalid';

COMMENT ON COLUMN public.device_events.raw IS
'Original decoded STATUS JSON object';
