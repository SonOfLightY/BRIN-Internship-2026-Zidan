"""Fixed Station Gambut message processing pipeline."""

from subscriber.database import get_db_connection

from subscriber.fixed_station_mapping import (
    map_ingress_message,
    normalize_received_at,
)

from subscriber.fixed_station_storage import (
    store_mapped_message,
)


class InvalidIngressMessage(ValueError):
    """Incoming message failed contract validation."""


def prepare_message(topic, raw_payload, received_at):
    """Validate and map a message before opening the database."""

    received_at = normalize_received_at(received_at)

    try:
        return map_ingress_message(
            topic,
            raw_payload,
            received_at,
        )

    except ValueError as error:
        raise InvalidIngressMessage(str(error)) from error


def verify_database_connection(cur):
    """Prevent storage outside the Development environment."""

    cur.execute(
        "SELECT current_database(), current_user"
    )

    database, username = cur.fetchone()

    if database != "fixed_station_dev":
        raise RuntimeError("Unexpected database name")

    if username != "fixed_station_ingest_dev":
        raise RuntimeError("Unexpected database user")

    cur.execute("SHOW transaction_isolation")

    if cur.fetchone()[0] != "read committed":
        raise RuntimeError(
            "Unexpected transaction isolation level"
        )


def persist_once(mapped):
    """Store one mapped message in a single transaction."""

    table = mapped["table"]

    if table == "samples":
        message_type = "data"
        allowed_outcomes = ("inserted", "duplicate")

    elif table == "device_events":
        message_type = "status"
        allowed_outcomes = ("event_inserted",)

    else:
        raise ValueError("Unsupported storage target")

    with get_db_connection() as conn:
        with conn.cursor() as cur:

            verify_database_connection(cur)

            result = store_mapped_message(
                cur,
                mapped,
            )

            if result["outcome"] not in allowed_outcomes:
                raise RuntimeError(
                    "Unexpected storage outcome"
                )

            response = {
                **result,
                "message_type": message_type,
                "station_id": mapped["values"]["station_id"],
            }

    # The connection context must finish successfully.
    # Do not return a successful result before COMMIT.

    return response


def process_message(topic, raw_payload, received_at):
    """Validate, map, store and commit an ingress message."""

    mapped = prepare_message(
        topic,
        raw_payload,
        received_at,
    )

    return persist_once(mapped)
