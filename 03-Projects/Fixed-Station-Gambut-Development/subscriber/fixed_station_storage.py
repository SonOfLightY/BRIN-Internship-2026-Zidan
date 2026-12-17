"""Fixed Station Gambut PostgreSQL storage operations."""

from psycopg import sql
from psycopg.types.json import Jsonb


class SampleConflictError(Exception):
    """The same sample ID contains different payload data."""


SAMPLE_COLUMNS = (
    "sample_id", "station_id", "seq",
    "ts", "received_at", "schema_ver",
    "soil_pct_10", "soil_ma_10",
    "soil_pct_25", "soil_ma_25",
    "soil_pct_40", "soil_ma_40",
    "wind_ms", "wind_gust", "wind_dir",
    "vbat", "box_temp", "box_rh", "flags",
    "dev_fw", "dev_flash_pct",
    "dev_pending", "dev_missed_total",
    "dev_wr_retry_total", "dev_rtc_osf",
    "dev_reset", "dev_prev_sess_s",
    "dev_prev_fail", "dev_fail_streak",
    "dev_prev_rssi", "raw",
)

EVENT_COLUMNS = (
    "station_id", "ts", "received_at",
    "event", "detail", "raw",
)


def build_insert_statement(table, columns):
    return sql.SQL(
        "INSERT INTO public.{} ({}) VALUES ({})"
    ).format(
        sql.Identifier(table),
        sql.SQL(", ").join(
            sql.Identifier(column)
            for column in columns
        ),
        sql.SQL(", ").join(
            sql.Placeholder()
            for column in columns
        ),
    )


def build_parameters(values, columns):
    if set(values) != set(columns):
        raise ValueError("Unexpected SQL mapping columns")

    return tuple(
        Jsonb(values[column])
        if column == "raw"
        else values[column]
        for column in columns
    )


def store_sample(cur, values):
    """Insert a sample or verify an existing sample."""

    statement = build_insert_statement(
        "samples",
        SAMPLE_COLUMNS,
    )

    statement += sql.SQL(
        " ON CONFLICT (sample_id) DO NOTHING"
        " RETURNING sample_id"
    )

    cur.execute(
        statement,
        build_parameters(values, SAMPLE_COLUMNS),
    )

    inserted = cur.fetchone()

    if inserted is not None:
        return {
            "outcome": "inserted",
            "sample_id": inserted[0],
        }

    cur.execute(
        """
        SELECT raw = %s::jsonb
        FROM public.samples
        WHERE sample_id = %s
        """,
        (
            Jsonb(values["raw"]),
            values["sample_id"],
        ),
    )

    existing = cur.fetchone()

    if existing is None:
        raise RuntimeError(
            "Conflicting sample could not be retrieved"
        )

    if existing[0] is True:
        return {
            "outcome": "duplicate",
            "sample_id": values["sample_id"],
        }

    raise SampleConflictError(
        f"Sample ID conflict: {values['sample_id']}"
    )


def store_device_event(cur, values):
    """Insert a standalone STATUS event."""

    statement = build_insert_statement(
        "device_events",
        EVENT_COLUMNS,
    )

    statement += sql.SQL(" RETURNING id")

    cur.execute(
        statement,
        build_parameters(values, EVENT_COLUMNS),
    )

    return {
        "outcome": "event_inserted",
        "event_id": cur.fetchone()[0],
    }


def store_mapped_message(cur, mapped):
    """Store a mapped message without committing the transaction."""

    table = mapped["table"]

    if table == "samples":
        return store_sample(
            cur,
            mapped["values"],
        )

    if table == "device_events":
        return store_device_event(
            cur,
            mapped["values"],
        )

    raise ValueError("Unsupported storage target")
