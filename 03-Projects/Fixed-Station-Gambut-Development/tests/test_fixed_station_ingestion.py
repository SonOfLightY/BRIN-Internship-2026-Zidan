import unittest

from types import SimpleNamespace
from unittest.mock import Mock, patch

import paho.mqtt.client as mqtt
import psycopg

from subscriber.fixed_station_ingestion import (
    FixedStationIngestion,
)

from subscriber.fixed_station_processing import (
    InvalidIngressMessage,
)

from subscriber.fixed_station_storage import (
    SampleConflictError,
)


class TestFixedStationIngestion(unittest.TestCase):

    def setUp(self):

        self.logger = Mock()

        self.service = FixedStationIngestion(
            self.logger
        )

        self.client = Mock()

        self.client.ack.return_value = (
            mqtt.MQTT_ERR_SUCCESS
        )

        self.client.subscribe.return_value = (
            mqtt.MQTT_ERR_SUCCESS,
            7,
        )

        self.client.publish.return_value = SimpleNamespace(
            rc=mqtt.MQTT_ERR_SUCCESS,
            mid=20,
        )

        self.message = SimpleNamespace(
            topic="fs/FS-GBT-TEST-01/data",
            payload=b"dummy",
            qos=1,
            retain=False,
            mid=10,
        )

        process_patch = patch(
            "subscriber.fixed_station_ingestion.process_with_retry"
        )

        self.process = process_patch.start()

        self.addCleanup(process_patch.stop)

        self.process.return_value = {
            "outcome": "inserted",
            "sample_id": "FS-GBT-TEST-01-000412",
            "message_type": "data",
            "station_id": "FS-GBT-TEST-01",
        }

    def receive(self):

        self.service.on_message(
            self.client,
            None,
            self.message,
        )

    def test_inserted_ack_after_processing(self):

        def process(*args):
            self.client.ack.assert_not_called()
            self.client.publish.assert_not_called()

            return self.process.return_value

        self.process.side_effect = process

        self.receive()

        self.assertEqual(
            self.service.stats["inserted"], 1
        )

        self.client.ack.assert_called_once_with(
            10, 1
        )

    def test_duplicate_ack(self):

        self.process.return_value = {
            **self.process.return_value,
            "outcome": "duplicate",
        }

        self.receive()

        self.assertEqual(
            self.service.stats["duplicate"], 1
        )

        self.client.ack.assert_called_once_with(
            10, 1
        )

    def test_status_ack(self):

        self.message.topic = (
            "fs/FS-GBT-TEST-01/status"
        )

        self.process.return_value = {
            "outcome": "event_inserted",
        }

        self.receive()

        self.assertEqual(
            self.service.stats["event_inserted"], 1
        )

        self.client.ack.assert_called_once_with(
            10, 1
        )

    def test_invalid_message_ack(self):

        self.process.side_effect = (
            InvalidIngressMessage("Invalid payload")
        )

        self.receive()

        self.assertEqual(
            self.service.stats["invalid"], 1
        )

        self.client.ack.assert_called_once_with(
            10, 1
        )

    def test_conflict_ack(self):

        self.process.side_effect = (
            SampleConflictError("Conflict")
        )

        self.receive()

        self.assertEqual(
            self.service.stats["conflict"], 1
        )

        self.client.ack.assert_called_once_with(
            10, 1
        )

    def test_database_failure_no_ack(self):

        self.process.side_effect = (
            psycopg.OperationalError(
                "Simulated failure"
            )
        )

        self.receive()

        self.client.ack.assert_not_called()

        self.client.disconnect.assert_called_once()

        self.assertTrue(
            self.service.recovery_required.is_set()
        )

        self.assertEqual(
            self.service.stats["database_errors"], 1
        )

        self.receive()

        self.process.assert_called_once()

    def test_internal_failure_no_ack(self):

        self.process.side_effect = (
            RuntimeError("Internal failure")
        )

        self.receive()

        self.client.ack.assert_not_called()

        self.assertTrue(
            self.service.recovery_required.is_set()
        )

    def test_puback_failure_requires_recovery(self):

        self.client.ack.return_value = (
            mqtt.MQTT_ERR_NO_CONN
        )

        self.receive()

        self.assertEqual(
            self.service.stats["puback_errors"], 1
        )

        self.assertEqual(
            self.service.stats["puback_submitted"], 0
        )

        self.assertTrue(
            self.service.recovery_required.is_set()
        )

    def test_retained_message_rejected(self):

        self.message.retain = True

        self.receive()

        self.process.assert_not_called()

        self.assertEqual(
            self.service.stats["invalid"], 1
        )

        self.client.ack.assert_called_once_with(
            10, 1
        )

    def test_qos_zero_rejected(self):

        self.message.qos = 0

        self.receive()

        self.process.assert_not_called()
        self.client.ack.assert_not_called()

        self.assertEqual(
            self.service.stats["invalid"], 1
        )

    def test_connection_and_subscription(self):

        flags = SimpleNamespace(
            session_present=False
        )

        self.service.on_connect(
            self.client,
            None,
            flags,
            0,
            None,
        )

        self.client.subscribe.assert_called_once_with(
            [
                ("fs/+/data", 1),
                ("fs/+/status", 1),
            ]
        )

        self.service.on_subscribe(
            self.client,
            None,
            7,
            [1, 1],
            None,
        )

        self.assertTrue(
            self.service.ready.is_set()
        )

        self.service.on_disconnect(
            self.client,
            None,
            None,
            0,
            None,
        )

        self.assertFalse(
            self.service.ready.is_set()
        )

    def test_subscription_rejected(self):

        self.service.subscription_mid = 7

        self.service.on_subscribe(
            self.client,
            None,
            7,
            [1, 128],
            None,
        )

        self.assertFalse(
            self.service.ready.is_set()
        )

        self.assertTrue(
            self.service.recovery_required.is_set()
        )

    def test_subscription_submission_failure(self):

        self.client.subscribe.return_value = (
            mqtt.MQTT_ERR_NO_CONN,
            None,
        )

        self.service.on_connect(
            self.client,
            None,
            SimpleNamespace(
                session_present=False
            ),
            0,
            None,
        )

        self.assertTrue(
            self.service.recovery_required.is_set()
        )


    def test_application_ack_inserted(self):

        self.receive()

        self.client.publish.assert_called_once_with(
            topic="fs/FS-GBT-TEST-01/ack",
            payload=b'{"sid":"FS-GBT-TEST-01-000412","ok":true}',
            qos=1,
            retain=False,
        )

        self.assertEqual(
            self.service.stats["app_ack_submitted"], 1
        )

        self.assertEqual(
            self.service.stats["app_ack_confirmed"], 0
        )


    def test_application_ack_duplicate(self):

        self.process.return_value["outcome"] = "duplicate"

        self.receive()

        self.client.publish.assert_called_once_with(
            topic="fs/FS-GBT-TEST-01/ack",
            payload=b'{"sid":"FS-GBT-TEST-01-000412","ok":true,"dup":true}',
            qos=1,
            retain=False,
        )


    def test_application_ack_broker_confirmation(self):

        self.receive()

        self.assertIn(
            20,
            self.service.pending_application_acks,
        )

        self.service.on_publish(
            self.client, None, 20, 0, None
        )

        self.assertEqual(
            self.service.stats["app_ack_confirmed"], 1
        )

        self.assertEqual(
            self.service.pending_application_acks, {}
        )


    def test_application_ack_publish_failure(self):

        self.client.publish.return_value.rc = (
            mqtt.MQTT_ERR_NO_CONN
        )

        self.receive()

        self.client.ack.assert_not_called()

        self.assertTrue(
            self.service.recovery_required.is_set()
        )

        self.assertEqual(
            self.service.stats["app_ack_errors"], 1
        )


    def test_application_ack_publish_exception(self):

        self.client.publish.side_effect = RuntimeError(
            "Simulated publish failure"
        )

        self.receive()

        self.client.ack.assert_not_called()

        self.assertTrue(
            self.service.recovery_required.is_set()
        )

        self.assertEqual(
            self.service.stats["app_ack_errors"], 1
        )


    def test_application_ack_not_sent_for_status(self):

        self.message.topic = "fs/FS-GBT-TEST-01/status"

        self.process.return_value = {
            "outcome": "event_inserted",
            "message_type": "status",
            "event_id": 1,
        }

        self.receive()

        self.client.publish.assert_not_called()
        self.client.ack.assert_called_once_with(10, 1)


    def test_application_ack_not_sent_for_rejection(self):

        for error in (
            InvalidIngressMessage("Invalid payload"),
            SampleConflictError("Conflict"),
        ):

            with self.subTest(error=type(error).__name__):

                self.process.side_effect = error

                self.receive()

                self.client.publish.assert_not_called()

        self.assertEqual(self.service.stats["invalid"], 1)
        self.assertEqual(self.service.stats["conflict"], 1)


if __name__ == "__main__":
    unittest.main()
