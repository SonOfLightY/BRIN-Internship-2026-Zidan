
import time

import psycopg

from database import store_telemetry
from logging_config import setup_logger


# ==========================================
# RETRY CONFIGURATION
# ==========================================

MAX_ATTEMPTS = 3
INITIAL_RETRY_DELAY = 2.0
BACKOFF_MULTIPLIER = 2.0

logger = setup_logger()


# ==========================================
# RETRYABLE POSTGRESQL ERROR CODES
# ==========================================

RETRYABLE_SQLSTATES = {
    "08000",  # Connection exception
    "08001",  # Unable to establish connection
    "08003",  # Connection does not exist
    "08006",  # Connection failure
    "08007",  # Transaction resolution unknown
    "40001",  # Serialization failure
    "40P01",  # Deadlock detected
    "55P03",  # Lock not available
    "57014",  # Query cancelled
    "57P01",  # Admin shutdown
    "57P02",  # Crash shutdown
    "57P03",  # Cannot connect now
    "53300",  # Too many connections
}


# ==========================================
# CLASSIFY DATABASE ERRORS
# ==========================================

def is_retryable_error(error):

    sqlstate = error.sqlstate

    # Never retry explicit authentication errors

    if sqlstate and sqlstate.startswith("28"):
        return False

    # Retry known temporary database errors

    if sqlstate in RETRYABLE_SQLSTATES:
        return True

    # Some connection errors have no SQLSTATE

    if (
        sqlstate is None
        and isinstance(error, psycopg.OperationalError)
    ):

        error_message = str(error).lower()

        permanent_errors = (
            "password authentication failed",
            "no password supplied",
            "no pg_hba.conf entry",
            "does not exist",
            "certificate verify failed",
        )

        if any(
            marker in error_message
            for marker in permanent_errors
        ):
            return False

        return True

    return False


# ==========================================
# STORE TELEMETRY WITH RETRY
# ==========================================

def store_with_retry(data, received_at):

    message_id = data["message_id"]

    retry_delay = INITIAL_RETRY_DELAY

    for attempt in range(1, MAX_ATTEMPTS + 1):

        logger.info(
            "Database storage attempt | "
            "message_id=%s | attempt=%s/%s",
            message_id,
            attempt,
            MAX_ATTEMPTS
        )

        try:

            result = store_telemetry(
                data,
                received_at
            )

            if attempt > 1:

                logger.info(
                    "Database operation recovered | "
                    "message_id=%s | attempt=%s",
                    message_id,
                    attempt
                )

            return result

        except psycopg.Error as error:

            retryable = is_retryable_error(error)

            if not retryable:

                logger.error(
                    "Non-retryable database error | "
                    "message_id=%s | "
                    "error_type=%s | sqlstate=%s",
                    message_id,
                    type(error).__name__,
                    error.sqlstate
                )

                raise

            if attempt >= MAX_ATTEMPTS:

                logger.error(
                    "Database retry exhausted | "
                    "message_id=%s | attempts=%s | "
                    "error_type=%s | sqlstate=%s",
                    message_id,
                    attempt,
                    type(error).__name__,
                    error.sqlstate
                )

                raise

            logger.warning(
                "Temporary database failure | "
                "message_id=%s | attempt=%s | "
                "error_type=%s | sqlstate=%s | "
                "retry_in=%.1f seconds",
                message_id,
                attempt,
                type(error).__name__,
                error.sqlstate,
                retry_delay
            )

            time.sleep(retry_delay)

            retry_delay *= BACKOFF_MULTIPLIER

    raise RuntimeError(
        "Unexpected retry loop termination"
    )
