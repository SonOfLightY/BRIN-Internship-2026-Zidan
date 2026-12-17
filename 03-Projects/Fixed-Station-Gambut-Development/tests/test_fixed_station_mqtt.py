import unittest

from unittest.mock import Mock, patch

import paho.mqtt.client as mqtt

from subscriber.fixed_station_mqtt import (
    BROKER_HOST,
    BROKER_PORT,
    CLIENT_ID,
    KEEP_ALIVE,
    build_subscriptions,
    create_mqtt_client,
    subscribe_ingress,
    subscriptions_granted,
    connect_broker,
)


class TestFixedStationMQTT(unittest.TestCase):

    def test_development_configuration(self):
        self.assertEqual(BROKER_HOST, "127.0.0.1")
        self.assertEqual(BROKER_PORT, 1885)
        self.assertEqual(
            CLIENT_ID,
            "FS-GBT-INGESTION-DEV-01",
        )
        self.assertEqual(KEEP_ALIVE, 60)

    def test_subscription_filters(self):
        self.assertEqual(
            build_subscriptions(),
            [
                ("fs/+/data", 1),
                ("fs/+/status", 1),
            ],
        )

    @patch("subscriber.fixed_station_mqtt.mqtt.Client")
    def test_mqtt_client_configuration(self, factory):
        client = create_mqtt_client()

        factory.assert_called_once_with(
            callback_api_version=mqtt.CallbackAPIVersion.VERSION2,
            client_id=CLIENT_ID,
            clean_session=False,
            protocol=mqtt.MQTTv311,
            reconnect_on_failure=True,
            manual_ack=True,
        )

        client.reconnect_delay_set.assert_called_once_with(
            min_delay=1,
            max_delay=30,
        )

    def test_subscribe_ingress(self):
        client = Mock()

        subscribe_ingress(client)

        client.subscribe.assert_called_once_with(
            [
                ("fs/+/data", 1),
                ("fs/+/status", 1),
            ]
        )

    def test_subscription_granted(self):
        self.assertTrue(
            subscriptions_granted([1, 1])
        )

        for codes in (
            [],
            [1],
            [0, 1],
            [1, 0],
            [1, 128],
            [128, 128],
            [1, 1, 1],
        ):
            with self.subTest(codes=codes):
                self.assertFalse(
                    subscriptions_granted(codes)
                )

    def test_connect_development_broker(self):
        client = Mock()

        connect_broker(client)

        client.connect.assert_called_once_with(
            "127.0.0.1",
            1885,
            60,
        )


if __name__ == "__main__":
    unittest.main()
