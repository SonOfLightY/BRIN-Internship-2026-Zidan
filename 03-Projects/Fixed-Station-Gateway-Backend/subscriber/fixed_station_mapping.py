"""Map validated Fixed Station messages to PostgreSQL columns."""

import math
import struct

from datetime import datetime, timezone

from subscriber.fixed_station_validator import (
    validate_ingress_message,
)


BIGINT_MAX = 9223372036854775807

COUNTER_FIELDS = (
    "pending",
    "missed_total",
    "wr_retry_total",
    "prev_sess_s",
    "fail_streak",
)


def normalize_received_at(value):
    """Require an explicit timezone-aware server timestamp."""

    if (
        not isinstance(value, datetime)
        or value.utcoffset() is None
    ):
        raise ValueError(
            "received_at must be timezone-aware"
        )

    return value.astimezone(timezone.utc)


def to_pg_real(value):
    """Convert a measurement to PostgreSQL REAL precision."""

    if value is None:
        return None

    try:
        rounded = struct.unpack(
            "!f",
            struct.pack("!f", value),
        )[0]

    except (OverflowError, struct.error) as error:
        raise ValueError(
            "Measurement exceeds PostgreSQL REAL capacity"
        ) from error

    if not math.isfinite(rounded):
        raise ValueError(
            "Measurement exceeds PostgreSQL REAL capacity"
        )

    if value != 0 and rounded == 0:
        raise ValueError(
            "Measurement underflows PostgreSQL REAL"
        )

    return rounded


def validate_bigint_counters(dev):
    """Ensure counters fit PostgreSQL BIGINT."""

    for field in COUNTER_FIELDS:
        value = dev[field]

        if not 0 <= value <= BIGINT_MAX:
            raise ValueError(
                f"dev.{field} exceeds BIGINT capacity"
            )


def map_sample(result, received_at):
    payload = result["raw_payload"]

    dev = result["device_health"]

    validate_bigint_counters(dev)

    soil = {
        item["d"]: item
        for item in payload["soil"]
    }

    box = payload.get("box", {})

    values = {
        "sample_id": result["sample_id"],
        "station_id": result["station_id"],
        "seq": result["sequence"],
        "ts": result["timestamp"],
        "received_at": received_at,
        "schema_ver": payload["v"],

        "soil_pct_10": to_pg_real(
            soil.get(10, {}).get("pct")
        ),
        "soil_ma_10": to_pg_real(
            soil.get(10, {}).get("ma")
        ),

        "soil_pct_25": to_pg_real(
            soil.get(25, {}).get("pct")
        ),
        "soil_ma_25": to_pg_real(
            soil.get(25, {}).get("ma")
        ),

        "soil_pct_40": to_pg_real(
            soil.get(40, {}).get("pct")
        ),
        "soil_ma_40": to_pg_real(
            soil.get(40, {}).get("ma")
        ),

        "wind_ms": to_pg_real(payload["wind"]["ms"]),
        "wind_gust": to_pg_real(payload["wind"]["gust"]),
        "wind_dir": payload["wind"]["dir"],

        "vbat": to_pg_real(payload["bat"]),
        "box_temp": to_pg_real(box.get("t")),
        "box_rh": to_pg_real(box.get("rh")),

        "flags": result["flags"],

        "dev_fw": dev["fw"],
        "dev_flash_pct": dev["flash_pct"],
        "dev_pending": dev["pending"],
        "dev_missed_total": dev["missed_total"],
        "dev_wr_retry_total": dev["wr_retry_total"],
        "dev_rtc_osf": bool(dev["rtc_osf"]),
        "dev_reset": dev["reset"],
        "dev_prev_sess_s": dev["prev_sess_s"],
        "dev_prev_fail": dev["prev_fail"],
        "dev_fail_streak": dev["fail_streak"],
        "dev_prev_rssi": dev["prev_rssi"],

        "raw": payload,
    }

    return {
        "table": "samples",
        "values": values,
    }


def map_device_event(result, received_at):
    return {
        "table": "device_events",
        "values": {
            "station_id": result["station_id"],
            "ts": result["timestamp"],
            "received_at": received_at,
            "event": result["event"],
            "detail": result["detail"],
            "raw": result["raw_payload"],
        },
    }


def map_ingress_message(topic, raw_payload, received_at):
    """Validate an MQTT message and map its database values."""

    received_at = normalize_received_at(received_at)

    result = validate_ingress_message(
        topic,
        raw_payload,
    )

    if result["message_type"] == "data":
        return map_sample(result, received_at)

    return map_device_event(result, received_at)
