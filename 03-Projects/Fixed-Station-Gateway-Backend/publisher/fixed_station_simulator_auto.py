"""Automatic Fixed Station Gambut simulator."""

import argparse
import time

from contextlib import closing
from datetime import datetime, timezone, timedelta

from publisher.fixed_station_simulator import (
    open_queue,
    enqueue_sample,
    show_queue,
)

from publisher.fixed_station_simulator_transport import (
    send_pending,
    get_pending_records,
)


def next_measurement_slot():

    current_hour = datetime.now(timezone.utc).replace(
        minute=0,
        second=0,
        microsecond=0,
    )

    with closing(open_queue()) as conn:

        latest = conn.execute("""
            SELECT MAX(ts)
            FROM local_queue
        """).fetchone()[0]

    if latest is None:
        candidate = current_hour

    else:
        candidate = (
            datetime.fromisoformat(
                latest.replace("Z", "+00:00")
            )
            + timedelta(hours=1)
        )

    if candidate > current_hour:
        return None

    return candidate.strftime("%Y-%m-%dT%H:%M:%SZ")


def run_cycle(number):

    print(f"\n=== SIMULATOR CYCLE {number} ===")

    print(
        "Current UTC:",
        datetime.now(timezone.utc).isoformat()
    )

    slot = next_measurement_slot()

    if slot is not None:

        print("Measurement slot:", slot)

        enqueue_sample(slot)

    else:

        print("[INFO] No new hourly slot available")

    try:

        send_pending()

    except (OSError, RuntimeError) as error:

        print("[WARNING] Transmission failed:", error)

        print(
            "[INFO] Unconfirmed records remain PENDING"
        )

        print(
            "[INFO] Retry will occur in the next cycle"
        )

    print(
        "Remaining pending:",
        len(get_pending_records()),
    )


def main():

    parser = argparse.ArgumentParser()

    parser.add_argument(
        "--cycles",
        type=int,
        default=1,
    )

    parser.add_argument(
        "--interval",
        type=float,
        default=3600,
    )

    args = parser.parse_args()

    if args.cycles < 0 or args.interval <= 0:
        parser.error("Invalid simulator configuration")

    print("=== AUTOMATIC FIXED STATION SIMULATOR ===")
    print("Cycles:", args.cycles)
    print("Interval:", args.interval, "seconds")

    cycle = 0

    try:

        while args.cycles == 0 or cycle < args.cycles:

            cycle += 1

            run_cycle(cycle)

            if args.cycles != 0 and cycle >= args.cycles:
                break

            print(
                "\nWaiting",
                args.interval,
                "seconds..."
            )

            time.sleep(args.interval)

    except KeyboardInterrupt:

        print("\nSimulator stopped by user")

    finally:

        print("\n=== FINAL QUEUE STATE ===")

        show_queue()

    return 1 if get_pending_records() else 0


if __name__ == "__main__":
    raise SystemExit(main())
