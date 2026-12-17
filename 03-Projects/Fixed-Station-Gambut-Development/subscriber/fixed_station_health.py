"""Fixed Station Gambut device health and STATUS validation."""

from subscriber.fixed_station_contract import (
    SCHEMA_VERSION,
    validate_station_id,
    parse_ingress_topic,
)

from subscriber.fixed_station_timestamp import (
    validate_status_timestamp,
)


RESET_REASONS = frozenset({
    "POWER_ON",
    "RTC_ALARM",
    "WDT",
    "BROWNOUT",
})

FAILURE_STAGES = frozenset({
    "none",
    "power",
    "sim",
    "registration",
    "gprs",
    "mqtt",
    "publish",
    "ack",
    "deadline",
})

STATUS_EVENTS = frozenset({
    "BOOT",
    "CYCLE_MISSED",
    "STORAGE_FAULT",
    "RTC_FAULT",
    "RTC_RECOVERED",
    "SESSION_ABORT",
})

COUNTER_FIELDS = (
    "pending",
    "missed_total",
    "wr_retry_total",
    "prev_sess_s",
    "fail_streak",
)

REQUIRED_DEV_FIELDS = (
    "fw",
    "flash_pct",
    "pending",
    "missed_total",
    "wr_retry_total",
    "rtc_osf",
    "reset",
    "prev_sess_s",
    "prev_rssi",
    "prev_fail",
    "fail_streak",
)


def validate_nonnegative_integer(value, field):
    if type(value) is not int or value < 0:
        raise ValueError(
            f"{field} must be a nonnegative integer"
        )


def validate_flash_percentage(value):
    if type(value) is not int or not 0 <= value <= 100:
        raise ValueError("Invalid flash percentage")


def validate_enum(value, allowed, field):
    if not isinstance(value, str) or value not in allowed:
        raise ValueError(f"Invalid {field}")


def validate_device_health(payload):
    """Validate the dev block attached to a DATA record."""

    if not isinstance(payload, dict):
        raise ValueError("Payload must be an object")

    dev = payload.get("dev")

    if not isinstance(dev, dict):
        raise ValueError("Missing or invalid dev block")

    for field in REQUIRED_DEV_FIELDS:
        if field not in dev:
            raise ValueError(f"Missing dev field: {field}")

    if (
        not isinstance(dev["fw"], str)
        or not dev["fw"].strip()
    ):
        raise ValueError("Invalid firmware version")

    validate_flash_percentage(dev["flash_pct"])

    for field in COUNTER_FIELDS:
        validate_nonnegative_integer(
            dev[field],
            field,
        )

    if (
        type(dev["rtc_osf"]) is not int
        or dev["rtc_osf"] not in (0, 1)
    ):
        raise ValueError("Invalid RTC OSF")

    validate_enum(
        dev["reset"],
        RESET_REASONS,
        "reset reason",
    )

    validate_enum(
        dev["prev_fail"],
        FAILURE_STAGES,
        "failure stage",
    )

    rssi = dev["prev_rssi"]

    if (
        type(rssi) is not int
        or not (0 <= rssi <= 31 or rssi == 99)
    ):
        raise ValueError("Invalid previous RSSI")

    return dev.copy()


def validate_status_payload(topic, payload):
    """Validate a standalone STATUS event."""

    if not isinstance(payload, dict):
        raise ValueError("STATUS payload must be an object")

    station_id, message_type = parse_ingress_topic(topic)

    if message_type != "status":
        raise ValueError("Expected STATUS topic")

    for field in ("v", "st", "ts", "event"):
        if field not in payload:
            raise ValueError(
                f"Missing STATUS field: {field}"
            )

    if (
        type(payload["v"]) is not int
        or payload["v"] != SCHEMA_VERSION
    ):
        raise ValueError("Unsupported schema version")

    payload_station = validate_station_id(payload["st"])

    if payload_station != station_id:
        raise ValueError("Topic and payload station mismatch")

    timestamp = validate_status_timestamp(payload)

    validate_enum(
        payload["event"],
        STATUS_EVENTS,
        "STATUS event",
    )

    detail = payload.get("detail")

    if detail is not None and not isinstance(detail, str):
        raise ValueError("Invalid STATUS detail")

    flash_pct = payload.get("flash_pct")

    if "flash_pct" in payload:
        validate_flash_percentage(flash_pct)

    return {
        "station_id": station_id,
        "timestamp": timestamp,
        "event": payload["event"],
        "detail": detail,
        "flash_pct": flash_pct,
    }
