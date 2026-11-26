
import sys
import unittest

from pathlib import Path
from datetime import datetime, timedelta, timezone
from unittest.mock import patch, call

import psycopg


# ==========================================
# PROJECT MODULE PATH
# ==========================================

PROJECT_ROOT = Path(__file__).resolve().parents[1]

sys.path.insert(
    0,
    str(PROJECT_ROOT / "subscriber")
)

import database_retry

from database import MessageIdConflictError


# ==========================================
# TEST CONFIGURATION
# ==========================================

WIB = timezone(timedelta(hours=7))

TEST_DATA = {
    "message_id": "FS-RETRY-TEST-001"
}

RECEIVED_AT = datetime.now(WIB)

SUCCESS_RESULT = {
    "status": "stored",
    "messages_stored": 1,
    "readings_stored": 2
}


# ==========================================
# DATABASE RETRY UNIT TESTS
# ==========================================

class TestDatabaseRetry(unittest.TestCase):

    # --------------------------------------
    # RETRY-001
    # Normal database operation
    # --------------------------------------

    def test_01_normal_operation(self):

        with (
            patch.object(
                database_retry,
                "store_telemetry",
                return_value=SUCCESS_RESULT
            ) as mock_store,

            patch.object(
                database_retry.time,
                "sleep"
            ) as mock_sleep
        ):

            result = database_retry.store_with_retry(
                TEST_DATA,
                RECEIVED_AT
            )

            self.assertEqual(result, SUCCESS_RESULT)

            mock_store.assert_called_once_with(
                TEST_DATA,
                RECEIVED_AT
            )

            mock_sleep.assert_not_called()

        print("\n[PASS] RETRY-001: Normal operation")


    # --------------------------------------
    # RETRY-002
    # Recovery on second attempt
    # --------------------------------------

    def test_02_recovery_second_attempt(self):

        with (
            patch.object(
                database_retry,
                "store_telemetry",
                side_effect=[
                    psycopg.errors.ConnectionFailure(),
                    SUCCESS_RESULT
                ]
            ) as mock_store,

            patch.object(
                database_retry.time,
                "sleep"
            ) as mock_sleep
        ):

            result = database_retry.store_with_retry(
                TEST_DATA,
                RECEIVED_AT
            )

            self.assertEqual(result, SUCCESS_RESULT)

            self.assertEqual(
                mock_store.call_args_list,
                [call(TEST_DATA, RECEIVED_AT)] * 2
            )

            mock_sleep.assert_called_once_with(2.0)

        print("\n[PASS] RETRY-002: Recovery on attempt 2")


    # --------------------------------------
    # RETRY-003
    # Recovery on third attempt
    # --------------------------------------

    def test_03_recovery_third_attempt(self):

        with (
            patch.object(
                database_retry,
                "store_telemetry",
                side_effect=[
                    psycopg.errors.ConnectionFailure(),
                    psycopg.errors.DeadlockDetected(),
                    SUCCESS_RESULT
                ]
            ) as mock_store,

            patch.object(
                database_retry.time,
                "sleep"
            ) as mock_sleep
        ):

            result = database_retry.store_with_retry(
                TEST_DATA,
                RECEIVED_AT
            )

            self.assertEqual(result, SUCCESS_RESULT)

            self.assertEqual(
                mock_store.call_args_list,
                [call(TEST_DATA, RECEIVED_AT)] * 3
            )

            self.assertEqual(
                mock_sleep.call_args_list,
                [call(2.0), call(4.0)]
            )

        print("\n[PASS] RETRY-003: Recovery on attempt 3")


    # --------------------------------------
    # RETRY-004
    # Retry exhaustion
    # --------------------------------------

    def test_04_retry_exhausted(self):

        with (
            patch.object(
                database_retry,
                "store_telemetry",
                side_effect=psycopg.errors.ConnectionFailure()
            ) as mock_store,

            patch.object(
                database_retry.time,
                "sleep"
            ) as mock_sleep
        ):

            with self.assertRaises(
                psycopg.errors.ConnectionFailure
            ):

                database_retry.store_with_retry(
                    TEST_DATA,
                    RECEIVED_AT
                )

            self.assertEqual(mock_store.call_count, 3)

            self.assertEqual(
                mock_sleep.call_args_list,
                [call(2.0), call(4.0)]
            )

        print("\n[PASS] RETRY-004: Retry exhausted correctly")


    # --------------------------------------
    # RETRY-005
    # Authentication failure
    # --------------------------------------

    def test_05_invalid_password(self):

        with (
            patch.object(
                database_retry,
                "store_telemetry",
                side_effect=psycopg.errors.InvalidPassword()
            ) as mock_store,

            patch.object(
                database_retry.time,
                "sleep"
            ) as mock_sleep
        ):

            with self.assertRaises(
                psycopg.errors.InvalidPassword
            ):

                database_retry.store_with_retry(
                    TEST_DATA,
                    RECEIVED_AT
                )

            mock_store.assert_called_once()

            mock_sleep.assert_not_called()

        print("\n[PASS] RETRY-005: Invalid password not retried")


    # --------------------------------------
    # RETRY-006
    # Message ID conflict
    # --------------------------------------

    def test_06_message_id_conflict(self):

        with (
            patch.object(
                database_retry,
                "store_telemetry",
                side_effect=MessageIdConflictError(
                    "Simulated message ID conflict"
                )
            ) as mock_store,

            patch.object(
                database_retry.time,
                "sleep"
            ) as mock_sleep
        ):

            with self.assertRaises(
                MessageIdConflictError
            ):

                database_retry.store_with_retry(
                    TEST_DATA,
                    RECEIVED_AT
                )

            mock_store.assert_called_once()

            mock_sleep.assert_not_called()

        print("\n[PASS] RETRY-006: Message conflict not retried")


# ==========================================
# RUN ALL TESTS
# ==========================================

if __name__ == "__main__":

    print("========================================")
    print("FIXED STATION DATABASE RETRY UNIT TEST")
    print("========================================")
    print("Test mode: Simulated database operations")
    print("Real database modification: Disabled")
    print("========================================")

    unittest.main(verbosity=2)
