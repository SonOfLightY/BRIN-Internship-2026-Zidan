"""Database retry policy for Fixed Station Gambut."""

import logging
import time

import psycopg

from subscriber.fixed_station_processing import (
    prepare_message,
    persist_once,
)


MAX_ATTEMPTS = 3
INITIAL_RETRY_DELAY = 2.0
BACKOFF_MULTIPLIER = 2.0

logger = logging.getLogger(
    "fixed_station_ingestion_dev.retry"
)


RETRYABLE_SQLSTATES = {
    "08000",
    "08001",
    "08003",
    "08006",
    "08007",
    "40001",
    "40P01",
    "55P03",
    "57014",
    "57P01",
    "57P02",
    "57P03",
    "53300",
}


PERMANENT_ERROR_MARKERS = (
    "password authentication failed",
    "no password supplied",
    "no pg_hba.conf entry",
    "does not exist",
    "certificate verify failed",
)


def is_retryable_error(error):
    """Classify temporary PostgreSQL failures."""

    sqlstate = error.sqlstate

    if sqlstate and sqlstate.startswith("28"):
        return False

    if sqlstate in RETRYABLE_SQLSTATES:
        return True

    if (
        sqlstate is None
        and isinstance(error, psycopg.OperationalError)
    ):
        message = str(error).lower()

        if any(
            marker in message
            for marker in PERMANENT_ERROR_MARKERS
        ):
            return False

        return True

    return False


def persist_with_retry(mapped):
    """Persist DATA with bounded retry; STATUS once only."""

    table = mapped["table"]

    if table == "samples":
        max_attempts = MAX_ATTEMPTS

    elif table == "device_events":
        max_attempts = 1

    else:
        raise ValueError("Unsupported storage target")

    values = mapped["values"]

    reference = values.get(
        "sample_id",
        values.get("station_id"),
    )

    delay = INITIAL_RETRY_DELAY

    for attempt in range(1, max_attempts + 1):

        logger.info(
            "Database attempt | table=%s | "
            "reference=%s | attempt=%s/%s",
            table,
            reference,
            attempt,
            max_attempts,
        )

        try:
            result = persist_once(mapped)

        except psycopg.Error as error:

            retryable = is_retryable_error(error)

            if not retryable or attempt >= max_attempts:

                logger.error(
                    "Database operation failed | "
                    "table=%s | reference=%s | "
                    "attempt=%s | error_type=%s | "
                    "sqlstate=%s",
                    table,
                    reference,
                    attempt,
                    type(error).__name__,
                    error.sqlstate,
                )

                raise

            logger.warning(
                "Temporary database failure | "
                "reference=%s | attempt=%s | "
                "sqlstate=%s | retry_in=%.1f seconds",
                reference,
                attempt,
                error.sqlstate,
                delay,
            )

            time.sleep(delay)

            delay *= BACKOFF_MULTIPLIER

        else:

            if attempt > 1:
                logger.info(
                    "Database operation recovered | "
                    "reference=%s | attempt=%s",
                    reference,
                    attempt,
                )

            return result

    raise RuntimeError("Unexpected retry termination")


def process_with_retry(topic, raw_payload, received_at):
    """Prepare once, then apply the database retry policy."""

    mapped = prepare_message(
        topic,
        raw_payload,
        received_at,
    )

    return persist_with_retry(mapped)
