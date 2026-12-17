"""Fixed Station PostgreSQL integration checkpoint.

This script intentionally commits dummy records to Development.
Run only against empty samples and device_events tables.
"""

from copy import deepcopy
from datetime import datetime, timezone, timedelta

from psycopg.errors import (
    CheckViolation,
    InsufficientPrivilege,
)

from publisher.fixed_station_payload import (
    build_example_payload,
    encode_payload,
)

from publisher.measure_fixed_station_payload import (
    build_scenarios,
)

from subscriber.database import get_db_connection

from subscriber.fixed_station_identity import build_sample_id

from subscriber.fixed_station_mapping import map_ingress_message

from subscriber.fixed_station_storage import (
    store_mapped_message,
    SampleConflictError,
)


STATION = "FS-GBT-DBTEST-01"

RECEIVED_AT = datetime.now(timezone.utc)


def verify_connection(cur):
    cur.execute(
        "SELECT current_database(), current_user"
    )

    database, user = cur.fetchone()

    assert database == "fixed_station_dev"
    assert user == "fixed_station_ingest_dev"

    cur.execute("SHOW transaction_isolation")

    assert cur.fetchone()[0] == "read committed"


def count_records(cur):
    cur.execute(
        """
        SELECT
            (SELECT COUNT(*) FROM public.samples),
            (SELECT COUNT(*) FROM public.device_events),
            (SELECT COUNT(*) FROM public.telemetry_messages),
            (SELECT COUNT(*) FROM public.sensor_readings)
        """
    )

    return cur.fetchone()


def prepare_sample(payload, sequence):
    payload = deepcopy(payload)

    payload["st"] = STATION
    payload["seq"] = sequence

    payload["sid"] = build_sample_id(
        STATION,
        sequence,
    )

    return payload


def map_payload(payload, kind, received_at=RECEIVED_AT):
    topic = f"fs/{STATION}/{kind}"

    return map_ingress_message(
        topic,
        encode_payload(payload),
        received_at,
    )


def expect_db_rejection(
    conn, operation, error_type, label
):
    try:
        with conn.transaction():
            operation()

    except error_type:
        print(f"[PASS] {label}")

    else:
        raise RuntimeError(
            f"Unexpected acceptance: {label}"
        )


