import unittest

from subscriber.fixed_station_contract import (
    SCHEMA_VERSION,
    MQTT_QOS,
    MQTT_RETAIN,
    INGRESS_TOPIC_FILTERS,
    build_data_topic,
    build_status_topic,
    build_ack_topic,
    parse_ingress_topic,
)


class TestFixedStationContract(unittest.TestCase):

    def test_mqtt_configuration(self):
        self.assertEqual(SCHEMA_VERSION, 1)
        self.assertEqual(MQTT_QOS, 1)
        self.assertFalse(MQTT_RETAIN)

    def test_subscription_filters(self):
        self.assertEqual(
            INGRESS_TOPIC_FILTERS,
            ("fs/+/data", "fs/+/status"),
        )

    def test_build_topics(self):
        station = "FS-GBT-TEST-01"

        self.assertEqual(
            build_data_topic(station),
            "fs/FS-GBT-TEST-01/data",
        )

        self.assertEqual(
            build_status_topic(station),
            "fs/FS-GBT-TEST-01/status",
        )

        self.assertEqual(
            build_ack_topic(station),
            "fs/FS-GBT-TEST-01/ack",
        )

    def test_parse_data_topic(self):
        self.assertEqual(
            parse_ingress_topic("fs/FS-GBT-TEST-01/data"),
            ("FS-GBT-TEST-01", "data"),
        )

    def test_parse_status_topic(self):
        self.assertEqual(
            parse_ingress_topic("fs/FS-GBT-TEST-01/status"),
            ("FS-GBT-TEST-01", "status"),
        )

    def test_invalid_ingress_topics(self):
        invalid_topics = (
            "fs/FS-GBT-TEST-01/ack",
            "fs/FS-GBT-TEST-01/unknown",
            "fs//data",
            "fs/+/data",
            "fs/#/status",
            "fs/FS-GBT-TEST-01/data/extra",
            "fixed-station/FS-DEV-TEST-01/telemetry",
        )

        for topic in invalid_topics:
            with self.subTest(topic=topic):
                with self.assertRaises(ValueError):
                    parse_ingress_topic(topic)

    def test_invalid_station_ids(self):
        invalid_ids = (
            "",
            None,
            "FS/GBT",
            "FS+GBT",
            "FS#GBT",
        )

        for station in invalid_ids:
            with self.subTest(station=station):
                with self.assertRaises(ValueError):
                    build_ack_topic(station)


if __name__ == "__main__":
    unittest.main()
