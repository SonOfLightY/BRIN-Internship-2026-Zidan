import unittest

from publisher.fixed_station_payload import (
    build_example_payload,
    encode_payload,
)

from publisher.measure_fixed_station_payload import build_scenarios

from subscriber.fixed_station_validator import (
    decode_payload,
    validate_ingress_message,
)


class TestFixedStationValidator(unittest.TestCase):

    def setUp(self):
        self.payload = build_example_payload()
        self.topic = "fs/FS-GBT-TEST-01/data"

    def validate_data(self):
        return validate_ingress_message(
            self.topic,
            encode_payload(self.payload),
        )

    def test_valid_data(self):
        result = self.validate_data()

        self.assertEqual(result["message_type"], "data")
        self.assertEqual(result["sample_id"], self.payload["sid"])
        self.assertEqual(result["sequence"], 412)
        self.assertEqual(result["raw_payload"], self.payload)

    def test_all_valid_ingress_scenarios(self):
        count = 0

        for name, kind, payload in build_scenarios():

            if kind not in ("DATA", "STATUS"):
                continue

            with self.subTest(scenario=name):
                topic = f"fs/{payload['st']}/{kind.lower()}"

                result = validate_ingress_message(
                    topic,
                    encode_payload(payload),
                )

                self.assertEqual(
                    result["message_type"],
                    kind.lower(),
                )

                self.assertEqual(
                    result["raw_payload"],
                    payload,
                )

                count += 1

        self.assertEqual(count, 8)

    def test_invalid_identity(self):
        self.payload["sid"] = "wrong-id"

        with self.assertRaises(ValueError):
            self.validate_data()

    def test_invalid_timestamp(self):
        self.payload["ts"] = "2026-12-03T01:05:00Z"

        with self.assertRaises(ValueError):
            self.validate_data()

    def test_invalid_sensor_flags(self):
        self.payload["bat"] = None

        with self.assertRaises(ValueError):
            self.validate_data()

    def test_invalid_device_health(self):
        self.payload["dev"]["prev_rssi"] = 50

        with self.assertRaises(ValueError):
            self.validate_data()

    def test_invalid_status_identity(self):
        status = {
            "v": 1,
            "st": "FS-OTHER-01",
            "ts": None,
            "event": "RTC_FAULT",
        }

        with self.assertRaises(ValueError):
            validate_ingress_message(
                "fs/FS-GBT-TEST-01/status",
                encode_payload(status),
            )

    def test_unsupported_topics(self):
        topics = (
            "fs/FS-GBT-TEST-01/ack",
            "fs/FS-GBT-TEST-01/unknown",
            "fixed-station/FS-DEV-TEST-01/telemetry",
        )

        for topic in topics:
            with self.subTest(topic=topic):
                with self.assertRaises(ValueError):
                    validate_ingress_message(
                        topic,
                        encode_payload(self.payload),
                    )

    def test_invalid_json(self):
        invalid_values = (
            b"not-json",
            b"",
            b"\xff",
            b"[]",
            b"null",
            b'{"v":1,}',
            '{"v":1}',
        )

        for value in invalid_values:
            with self.subTest(value=value):
                with self.assertRaises(ValueError):
                    decode_payload(value)

    def test_duplicate_json_keys(self):
        invalid_values = (
            b'{"seq":412,"seq":413}',
            b'{"dev":{"pending":1,"pending":2}}',
        )

        for value in invalid_values:
            with self.subTest(value=value):
                with self.assertRaises(ValueError):
                    decode_payload(value)

    def test_nonfinite_json_numbers(self):
        invalid_values = (
            b'{"bat":NaN}',
            b'{"bat":Infinity}',
            b'{"bat":-Infinity}',
            b'{"bat":1e999}',
        )

        for value in invalid_values:
            with self.subTest(value=value):
                with self.assertRaises(ValueError):
                    decode_payload(value)

    def test_invalid_json_strings(self):
        invalid_values = (
            br'{"detail":"\u0000"}',
            br'{"detail":"\ud800"}',
        )

        for value in invalid_values:
            with self.subTest(value=value):
                with self.assertRaises(ValueError):
                    decode_payload(value)


if __name__ == "__main__":
    unittest.main()
