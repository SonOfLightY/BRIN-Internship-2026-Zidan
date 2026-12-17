import json
import unittest

from publisher.fixed_station_payload import (
    build_example_payload,
    encode_payload,
)


class TestFixedStationPayload(unittest.TestCase):

    def test_example_fields(self):
        payload = build_example_payload()

        self.assertEqual(
            set(payload),
            {
                "v", "st", "sid", "seq", "ts",
                "soil", "wind", "bat", "box",
                "flags", "dev",
            },
        )

        self.assertEqual(payload["v"], 1)
        self.assertEqual(payload["soil"][0]["d"], 10)
        self.assertEqual(payload["flags"], 0)

    def test_json_round_trip(self):
        payload = build_example_payload()
        encoded = encode_payload(payload)

        self.assertIsInstance(encoded, bytes)
        self.assertEqual(json.loads(encoded), payload)

    def test_example_payload_size(self):
        payload = build_example_payload()
        encoded = encode_payload(payload)

        self.assertLess(len(encoded), 500)

    def test_null_preserved(self):
        payload = build_example_payload()
        payload["wind"]["ms"] = None

        decoded = json.loads(encode_payload(payload))

        self.assertIsNone(decoded["wind"]["ms"])

    def test_reject_non_finite_numbers(self):
        for value in (float("nan"), float("inf")):
            with self.subTest(value=value):
                payload = build_example_payload()
                payload["bat"] = value

                with self.assertRaises(ValueError):
                    encode_payload(payload)

    def test_reject_non_object_payload(self):
        with self.assertRaises(ValueError):
            encode_payload([])

    def test_fresh_payload(self):
        first = build_example_payload()
        first["soil"][0]["pct"] = 99

        second = build_example_payload()

        self.assertEqual(second["soil"][0]["pct"], 47.2)


if __name__ == "__main__":
    unittest.main()