def main():
    normal = prepare_sample(
        build_example_payload(),
        412,
    )

    wind_failure = prepare_sample(normal, 413)

    wind_failure["wind"] = {
        "ms": None,
        "gust": None,
        "dir": None,
    }

    wind_failure["flags"] = 24

    del wind_failure["box"]

    scenarios = {
        name: payload
        for name, kind, payload in build_scenarios()
    }

    stress = prepare_sample(
        scenarios["Large counters stress test"],
        999999,
    )

    status_cycle = deepcopy(
        scenarios["STATUS cycle missed"]
    )

    status_rtc = deepcopy(
        scenarios["STATUS RTC fault"]
    )

    status_cycle["st"] = STATION
    status_rtc["st"] = STATION

    print("=== TRANSACTION 1: INITIAL STORAGE ===")

    with get_db_connection() as conn:
        with conn.cursor() as cur:

            verify_connection(cur)

            before = count_records(cur)

            print("Initial counts:", before)

            if before != (0, 0, 72, 144):
                raise RuntimeError(
                    "Unexpected database baseline. Stop test."
                )

            for payload in (
                normal, wind_failure, stress
            ):
                result = store_mapped_message(
                    cur,
                    map_payload(payload, "data"),
                )

                assert result["outcome"] == "inserted"

                print(
                    "[PASS] Inserted:",
                    result["sample_id"],
                )

            for payload in (
                status_cycle, status_rtc
            ):
                result = store_mapped_message(
                    cur,
                    map_payload(payload, "status"),
                )

                assert (
                    result["outcome"]
                    == "event_inserted"
                )

                print(
                    "[PASS] Event inserted:",
                    payload["event"],
                    result["event_id"],
                )

            # Bypass Python sensor validation intentionally.
            # Verify that PostgreSQL rejects inconsistent flags.

            invalid = map_payload(
                prepare_sample(normal, 415),
                "data",
            )

            invalid["values"]["flags"] = 8

            expect_db_rejection(
                conn,
                lambda: store_mapped_message(cur, invalid),
                CheckViolation,
                "Database rejected inconsistent flags",
            )

            expect_db_rejection(
                conn,
                lambda: cur.execute(
                    "UPDATE public.samples "
                    "SET flags = flags WHERE FALSE"
                ),
                InsufficientPrivilege,
                "UPDATE permission denied",
            )

            expect_db_rejection(
                conn,
                lambda: cur.execute(
                    "DELETE FROM public.samples WHERE FALSE"
                ),
                InsufficientPrivilege,
                "DELETE permission denied",
            )

            assert count_records(cur) == (
                3, 2, 72, 144
            )

    print("[PASS] Initial transaction committed")

    print("\n=== TRANSACTION 2: RETRANSMISSION ===")

    with get_db_connection() as conn:
        with conn.cursor() as cur:

            verify_connection(cur)

            duplicate = store_mapped_message(
                cur,
                map_payload(
                    normal,
                    "data",
                    RECEIVED_AT + timedelta(seconds=60),
                ),
            )

            assert (
                duplicate["outcome"] == "duplicate"
            )

            print(
                "[PASS] Duplicate detected:",
                duplicate["sample_id"],
            )

            conflict = deepcopy(normal)
            conflict["bat"] = 13.2

            try:
                with conn.transaction():
                    store_mapped_message(
                        cur,
                        map_payload(conflict, "data"),
                    )

            except SampleConflictError as error:
                print("[PASS]", error)

            else:
                raise RuntimeError(
                    "Sample conflict was not rejected"
                )

            cur.execute(
                """
                SELECT
                    vbat,
                    received_at,
                    raw = %s::jsonb
                FROM public.samples
                WHERE sample_id = %s
                """,
                (
                    encode_payload(normal).decode("utf-8"),
                    normal["sid"],
                ),
            )

            voltage, received_at, raw_matches = cur.fetchone()

            assert abs(voltage - 12.6) < 0.0001
            assert received_at == RECEIVED_AT
            assert raw_matches is True

            print(
                "[PASS] Original sample preserved"
            )

    print("\n=== TRANSACTION 3: DATABASE READBACK ===")

    with get_db_connection() as conn:
        with conn.cursor() as cur:

            verify_connection(cur)

            cur.execute(
                """
                SELECT
                    wind_ms,
                    wind_gust,
                    wind_dir,
                    box_temp,
                    box_rh,
                    flags
                FROM public.samples
                WHERE sample_id = %s
                """,
                (wind_failure["sid"],),
            )

            result = cur.fetchone()

            assert result == (
                None, None, None,
                None, None, 24,
            )

            print(
                "[PASS] SQL NULL values verified:",
                result,
            )

            cur.execute(
                """
                SELECT
                    dev_missed_total,
                    dev_wr_retry_total
                FROM public.samples
                WHERE sample_id = %s
                """,
                (stress["sid"],),
            )

            counters = cur.fetchone()

            assert counters == (
                4294967295,
                4294967295,
            )

            print(
                "[PASS] BIGINT counters verified:",
                counters,
            )

            cur.execute(
                """
                SELECT ts
                FROM public.device_events
                WHERE station_id = %s
                AND event = 'RTC_FAULT'
                """,
                (STATION,),
            )

            assert cur.fetchone() == (None,)

            print(
                "[PASS] RTC event timestamp is SQL NULL"
            )

            after = count_records(cur)

            assert after == (3, 2, 72, 144)

            print("\n=== FINAL DATABASE COUNTS ===")

            print("Samples         :", after[0])
            print("Device events   :", after[1])
            print("Legacy messages :", after[2])
            print("Legacy readings :", after[3])

    print("\n[PASS] Storage integration checkpoint")


if __name__ == "__main__":
    main()
