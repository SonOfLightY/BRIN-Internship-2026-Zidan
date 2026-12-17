"""Measure Fixed Station Gambut JSON payload sizes."""

import json

from copy import deepcopy

from publisher.fixed_station_payload import (
    build_example_payload,
    encode_payload,
)

from subscriber.fixed_station_contract import (
    build_data_topic,
    build_status_topic,
)

from subscriber.fixed_station_identity import (
    build_sample_id,
    validate_sample_identity,
)

from subscriber.fixed_station_timestamp import (
    validate_data_timestamp,
)

from subscriber.fixed_station_sensors import (
    validate_sensor_payload,
)

from subscriber.fixed_station_health import (
    validate_device_health,
    validate_status_payload,
)


TARGET_BYTES = 500


def build_scenarios():
    base = build_example_payload()

    no_box = deepcopy(base)
    del no_box["box"]

    three_soil = deepcopy(base)
    three_soil["soil"].extend([
        {"d": 25, "pct": 52.3, "ma": 12.4},
        {"d": 40, "pct": 61.7, "ma": 13.9},
    ])

    three_no_box = deepcopy(three_soil)
    del three_no_box["box"]

    wind_failure = deepcopy(three_soil)
    wind_failure["wind"] = {
        "ms": None,
        "gust": None,
        "dir": None,
    }
    wind_failure["flags"] = 24

    stress = deepcopy(three_soil)

    stress["seq"] = 999999

    stress["sid"] = build_sample_id(
        stress["st"],
        stress["seq"],
    )

    stress["dev"].update({
        "fw": "0.12.345",
        "flash_pct": 100,
        "pending": 10000,
        "missed_total": 4294967295,
        "wr_retry_total": 4294967295,
        "prev_sess_s": 3599,
        "prev_rssi": 99,
        "prev_fail": "registration",
        "fail_streak": 12345,
    })

    status = {
        "v": 1,
        "st": base["st"],
        "ts": "2026-12-03T01:05:10Z",
        "event": "CYCLE_MISSED",
        "detail": "no_safe_slot",
        "flash_pct": 97,
    }

    rtc_fault = deepcopy(status)
    rtc_fault.update({
        "ts": None,
        "event": "RTC_FAULT",
        "detail": "osf",
    })

    ack = {
        "sid": base["sid"],
        "ok": True,
    }

    duplicate_ack = {
        "sid": base["sid"],
        "ok": True,
        "dup": True,
    }

    negative_ack = {
        "sid": base["sid"],
        "ok": False,
        "reason": "invalid_schema",
    }

    return [
        ("1 soil + box", "DATA", base),
        ("1 soil without box", "DATA", no_box),
        ("3 soil + box", "DATA", three_soil),
        ("3 soil without box", "DATA", three_no_box),
        ("3 soil + wind failure", "DATA", wind_failure),
        ("Large counters stress test", "DATA", stress),
        ("STATUS cycle missed", "STATUS", status),
        ("STATUS RTC fault", "STATUS", rtc_fault),
        ("ACK success", "ACK", ack),
        ("ACK duplicate", "ACK", duplicate_ack),
        ("Negative ACK", "ACK", negative_ack),
    ]


def validate_scenario(kind, payload):
    if kind == "DATA":
        topic = build_data_topic(payload["st"])

        validate_sample_identity(topic, payload)
        validate_data_timestamp(payload)
        validate_sensor_payload(payload)
        validate_device_health(payload)

    elif kind == "STATUS":
        topic = build_status_topic(payload["st"])
        validate_status_payload(topic, payload)


def main():
    print("=== FIXED STATION PAYLOAD SIZE MEASUREMENT ===")
    print("Target: below 500 bytes")
    print()

    print(
        f"{'Scenario':<30}"
        f"{'Readable':>10}"
        f"{'Compact':>10}"
        f"{'Saving':>10}"
        f"{'Target':>14}"
    )

    print("-" * 74)

    within_target = 0
    above_target = 0

    scenarios = build_scenarios()

    for name, kind, payload in scenarios:

        validate_scenario(kind, payload)

        readable = json.dumps(
            payload,
            indent=4,
            ensure_ascii=False,
            allow_nan=False,
        ).encode("utf-8")

        compact = encode_payload(payload)

        readable_size = len(readable)
        compact_size = len(compact)

        if json.loads(compact) != payload:
            raise RuntimeError("JSON round-trip failed")

        saving = (
            1 - compact_size / readable_size
        ) * 100

        if compact_size < TARGET_BYTES:
            target = "WITHIN"
            within_target += 1
        else:
            target = "EXCEEDED"
            above_target += 1

        print(
            f"{name:<30}"
            f"{readable_size:>10}"
            f"{compact_size:>10}"
            f"{saving:>9.1f}%"
            f"{target:>14}"
        )

    print("-" * 74)

    print("Total scenarios :", len(scenarios))
    print("Within target   :", within_target)
    print("Exceeded target :", above_target)

    print()
    print("[PASS] Payload size measurement completed")
    print("[PASS] DATA and STATUS validation completed")
    print("[PASS] JSON round-trip verification completed")

    print()
    print("[INFO] ACK examples measured, not transmitted")
    print("[INFO] MQTT and network overhead excluded")


if __name__ == "__main__":
    main()
