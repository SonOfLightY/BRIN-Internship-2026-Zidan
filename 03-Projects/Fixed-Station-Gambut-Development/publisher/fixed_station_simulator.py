"""Fixed Station Gambut Development simulator."""

import argparse
import json
import os
import sqlite3

from contextlib import closing
from pathlib import Path

from publisher.fixed_station_payload import (
    build_example_payload,
    encode_payload,
)

from subscriber.fixed_station_identity import build_sample_id

from subscriber.fixed_station_timestamp import parse_utc_timestamp

from subscriber.fixed_station_validator import validate_ingress_message


STATION_ID = "FS-GBT-SIM-01"

DATA_TOPIC = f"fs/{STATION_ID}/data"
ACK_TOPIC = f"fs/{STATION_ID}/ack"

QUEUE_PATH = (
    Path(os.environ["LOCALAPPDATA"])
    / "Fixed-Station-Gateway-Backend-Dev"
    / "simulator"
    / "station_queue.sqlite3"
)


def open_queue():

    QUEUE_PATH.parent.mkdir(
        parents=True,
        exist_ok=True,
    )

    conn = sqlite3.connect(QUEUE_PATH)

    conn.execute("""
        CREATE TABLE IF NOT EXISTS local_queue (
            seq INTEGER PRIMARY KEY,
            sample_id TEXT NOT NULL UNIQUE,
            ts TEXT NOT NULL UNIQUE,
            payload BLOB NOT NULL,
            state TEXT NOT NULL DEFAULT 'PENDING'
                CHECK (state IN ('PENDING', 'RETIRED'))
        )
    """)

    conn.commit()

    return conn


def generate_sample(sequence, timestamp, pending, missed_total=None):

    payload = build_example_payload()

    payload["st"] = STATION_ID

    payload["seq"] = sequence

    payload["sid"] = build_sample_id(
        STATION_ID,
        sequence,
    )

    payload["ts"] = timestamp

    payload["soil"] = [
        {
            "d": 10,
            "pct": round(47.2 + sequence % 10 * 0.3, 1),
            "ma": 11.9,
        },
        {
            "d": 25,
            "pct": round(52.3 + sequence % 10 * 0.2, 1),
            "ma": 12.4,
        },
        {
            "d": 40,
            "pct": round(61.7 + sequence % 10 * 0.1, 1),
            "ma": 13.9,
        },
    ]

    payload["wind"] = {
        "ms": round(2.8 + sequence % 5 * 0.2, 1),
        "gust": round(4.1 + sequence % 5 * 0.3, 1),
        "dir": (225 + sequence * 10) % 360,
    }

    payload["bat"] = round(
        12.6 - sequence % 5 * 0.1,
        1,
    )

    payload["dev"]["pending"] = pending

    if missed_total is not None:
        payload["dev"]["missed_total"] = missed_total

    encoded = encode_payload(payload)

    validate_ingress_message(
        DATA_TOPIC,
        encoded,
    )

    return payload, encoded


def enqueue_sample(slot):

    timestamp = parse_utc_timestamp(slot)

    if timestamp.minute or timestamp.second:
        raise ValueError(
            "Measurement timestamp must use an hourly slot"
        )

    slot = timestamp.strftime("%Y-%m-%dT%H:%M:%SZ")

    with closing(open_queue()) as conn:

        with conn:

            conn.execute("BEGIN IMMEDIATE")

            existing = conn.execute(
                """
                SELECT sample_id
                FROM local_queue
                WHERE ts = ?
                """,
                (slot,),
            ).fetchone()

            if existing is not None:

                print("[INFO] Sample already exists:", existing[0])

                return

            sequence = conn.execute("""
                SELECT COALESCE(MAX(seq), 0) + 1
                FROM local_queue
            """).fetchone()[0]

            pending = conn.execute("""
                SELECT COUNT(*)
                FROM local_queue
                WHERE state = 'PENDING'
            """).fetchone()[0]

            previous = conn.execute("""
                SELECT payload
                FROM local_queue
                ORDER BY seq DESC
                LIMIT 1
            """).fetchone()

            missed_total = None

            if previous is not None:
                previous_payload = json.loads(previous[0])
                missed_total = previous_payload["dev"]["missed_total"]

            payload, encoded = generate_sample(
                sequence,
                slot,
                pending + 1,
                missed_total=missed_total,
            )

            conn.execute("""
                INSERT INTO local_queue (
                    seq,
                    sample_id,
                    ts,
                    payload,
                    state
                )
                VALUES (?, ?, ?, ?, 'PENDING')
            """, (
                sequence,
                payload["sid"],
                slot,
                encoded,
            ))

    print("[PASS] Sample stored in local queue")
    print("Sample ID:", payload["sid"])
    print("Timestamp:", slot)
    print("Bytes:", len(encoded))
    print("State: PENDING")


def show_queue():

    with closing(open_queue()) as conn:

        rows = conn.execute("""
            SELECT
                seq,
                sample_id,
                ts,
                state,
                length(payload)
            FROM local_queue
            ORDER BY seq
        """).fetchall()

    print("=== FIXED STATION SIMULATOR ===")
    print("Station:", STATION_ID)
    print("Queue file:", QUEUE_PATH)

    for seq, sid, ts, state, size in rows:

        print(
            f"{seq:06d} | {sid} | "
            f"{ts} | {state} | {size} bytes"
        )

    pending = sum(
        row[3] == "PENDING" for row in rows
    )

    retired = sum(
        row[3] == "RETIRED" for row in rows
    )

    print("Total records:", len(rows))
    print("Pending:", pending)
    print("Retired:", retired)


def main():

    parser = argparse.ArgumentParser()

    commands = parser.add_subparsers(
        dest="command",
        required=True,
    )

    enqueue = commands.add_parser("enqueue")

    enqueue.add_argument(
        "--slot",
        required=True,
    )

    commands.add_parser("show")

    args = parser.parse_args()

    if args.command == "enqueue":
        enqueue_sample(args.slot)

    elif args.command == "show":
        show_queue()


if __name__ == "__main__":
    main()
