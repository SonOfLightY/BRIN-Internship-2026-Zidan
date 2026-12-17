"""Integrated Fixed Station Gambut ingress validation."""

import json
import math

from subscriber.fixed_station_contract import parse_ingress_topic

from subscriber.fixed_station_identity import validate_sample_identity

from subscriber.fixed_station_timestamp import validate_data_timestamp

from subscriber.fixed_station_sensors import validate_sensor_payload

from subscriber.fixed_station_health import (
    validate_device_health,
    validate_status_payload,
)


def reject_duplicate_keys(pairs):
    result = {}

    for key, value in pairs:
        if key in result:
            raise ValueError(f"Duplicate JSON key: {key}")

        result[key] = value

    return result


def reject_nonstandard_constant(value):
    raise ValueError(f"Invalid JSON constant: {value}")


def parse_finite_float(value):
    number = float(value)

    if not math.isfinite(number):
        raise ValueError("Non-finite JSON number")

    return number


def validate_json_strings(value):
    """Reject strings incompatible with UTF-8 or PostgreSQL JSONB."""

    if isinstance(value, str):
        if "\x00" in value:
            raise ValueError("Null character in JSON string")

        value.encode("utf-8")

    elif isinstance(value, dict):
        for key, item in value.items():
            validate_json_strings(key)
            validate_json_strings(item)

    elif isinstance(value, list):
        for item in value:
            validate_json_strings(item)


def decode_payload(raw_payload):
    """Decode incoming MQTT payload as a strict JSON object."""

    if not isinstance(raw_payload, bytes):
        raise ValueError("MQTT payload must be bytes")

    try:
        payload = json.loads(
            raw_payload.decode("utf-8"),
            object_pairs_hook=reject_duplicate_keys,
            parse_constant=reject_nonstandard_constant,
            parse_float=parse_finite_float,
        )

        validate_json_strings(payload)

    except (UnicodeError, json.JSONDecodeError, RecursionError) as error:
        raise ValueError("Invalid JSON payload") from error

    if not isinstance(payload, dict):
        raise ValueError("Payload must be a JSON object")

    return payload


def validate_ingress_message(topic, raw_payload):
    """Validate and route an incoming DATA or STATUS message."""

    station_id, message_type = parse_ingress_topic(topic)

    payload = decode_payload(raw_payload)

    if message_type == "data":

        identity = validate_sample_identity(topic, payload)

        timestamp = validate_data_timestamp(payload)

        flags = validate_sensor_payload(payload)

        health = validate_device_health(payload)

        return {
            "message_type": "data",
            "station_id": station_id,
            "sample_id": identity["sample_id"],
            "sequence": identity["sequence"],
            "timestamp": timestamp,
            "flags": flags,
            "device_health": health,
            "raw_payload": payload,
        }

    result = validate_status_payload(topic, payload)

    return {
        "message_type": "status",
        **result,
        "raw_payload": payload,
    }
