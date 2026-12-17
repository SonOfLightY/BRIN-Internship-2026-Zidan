import unittest

from datetime import datetime, timezone
from unittest.mock import patch, call

import psycopg

from publisher.fixed_station_payload import (
    build_example_payload,
    encode_payload,
)

from subscriber.fixed_station_processing import (
    prepare_message,
    InvalidIngressMessage,
)

from subscriber.fixed_station_storage import (
    SampleConflictError,
)

from subscriber.fixed_station_retry import (
    process_with_retry,
)


class TestFixedStationRetry(unittest.TestCase):

    def setUp(self):

        self.payload = build_example_payload()

        self.topic = "fs/FS-GBT-TEST-01/data"

        self.received_at = datetime(
            2026, 12, 14, 4, 5,
            tzinfo=timezone.utc,
        )

        self.inserted = {
            "outcome": "inserted",
            "sample_id": self.payload["sid"],
        }

        self.duplicate = {
            "outcome": "duplicate",
            "sample_id": self.payload["sid"],
        }

        persist_patch = patch(
            "subscriber.fixed_station_retry.persist_once"
        )

        self.persist = persist_patch.start()
        self.addCleanup(persist_patch.stop)

        sleep_patch = patch(
            "subscriber.fixed_station_retry.time.sleep"
        )

        self.sleep = sleep_patch.start()
        self.addCleanup(sleep_patch.stop)

        logger_patch = patch(
            "subscriber.fixed_station_retry.logger"
        )

        logger_patch.start()
        self.addCleanup(logger_patch.stop)

        self.persist.return_value = self.inserted

    def process_data(self):

        return process_with_retry(
            self.topic,
            encode_payload(self.payload),
            self.received_at,
        )

    def process_status(self):

        payload = {
            "v": 1,
            "st": "FS-GBT-TEST-01",
            "ts": None,
            "event": "RTC_FAULT",
        }

        return process_with_retry(
            "fs/FS-GBT-TEST-01/status",
            encode_payload(payload),
            self.received_at,
        )

    def test_data_first_attempt(self):

        result = self.process_data()

        self.assertEqual(result["outcome"], "inserted")
        self.persist.assert_called_once()
        self.sleep.assert_not_called()

    def test_recovery_after_temporary_failure(self):

        self.persist.side_effect = [
            psycopg.OperationalError("Connection lost"),
            self.inserted,
        ]

        result = self.process_data()

        self.assertEqual(result["outcome"], "inserted")
        self.assertEqual(self.persist.call_count, 2)
        self.sleep.assert_called_once_with(2.0)

    def test_two_failures_then_duplicate(self):

        self.persist.side_effect = [
            psycopg.OperationalError("Connection lost"),
            psycopg.OperationalError("Commit uncertain"),
            self.duplicate,
        ]

        result = self.process_data()

        self.assertEqual(result["outcome"], "duplicate")
        self.assertEqual(self.persist.call_count, 3)

        self.assertEqual(
            self.sleep.call_args_list,
            [call(2.0), call(4.0)],
        )

    def test_retry_exhausted(self):

        self.persist.side_effect = (
            psycopg.OperationalError("Connection lost")
        )

        with self.assertRaises(psycopg.OperationalError):
            self.process_data()

        self.assertEqual(self.persist.call_count, 3)

        self.assertEqual(
            self.sleep.call_args_list,
            [call(2.0), call(4.0)],
        )

    def test_authentication_not_retried(self):

        self.persist.side_effect = (
            psycopg.errors.InvalidPassword("Invalid password")
        )

        with self.assertRaises(psycopg.errors.InvalidPassword):
            self.process_data()

        self.persist.assert_called_once()
        self.sleep.assert_not_called()

    def test_operational_authentication_not_retried(self):

        self.persist.side_effect = psycopg.OperationalError(
            "password authentication failed"
        )

        with self.assertRaises(psycopg.OperationalError):
            self.process_data()

        self.persist.assert_called_once()
        self.sleep.assert_not_called()

    def test_constraint_not_retried(self):

        self.persist.side_effect = (
            psycopg.errors.CheckViolation(
                "Constraint violation"
            )
        )

        with self.assertRaises(psycopg.errors.CheckViolation):
            self.process_data()

        self.persist.assert_called_once()
        self.sleep.assert_not_called()

    def test_status_failure_not_retried(self):

        self.persist.side_effect = (
            psycopg.OperationalError("Connection lost")
        )

        with self.assertRaises(psycopg.OperationalError):
            self.process_status()

        self.persist.assert_called_once()
        self.sleep.assert_not_called()

    def test_status_success(self):

        self.persist.return_value = {
            "outcome": "event_inserted",
            "event_id": 1,
        }

        result = self.process_status()

        self.assertEqual(
            result["outcome"], "event_inserted"
        )

        self.persist.assert_called_once()
        self.sleep.assert_not_called()

    def test_conflict_not_retried(self):

        self.persist.side_effect = SampleConflictError(
            "Sample ID conflict"
        )

        with self.assertRaises(SampleConflictError):
            self.process_data()

        self.persist.assert_called_once()
        self.sleep.assert_not_called()

    def test_invalid_message_never_stored(self):

        self.payload["sid"] = "wrong-id"

        with self.assertRaises(InvalidIngressMessage):
            self.process_data()

        self.persist.assert_not_called()
        self.sleep.assert_not_called()

    def test_internal_error_not_retried(self):

        self.persist.side_effect = RuntimeError(
            "Unexpected internal error"
        )

        with self.assertRaises(RuntimeError):
            self.process_data()

        self.persist.assert_called_once()
        self.sleep.assert_not_called()

    def test_prepare_only_once(self):

        self.persist.side_effect = [
            psycopg.errors.SerializationFailure(
                "Simulated temporary failure"
            ),
            self.inserted,
        ]

        with patch(
            "subscriber.fixed_station_retry.prepare_message",
            wraps=prepare_message,
        ) as prepare:

            result = self.process_data()

            prepare.assert_called_once()

        self.assertEqual(result["outcome"], "inserted")

        first = self.persist.call_args_list[0].args[0]
        second = self.persist.call_args_list[1].args[0]

        self.assertIs(first, second)

        self.assertEqual(
            first["values"]["received_at"],
            self.received_at,
        )

        self.sleep.assert_called_once_with(2.0)


if __name__ == "__main__":
    unittest.main()
