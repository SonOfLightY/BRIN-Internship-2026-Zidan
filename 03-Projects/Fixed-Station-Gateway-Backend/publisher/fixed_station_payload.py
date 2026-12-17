"""Fixed Station Gambut example payload - Contract Draft v0.2."""

import json

from subscriber.fixed_station_contract import SCHEMA_VERSION


def build_example_payload():
    """Return a fresh dummy payload based on the contract example."""

    return {
        "v": SCHEMA_VERSION,
        "st": "FS-GBT-TEST-01",
        "sid": "FS-GBT-TEST-01-000412",
        "seq": 412,
        "ts": "2026-12-03T01:00:00Z",
        "soil": [
            {
                "d": 10,
                "pct": 47.2,
                "ma": 11.9,
            }
        ],
        "wind": {
            "ms": 2.8,
            "gust": 4.1,
            "dir": 225,
        },
        "bat": 12.6,
        "box": {
            "t": 34.1,
            "rh": 78,
        },
        "flags": 0,
        "dev": {
            "fw": "0.1.0",
            "flash_pct": 42,
            "pending": 3,
            "missed_total": 1,
            "wr_retry_total": 0,
            "rtc_osf": 0,
            "reset": "RTC_ALARM",
            "prev_sess_s": 96,
            "prev_rssi": 18,
            "prev_fail": "none",
            "fail_streak": 0,
        },
    }


def encode_payload(payload):
    """Serialize a payload into compact UTF-8 JSON bytes."""

    if not isinstance(payload, dict):
        raise ValueError("Payload must be a JSON object")

    return json.dumps(
        payload,
        separators=(",", ":"),
        ensure_ascii=False,
        allow_nan=False,
    ).encode("utf-8")
