-- Fixed Station Gambut - Development Migration 002
-- Database constraints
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

-- =====================================================
-- SAMPLES: IDENTITY AND METADATA
-- =====================================================

ALTER TABLE public.samples

    ADD CONSTRAINT samples_identity_check
    CHECK (
        station_id <> ''
        AND station_id !~ '[/+#]'
        AND seq BETWEEN 0 AND 999999
        AND sample_id = station_id || '-' ||
            lpad(seq::text, 6, '0')
    ),

    ADD CONSTRAINT samples_schema_version_check
    CHECK (schema_ver = 1),

    ADD CONSTRAINT samples_timestamp_check
    CHECK (
        isfinite(ts)
        AND ts = date_trunc('hour', ts, 'UTC')
    ),

    ADD CONSTRAINT samples_received_at_check
    CHECK (isfinite(received_at)),

    ADD CONSTRAINT samples_flags_check
    CHECK (flags BETWEEN 0 AND 127);

-- =====================================================
-- SAMPLES: SENSOR VALIDITY
-- =====================================================

ALTER TABLE public.samples

    ADD CONSTRAINT samples_wind_speed_check
    CHECK (
        (wind_ms IS NULL) = ((flags & 8) <> 0)
        AND
        (wind_gust IS NULL) = ((flags & 8) <> 0)
    ),

    ADD CONSTRAINT samples_wind_direction_check
    CHECK (
        (wind_dir IS NULL) = ((flags & 16) <> 0)
        AND
        (wind_dir IS NULL OR wind_dir BETWEEN 0 AND 359)
    ),

    ADD CONSTRAINT samples_battery_check
    CHECK (
        (vbat IS NULL) = ((flags & 32) <> 0)
    ),

    ADD CONSTRAINT samples_soil_flags_check
    CHECK (
        ((flags & 1) = 0 OR soil_pct_10 IS NULL)
        AND
        ((flags & 2) = 0 OR soil_pct_25 IS NULL)
        AND
        ((flags & 4) = 0 OR soil_pct_40 IS NULL)
    ),

    ADD CONSTRAINT samples_box_check
    CHECK (
        (
            (flags & 64) <> 0
            AND box_temp IS NULL
            AND box_rh IS NULL
        )
        OR
        (
            (flags & 64) = 0
            AND
            (
                (box_temp IS NULL AND box_rh IS NULL)
                OR
                (box_temp IS NOT NULL AND box_rh IS NOT NULL)
            )
        )
    );

-- =====================================================
-- SAMPLES: DEVICE HEALTH AND RAW JSON
-- =====================================================

ALTER TABLE public.samples

    ADD CONSTRAINT samples_device_health_check
    CHECK (
        dev_flash_pct BETWEEN 0 AND 100
        AND dev_pending >= 0
        AND dev_missed_total >= 0
        AND dev_wr_retry_total >= 0
        AND dev_prev_sess_s >= 0
        AND dev_fail_streak >= 0
        AND (
            dev_prev_rssi BETWEEN 0 AND 31
            OR dev_prev_rssi = 99
        )
    ),

    ADD CONSTRAINT samples_raw_json_check
    CHECK (
        jsonb_typeof(raw) = 'object'
    );

-- =====================================================
-- DEVICE EVENTS
-- =====================================================

ALTER TABLE public.device_events

    ADD CONSTRAINT device_events_identity_check
    CHECK (
        station_id <> ''
        AND station_id !~ '[/+#]'
        AND event <> ''
    ),

    ADD CONSTRAINT device_events_timestamp_check
    CHECK (
        (ts IS NULL OR isfinite(ts))
        AND isfinite(received_at)
    ),

    ADD CONSTRAINT device_events_raw_json_check
    CHECK (
        jsonb_typeof(raw) = 'object'
    );
