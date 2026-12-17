import unittest
from datetime import datetime, timezone

from publisher.fixed_station_payload import build_example_payload

from subscriber.fixed_station_timestamp import (
    parse_utc_timestamp,
    validate_data_timestamp,
    validate_status_timestamp,
)


class TestFixedStationTimestamp(unittest.TestCase):

    def test_valid_data_timestamp(self):
        payload = build_example_payload()

        result = validate_data_timestamp(payload)

        self.assertEqual(
            result,
            datetime(2026, 12, 3, 1, tzinfo=timezone.utc),
        )

    def test_explicit_utc_offset(self):
        self.assertEqual(
            parse_utc_timestamp("2026-12-03T01:00:00Z"),
            parse_utc_timestamp("2026-12-03T01:00:00+00:00"),
        )

    def test_missing_data_timestamp(self):
        with self.assertRaises(ValueError):
            validate_data_timestamp({})

    def test_null_data_timestamp(self):
        with self.assertRaises(ValueError):
            validate_data_timestamp({"ts": None})

    def test_invalid_timestamp_formats(self):
        invalid_values = (
            "",
            None,
            123456789,
            "2026-12-03",
            "2026-12-03T01:00:00",
            "2026-12-03T08:00:00+07:00",
            "2026-02-30T01:00:00Z",
            "2026-13-03T01:00:00Z",
            "2026-12-03T25:00:00Z",
            "2026-12-03T01:00:00Z extra",
        )

        for value in invalid_values:
            with self.subTest(value=value):
                with self.assertRaises(ValueError):
                    parse_utc_timestamp(value)

    def test_invalid_hourly_slot(self):
        invalid_values = (
            "2026-12-03T01:05:00Z",
            "2026-12-03T01:00:01Z",
            "2026-12-03T01:59:59Z",
        )

        for value in invalid_values:
            with self.subTest(value=value):
                with self.assertRaises(ValueError):
                    validate_data_timestamp({"ts": value})

    def test_accept_delayed_data(self):
        result = validate_data_timestamp(
            {"ts": "2026-12-01T01:00:00Z"}
        )

        self.assertEqual(
            result,
            datetime(2026, 12, 1, 1, tzinfo=timezone.utc),
        )

    def test_valid_status_timestamp(self):
        result = validate_status_timestamp(
            {"ts": "2026-12-03T01:05:10Z"}
        )

        self.assertEqual(result.minute, 5)
        self.assertEqual(result.second, 10)

    def test_null_status_timestamp(self):
        self.assertIsNone(
            validate_status_timestamp({"ts": None})
        )

    def test_missing_status_timestamp(self):
        with self.assertRaises(ValueError):
            validate_status_timestamp({})


if __name__ == "__main__":
    unittest.main()
