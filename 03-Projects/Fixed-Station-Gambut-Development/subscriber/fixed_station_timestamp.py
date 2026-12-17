"""Fixed Station Gambut UTC timestamp validation."""

import re
from datetime import datetime, timezone


UTC_TIMESTAMP_PATTERN = re.compile(
    r"[0-9]{4}-[0-9]{2}-[0-9]{2}"
    r"T[0-9]{2}:[0-9]{2}:[0-9]{2}"
    r"(?:Z|\+00:00)"
)


def parse_utc_timestamp(value):
    """Parse an explicit UTC timestamp."""

    if not isinstance(value, str):
        raise ValueError("Timestamp must be a string")

    if UTC_TIMESTAMP_PATTERN.fullmatch(value) is None:
        raise ValueError("Invalid UTC timestamp format")

    try:
        parsed = datetime.fromisoformat(
            value.replace("Z", "+00:00")
        )
    except ValueError as error:
        raise ValueError("Invalid calendar timestamp") from error

    return parsed.astimezone(timezone.utc)


def validate_data_timestamp(payload):
    """Validate the scheduled hourly measurement slot."""

    if not isinstance(payload, dict):
        raise ValueError("Payload must be a JSON object")

    if "ts" not in payload:
        raise ValueError("Missing DATA timestamp")

    timestamp = parse_utc_timestamp(payload["ts"])

    if (
        timestamp.minute != 0
        or timestamp.second != 0
        or timestamp.microsecond != 0
    ):
        raise ValueError("DATA timestamp must match an hourly slot")

    return timestamp


def validate_status_timestamp(payload):
    """Validate an event timestamp, allowing explicit null."""

    if not isinstance(payload, dict):
        raise ValueError("Payload must be a JSON object")

    if "ts" not in payload:
        raise ValueError("Missing STATUS timestamp")

    if payload["ts"] is None:
        return None

    return parse_utc_timestamp(payload["ts"])
