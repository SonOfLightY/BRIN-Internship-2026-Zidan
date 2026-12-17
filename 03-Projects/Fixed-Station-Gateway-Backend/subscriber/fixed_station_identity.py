"""Fixed Station Gambut sample identity validation."""

from subscriber.fixed_station_contract import (
    SCHEMA_VERSION,
    validate_station_id,
    parse_ingress_topic,
)

MIN_SEQUENCE = 0
MAX_SEQUENCE = 999999


def validate_sequence(sequence):
    """Validate the sequence representation."""

    if type(sequence) is not int:
        raise ValueError("Sequence must be an integer")

    if not MIN_SEQUENCE <= sequence <= MAX_SEQUENCE:
        raise ValueError("Sequence outside six-digit range")

    return sequence


def build_sample_id(station_id, sequence):
    """Build a deterministic sample ID."""

    station_id = validate_station_id(station_id)
    sequence = validate_sequence(sequence)

    return f"{station_id}-{sequence:06d}"


def validate_sample_identity(topic, payload):
    """Validate DATA topic and payload identity consistency."""

    if not isinstance(payload, dict):
        raise ValueError("Payload must be a JSON object")

    station_id, message_type = parse_ingress_topic(topic)

    if message_type != "data":
        raise ValueError("Expected DATA topic")

    for field in ("v", "st", "sid", "seq"):
        if field not in payload:
            raise ValueError(f"Missing identity field: {field}")

    if (
        type(payload["v"]) is not int
        or payload["v"] != SCHEMA_VERSION
    ):
        raise ValueError("Unsupported schema version")

    payload_station = validate_station_id(payload["st"])

    if payload_station != station_id:
        raise ValueError("Topic and payload station mismatch")

    sequence = validate_sequence(payload["seq"])

    expected_sid = build_sample_id(
        payload_station,
        sequence,
    )

    if payload["sid"] != expected_sid:
        raise ValueError("Sample ID mismatch")

    return {
        "station_id": payload_station,
        "sample_id": expected_sid,
        "sequence": sequence,
    }
