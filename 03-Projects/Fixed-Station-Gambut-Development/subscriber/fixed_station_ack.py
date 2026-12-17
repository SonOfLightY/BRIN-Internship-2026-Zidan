"""Application ACK contract for Fixed Station Gambut."""

import json

from subscriber.fixed_station_contract import (
    build_ack_topic,
    MQTT_QOS,
    MQTT_RETAIN,
)

from subscriber.fixed_station_identity import (
    build_sample_id,
)


def build_success_ack(result):
    """Build an ACK from a successfully committed DATA result."""

    if not isinstance(result, dict):
        raise ValueError("Invalid processing result")

    if result.get("message_type") != "data":
        raise ValueError("Application ACK requires DATA")

    outcome = result.get("outcome")

    if outcome not in ("inserted", "duplicate"):
        raise ValueError("Unsupported ACK outcome")

    station_id = result.get("station_id")
    sample_id = result.get("sample_id")

    topic = build_ack_topic(station_id)

    if not isinstance(sample_id, str):
        raise ValueError("Invalid sample ID")

    prefix, separator, suffix = sample_id.rpartition("-")

    if (
        not separator
        or prefix != station_id
        or len(suffix) != 6
        or not suffix.isascii()
        or not suffix.isdigit()
    ):
        raise ValueError("Invalid ACK sample identity")

    if sample_id != build_sample_id(
        station_id,
        int(suffix),
    ):
        raise ValueError("Sample ID mismatch")

    payload = {
        "sid": sample_id,
        "ok": True,
    }

    if outcome == "duplicate":
        payload["dup"] = True

    encoded = json.dumps(
        payload,
        separators=(",", ":"),
        ensure_ascii=False,
        allow_nan=False,
    ).encode("utf-8")

    return {
        "topic": topic,
        "payload": encoded,
        "qos": MQTT_QOS,
        "retain": MQTT_RETAIN,
    }
