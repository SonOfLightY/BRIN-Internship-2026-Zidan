import unittest

from publisher.fixed_station_payload import build_example_payload

from subscriber.fixed_station_health import (
    validate_device_health,
    validate_status_payload,
    REQUIRED_DEV_FIELDS,
    STATUS_EVENTS,
)


class TestFixedStationHealth(unittest.TestCase):

    def setUp(self):
        self.payload = build_example_payload()

        self.topic = "fs/FS-GBT-TEST-01/status"

        self.status = {
            "v": 1,
            "st": "FS-GBT-TEST-01",
            "ts": "2026-12-03T01:05:10Z",
            "event": "CYCLE_MISSED",
            "detail": "no_safe_slot",
            "flash_pct": 97,
        }

    def test_valid_device_health(self):
        result = validate_device_health(self.payload)

        self.assertEqual(result["flash_pct"], 42)
        self.assertEqual(result["prev_rssi"], 18)
        self.assertEqual(result["rtc_osf"], 0)

    def test_missing_device_fields(self):
        for field in REQUIRED_DEV_FIELDS:
            with self.subTest(field=field):
                payload = build_example_payload()
                del payload["dev"][field]

                with self.assertRaises(ValueError):
                    validate_device_health(payload)

    def test_invalid_dev_object(self):
        for value in (None, [], "invalid"):
            with self.subTest(value=value):
                self.payload["dev"] = value

                with self.assertRaises(ValueError):
                    validate_device_health(self.payload)

    def test_invalid_counters(self):
        fields = (
            "pending",
            "missed_total",
            "wr_retry_total",
            "prev_sess_s",
            "fail_streak",
        )

        for field in fields:
            for value in (-1, True, 1.5, "3", None):
                with self.subTest(field=field, value=value):
                    payload = build_example_payload()
                    payload["dev"][field] = value

                    with self.assertRaises(ValueError):
                        validate_device_health(payload)

    def test_flash_percentage(self):
        for value in (0, 100):
            self.payload["dev"]["flash_pct"] = value
            validate_device_health(self.payload)

        for value in (-1, 101, True, "42"):
            with self.subTest(value=value):
                self.payload["dev"]["flash_pct"] = value

                with self.assertRaises(ValueError):
                    validate_device_health(self.payload)

    def test_invalid_rtc_osf(self):
        for value in (-1, 2, True, "0", None):
            with self.subTest(value=value):
                self.payload["dev"]["rtc_osf"] = value

                with self.assertRaises(ValueError):
                    validate_device_health(self.payload)

    def test_invalid_reset_reason(self):
        self.payload["dev"]["reset"] = "UNKNOWN"

        with self.assertRaises(ValueError):
            validate_device_health(self.payload)

    def test_invalid_failure_stage(self):
        self.payload["dev"]["prev_fail"] = "unknown"

        with self.assertRaises(ValueError):
            validate_device_health(self.payload)

    def test_rssi_values(self):
        for value in (0, 18, 31, 99):
            self.payload["dev"]["prev_rssi"] = value
            validate_device_health(self.payload)

        for value in (-1, 32, 50, 100, True, None):
            with self.subTest(value=value):
                self.payload["dev"]["prev_rssi"] = value

                with self.assertRaises(ValueError):
                    validate_device_health(self.payload)

    def test_valid_status_events(self):
        for event in STATUS_EVENTS:
            with self.subTest(event=event):
                self.status["event"] = event

                result = validate_status_payload(
                    self.topic,
                    self.status,
                )

                self.assertEqual(result["event"], event)

    def test_optional_status_fields(self):
        del self.status["detail"]
        del self.status["flash_pct"]

        result = validate_status_payload(
            self.topic,
            self.status,
        )

        self.assertIsNone(result["detail"])
        self.assertIsNone(result["flash_pct"])

    def test_null_status_timestamp(self):
        self.status["event"] = "RTC_FAULT"
        self.status["ts"] = None

        result = validate_status_payload(
            self.topic,
            self.status,
        )

        self.assertIsNone(result["timestamp"])

    def test_invalid_status_identity(self):
        for field, value in (
            ("st", "FS-OTHER-01"),
            ("v", 2),
            ("v", True),
        ):
            with self.subTest(field=field, value=value):
                status = self.status.copy()
                status[field] = value

                with self.assertRaises(ValueError):
                    validate_status_payload(
                        self.topic,
                        status,
                    )

    def test_invalid_status_fields(self):
        for field, value in (
            ("event", "UNKNOWN"),
            ("event", []),
            ("detail", 123),
            ("flash_pct", 101),
            ("ts", "invalid"),
        ):
            with self.subTest(field=field, value=value):
                status = self.status.copy()
                status[field] = value

                with self.assertRaises(ValueError):
                    validate_status_payload(
                        self.topic,
                        status,
                    )

        for field in ("v", "st", "ts", "event"):
            with self.subTest(missing=field):
                status = self.status.copy()
                del status[field]

                with self.assertRaises(ValueError):
                    validate_status_payload(
                        self.topic,
                        status,
                    )

    def test_reject_non_status_topic(self):
        for kind in ("data", "ack"):
            with self.subTest(kind=kind):
                with self.assertRaises(ValueError):
                    validate_status_payload(
                        f"fs/FS-GBT-TEST-01/{kind}",
                        self.status,
                    )


if __name__ == "__main__":
    unittest.main()
