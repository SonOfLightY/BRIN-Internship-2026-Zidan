import unittest

from datetime import datetime, timezone
from unittest.mock import MagicMock, patch

import psycopg

from publisher.fixed_station_payload import (
    build_example_payload,
    encode_payload,
)

from subscriber.fixed_station_processing import (
    process_message,
    InvalidIngressMessage,
)

from subscriber.fixed_station_storage import (
    SampleConflictError,
)


class TestFixedStationProcessing(unittest.TestCase):

    def setUp(self):

        self.payload = build_example_payload()

        self.topic = "fs/FS-GBT-TEST-01/data"

        self.received_at = datetime(
            2026, 12, 14, 4, 0,
            tzinfo=timezone.utc,
        )

        self.connection = MagicMock()

        self.connection.__enter__.return_value = (
            self.connection
        )

        self.cursor = (
            self.connection.cursor
            .return_value.__enter__.return_value
        )

        self.cursor.fetchone.side_effect = [
            (
                "fixed_station_dev",
                "fixed_station_ingest_dev",
            ),
            ("read committed",),
        ]

        connection_patch = patch(
            "subscriber.fixed_station_processing.get_db_connection"
        )

        self.connection_factory = connection_patch.start()

        self.addCleanup(connection_patch.stop)

        self.connection_factory.return_value = (
            self.connection
        )

        storage_patch = patch(
            "subscriber.fixed_station_processing.store_mapped_message"
        )

        self.storage = storage_patch.start()

        self.addCleanup(storage_patch.stop)

        self.storage.return_value = {
            "outcome": "inserted",
            "sample_id": self.payload["sid"],
        }

    def process_data(self):
        return process_message(
            self.topic,
            encode_payload(self.payload),
            self.received_at,
        )

    def test_data_inserted(self):

        result = self.process_data()

        self.assertEqual(result["outcome"], "inserted")
        self.assertEqual(result["message_type"], "data")
        self.assertEqual(
            result["sample_id"],
            self.payload["sid"],
        )

        self.storage.assert_called_once()

        self.connection.__exit__.assert_called_once_with(
            None, None, None
        )

    def test_data_duplicate(self):

        self.storage.return_value = {
            "outcome": "duplicate",
            "sample_id": self.payload["sid"],
        }

        result = self.process_data()

        self.assertEqual(result["outcome"], "duplicate")

    def test_status_inserted(self):

        self.storage.return_value = {
            "outcome": "event_inserted",
            "event_id": 1,
        }

        status = {
            "v": 1,
            "st": "FS-GBT-TEST-01",
            "ts": None,
            "event": "RTC_FAULT",
        }

        result = process_message(
            "fs/FS-GBT-TEST-01/status",
            encode_payload(status),
            self.received_at,
        )

        self.assertEqual(
            result["outcome"], "event_inserted"
        )

        self.assertEqual(
            result["message_type"], "status"
        )

        self.assertEqual(result["event_id"], 1)

    def test_invalid_payload_no_database_access(self):

        self.payload["sid"] = "wrong-id"

        with self.assertRaises(InvalidIngressMessage):
            self.process_data()

        self.connection_factory.assert_not_called()
        self.storage.assert_not_called()

    def test_sample_conflict_propagated(self):

        self.storage.side_effect = SampleConflictError(
            "Simulated conflict"
        )

        with self.assertRaises(SampleConflictError):
            self.process_data()

    def test_database_error_propagated(self):

        self.storage.side_effect = psycopg.OperationalError(
            "Simulated database error"
        )

        with self.assertRaises(psycopg.OperationalError):
            self.process_data()

    def test_commit_failure_no_success_result(self):

        self.connection.__exit__.side_effect = (
            psycopg.OperationalError(
                "Simulated COMMIT failure"
            )
        )

        with self.assertRaises(psycopg.OperationalError):
            self.process_data()

        self.storage.assert_called_once()

    def test_wrong_database_rejected(self):

        self.cursor.fetchone.side_effect = [
            (
                "fixed_station",
                "fixed_station_ingest_dev",
            ),
        ]

        with self.assertRaises(RuntimeError):
            self.process_data()

        self.storage.assert_not_called()

    def test_wrong_database_user_rejected(self):

        self.cursor.fetchone.side_effect = [
            ("fixed_station_dev", "postgres"),
        ]

        with self.assertRaises(RuntimeError):
            self.process_data()

        self.storage.assert_not_called()

    def test_unexpected_storage_result_rejected(self):

        self.storage.return_value = {
            "outcome": "unknown",
        }

        with self.assertRaises(RuntimeError):
            self.process_data()


if __name__ == "__main__":
    unittest.main()
