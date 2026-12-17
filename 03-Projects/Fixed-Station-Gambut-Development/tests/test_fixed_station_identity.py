import unittest

from publisher.fixed_station_payload import build_example_payload

from subscriber.fixed_station_contract import build_data_topic

from subscriber.fixed_station_identity import (
    build_sample_id,
    validate_sequence,
    validate_sample_identity,
)


class TestFixedStationIdentity(unittest.TestCase):

    def setUp(self):
        self.payload = build_example_payload()
        self.topic = build_data_topic(self.payload["st"])

    def test_build_sample_id(self):
        self.assertEqual(
            build_sample_id("FS-GBT-TEST-01", 412),
            "FS-GBT-TEST-01-000412",
        )

    def test_sequence_boundaries(self):
        self.assertEqual(validate_sequence(0), 0)
        self.assertEqual(validate_sequence(999999), 999999)

    def test_invalid_sequence(self):
        invalid_values = (
            -1, 1000000, 1.5, "412", None, True, False,
        )

        for value in invalid_values:
            with self.subTest(value=value):
                with self.assertRaises(ValueError):
                    validate_sequence(value)

    def test_valid_identity(self):
        result = validate_sample_identity(
            self.topic,
            self.payload,
        )

        self.assertEqual(
            result["sample_id"],
            self.payload["sid"],
        )

    def test_station_mismatch(self):
        with self.assertRaises(ValueError):
            validate_sample_identity(
                "fs/FS-GBT-OTHER-01/data",
                self.payload,
            )

    def test_sample_id_mismatch(self):
        self.payload["sid"] = "FS-GBT-TEST-01-000999"

        with self.assertRaises(ValueError):
            validate_sample_identity(
                self.topic,
                self.payload,
            )

    def test_invalid_schema_version(self):
        for version in (0, 2, "1", True, 1.0, None):
            with self.subTest(version=version):
                self.payload["v"] = version

                with self.assertRaises(ValueError):
                    validate_sample_identity(
                        self.topic,
                        self.payload,
                    )

    def test_missing_identity_fields(self):
        for field in ("v", "st", "sid", "seq"):
            with self.subTest(field=field):
                payload = build_example_payload()
                del payload[field]

                with self.assertRaises(ValueError):
                    validate_sample_identity(
                        self.topic,
                        payload,
                    )

    def test_retransmission_identity(self):
        first = validate_sample_identity(
            self.topic,
            self.payload,
        )

        second = validate_sample_identity(
            self.topic,
            self.payload,
        )

        self.assertEqual(first, second)

    def test_out_of_order_sequence(self):
        for sequence in (412, 413, 410):
            payload = build_example_payload()
            payload["seq"] = sequence

            payload["sid"] = build_sample_id(
                payload["st"],
                sequence,
            )

            result = validate_sample_identity(
                self.topic,
                payload,
            )

            self.assertEqual(result["sequence"], sequence)

    def test_reject_non_data_topic(self):
        for message_type in ("status", "ack"):
            with self.subTest(message_type=message_type):
                with self.assertRaises(ValueError):
                    validate_sample_identity(
                        f"fs/FS-GBT-TEST-01/{message_type}",
                        self.payload,
                    )


if __name__ == "__main__":
    unittest.main()
