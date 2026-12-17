import unittest

from types import SimpleNamespace
from unittest.mock import Mock, MagicMock, patch, call

import psycopg
import paho.mqtt.client as mqtt

from publisher.fixed_station_payload import (
    build_example_payload,
    encode_payload,
)

from subscriber.fixed_station_ingestion import (
    FixedStationIngestion,
)

from subscriber.fixed_station_storage import (
    SampleConflictError,
)


class TestFixedStationACKTransaction(unittest.TestCase):

    def setUp(self):

        self.trace = []
        self.connections = []

        self.payload = build_example_payload()

        self.service = FixedStationIngestion(Mock())

        self.client = Mock()

        self.message = SimpleNamespace(
            topic="fs/FS-GBT-TEST-01/data",
            payload=encode_payload(self.payload),
            qos=1,
            retain=False,
            mid=10,
        )

        self.inserted = {
            "outcome": "inserted",
            "sample_id": self.payload["sid"],
        }

        self.duplicate = {
            "outcome": "duplicate",
            "sample_id": self.payload["sid"],
        }

        self.commit_errors = []

        self.connection_factory = self.start_patch(
            "subscriber.fixed_station_processing.get_db_connection"
        )

        self.connection_factory.side_effect = (
            self.create_connection
        )

        self.storage = self.start_patch(
            "subscriber.fixed_station_processing.store_mapped_message"
        )

        self.storage.return_value = self.inserted

        self.sleep = self.start_patch(
            "subscriber.fixed_station_retry.time.sleep"
        )

        self.start_patch(
            "subscriber.fixed_station_retry.logger"
        )

        self.client.publish.side_effect = self.publish_ack

        self.client.ack.side_effect = self.submit_puback

    def start_patch(self, target):

        patcher = patch(target)
        result = patcher.start()

        self.addCleanup(patcher.stop)

        return result

    def create_connection(self):

        conn = MagicMock()

        conn.__enter__.return_value = conn

        cur = conn.cursor.return_value.__enter__.return_value

        cur.fetchone.side_effect = [
            (
                "fixed_station_dev",
                "fixed_station_ingest_dev",
            ),
            ("read committed",),
        ]

        self.connections.append(conn)

        def finish_transaction(
            exc_type, exc_value, traceback
        ):

            if exc_type is not None:
                self.trace.append("rollback")
                return False

            self.trace.append("commit_attempt")

            if self.commit_errors:

                error = self.commit_errors.pop(0)

                if error is not None:
                    self.trace.append("commit_failed")
                    raise error

            self.trace.append("commit_ok")

            return False

        conn.__exit__.side_effect = finish_transaction

        return conn

    def publish_ack(self, **kwargs):

        self.trace.append("application_ack")

        return SimpleNamespace(
            rc=mqtt.MQTT_ERR_SUCCESS,
            mid=20,
        )

    def submit_puback(self, mid, qos):

        self.trace.append("mqtt_puback")

        return mqtt.MQTT_ERR_SUCCESS

    def receive(self):

        self.service.on_message(
            self.client,
            None,
            self.message,
        )

    def use_status_message(self):

        self.message.topic = (
            "fs/FS-GBT-TEST-01/status"
        )

        self.message.payload = encode_payload({
            "v": 1,
            "st": "FS-GBT-TEST-01",
            "ts": None,
            "event": "RTC_FAULT",
        })

        self.storage.return_value = {
            "outcome": "event_inserted",
            "event_id": 1,
        }

    def test_inserted_ack_after_commit(self):

        self.receive()

        self.assertEqual(
            self.trace,
            [
                "commit_attempt",
                "commit_ok",
                "application_ack",
                "mqtt_puback",
            ],
        )

        self.assertEqual(
            self.service.stats["inserted"], 1
        )

    def test_duplicate_ack_after_commit(self):

        self.storage.return_value = self.duplicate

        self.receive()

        self.assertEqual(
            self.trace,
            [
                "commit_attempt",
                "commit_ok",
                "application_ack",
                "mqtt_puback",
            ],
        )

        self.client.publish.assert_called_once_with(
            topic="fs/FS-GBT-TEST-01/ack",
            payload=b'{"sid":"FS-GBT-TEST-01-000412","ok":true,"dup":true}',
            qos=1,
            retain=False,
        )

    def test_commit_failure_exhausts_retry_without_ack(self):

        self.commit_errors = [
            psycopg.OperationalError("Connection lost")
            for _ in range(3)
        ]

        self.receive()

        self.assertEqual(len(self.connections), 3)

        self.assertEqual(
            self.trace,
            ["commit_attempt", "commit_failed"] * 3,
        )

        self.assertEqual(
            self.sleep.call_args_list,
            [call(2.0), call(4.0)],
        )

        self.client.publish.assert_not_called()
        self.client.ack.assert_not_called()

        self.assertTrue(
            self.service.recovery_required.is_set()
        )

    def test_uncertain_commit_recovers_as_duplicate(self):

        self.commit_errors = [
            psycopg.OperationalError("Commit uncertain"),
            None,
        ]

        self.storage.side_effect = [
            self.inserted,
            self.duplicate,
        ]

        self.receive()

        self.assertEqual(
            self.trace,
            [
                "commit_attempt",
                "commit_failed",
                "commit_attempt",
                "commit_ok",
                "application_ack",
                "mqtt_puback",
            ],
        )

        self.assertEqual(len(self.connections), 2)

        self.client.publish.assert_called_once_with(
            topic="fs/FS-GBT-TEST-01/ack",
            payload=b'{"sid":"FS-GBT-TEST-01-000412","ok":true,"dup":true}',
            qos=1,
            retain=False,
        )

    def test_conflict_rollback_without_application_ack(self):

        self.storage.side_effect = SampleConflictError(
            "Sample conflict"
        )

        self.receive()

        self.assertEqual(
            self.trace,
            ["rollback", "mqtt_puback"],
        )

        self.client.publish.assert_not_called()

    def test_status_commit_without_application_ack(self):

        self.use_status_message()

        self.receive()

        self.assertEqual(
            self.trace,
            [
                "commit_attempt",
                "commit_ok",
                "mqtt_puback",
            ],
        )

        self.client.publish.assert_not_called()

    def test_status_commit_failure_without_retry_or_ack(self):

        self.use_status_message()

        self.commit_errors = [
            psycopg.OperationalError("Commit uncertain"),
        ]

        self.receive()

        self.assertEqual(len(self.connections), 1)

        self.assertEqual(
            self.trace,
            ["commit_attempt", "commit_failed"],
        )

        self.sleep.assert_not_called()
        self.client.publish.assert_not_called()
        self.client.ack.assert_not_called()

        self.assertTrue(
            self.service.recovery_required.is_set()
        )


if __name__ == "__main__":
    unittest.main()
