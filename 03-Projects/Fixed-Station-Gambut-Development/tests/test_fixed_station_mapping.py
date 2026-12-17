import unittest

from datetime import datetime, timezone, timedelta

from publisher.fixed_station_payload import (
    build_example_payload,
    encode_payload,
)

from subscriber.fixed_station_mapping import (
    map_ingress_message,
    BIGINT_MAX,
    COUNTER_FIELDS,
)


class TestFixedStationMapping(unittest.TestCase):

    def setUp(self):
        self.payload = build_example_payload()

        self.topic = "fs/FS-GBT-TEST-01/data"

        self.received_at = datetime(
            2026, 12, 14, 3, 30,
            tzinfo=timezone.utc,
        )

    def map_data(self):
        return map_ingress_message(
            self.topic,
            encode_payload(self.payload),
            self.received_at,
        )

    def test_sample_columns(self):
        result = self.map_data()

        self.assertEqual(result["table"], "samples")

        values = result["values"]

        expected = {
            "sample_id", "station_id", "seq",
            "ts", "received_at", "schema_ver",
            "soil_pct_10", "soil_ma_10",
            "soil_pct_25", "soil_ma_25",
            "soil_pct_40", "soil_ma_40",
            "wind_ms", "wind_gust", "wind_dir",
            "vbat", "box_temp", "box_rh", "flags",
            "dev_fw", "dev_flash_pct",
            "dev_pending", "dev_missed_total",
            "dev_wr_retry_total", "dev_rtc_osf",
            "dev_reset", "dev_prev_sess_s",
            "dev_prev_fail", "dev_fail_streak",
            "dev_prev_rssi", "raw",
        }

        self.assertEqual(set(values), expected)
        self.assertEqual(len(values), 31)
        self.assertEqual(values["raw"], self.payload)
        self.assertIs(values["dev_rtc_osf"], False)

    def test_three_soil_depths(self):
        self.payload["soil"].extend([
            {"d": 40, "pct": 61.7, "ma": 13.9},
            {"d": 25, "pct": 52.3, "ma": 12.4},
        ])

        values = self.map_data()["values"]

        self.assertAlmostEqual(
            values["soil_pct_25"], 52.3, places=4
        )

        self.assertAlmostEqual(
            values["soil_pct_40"], 61.7, places=4
        )

    def test_absent_optional_sensors(self):
        del self.payload["box"]

        values = self.map_data()["values"]

        for field in (
            "soil_pct_25", "soil_ma_25",
            "soil_pct_40", "soil_ma_40",
            "box_temp", "box_rh",
        ):
            self.assertIsNone(values[field])

    def test_invalid_wind_mapping(self):
        self.payload["wind"] = {
            "ms": None,
            "gust": None,
            "dir": None,
        }

        self.payload["flags"] = 24

        values = self.map_data()["values"]

        self.assertIsNone(values["wind_ms"])
        self.assertIsNone(values["wind_gust"])
        self.assertIsNone(values["wind_dir"])
        self.assertEqual(values["flags"], 24)

    def test_invalid_soil_raw_current(self):
        self.payload["soil"][0]["pct"] = None
        self.payload["soil"][0]["ma"] = 2.1
        self.payload["flags"] = 1

        values = self.map_data()["values"]

        self.assertIsNone(values["soil_pct_10"])

        self.assertAlmostEqual(
            values["soil_ma_10"], 2.1, places=4
        )

    def test_status_mapping(self):
        payload = {
            "v": 1,
            "st": "FS-GBT-TEST-01",
            "ts": "2026-12-03T01:05:10Z",
            "event": "CYCLE_MISSED",
            "detail": "no_safe_slot",
            "flash_pct": 97,
        }

        result = map_ingress_message(
            "fs/FS-GBT-TEST-01/status",
            encode_payload(payload),
            self.received_at,
        )

        self.assertEqual(
            result["table"], "device_events"
        )

        values = result["values"]

        self.assertEqual(
            set(values),
            {
                "station_id", "ts", "received_at",
                "event", "detail", "raw",
            },
        )

        self.assertEqual(values["raw"]["flash_pct"], 97)

        self.assertNotIn("id", values)

    def test_status_null_timestamp(self):
        payload = {
            "v": 1,
            "st": "FS-GBT-TEST-01",
            "ts": None,
            "event": "RTC_FAULT",
        }

        result = map_ingress_message(
            "fs/FS-GBT-TEST-01/status",
            encode_payload(payload),
            self.received_at,
        )

        self.assertIsNone(result["values"]["ts"])

    def test_large_counters(self):
        self.payload["dev"]["missed_total"] = 4294967295

        self.payload["dev"]["wr_retry_total"] = BIGINT_MAX

        values = self.map_data()["values"]

        self.assertEqual(
            values["dev_missed_total"], 4294967295
        )

        self.assertEqual(
            values["dev_wr_retry_total"], BIGINT_MAX
        )

    def test_bigint_overflow(self):
        for field in COUNTER_FIELDS:
            with self.subTest(field=field):
                self.payload = build_example_payload()

                self.payload["dev"][field] = BIGINT_MAX + 1

                with self.assertRaises(ValueError):
                    self.map_data()

    def test_real_overflow_and_underflow(self):
        for value in (1e39, -1e39, 1e-50, 10**400):
            with self.subTest(value=value):
                self.payload["bat"] = value

                with self.assertRaises(ValueError):
                    self.map_data()

    def test_invalid_received_at(self):
        for value in (
            None,
            "2026-12-14T03:30:00Z",
            datetime(2026, 12, 14, 3, 30),
        ):
            with self.subTest(value=value):
                self.received_at = value

                with self.assertRaises(ValueError):
                    self.map_data()

    def test_received_at_timezone_conversion(self):
        self.received_at = datetime(
            2026, 12, 14, 10, 30,
            tzinfo=timezone(timedelta(hours=7)),
        )

        values = self.map_data()["values"]

        self.assertEqual(
            values["received_at"],
            datetime(
                2026, 12, 14, 3, 30,
                tzinfo=timezone.utc,
            ),
        )

        self.assertIs(
            values["received_at"].tzinfo,
            timezone.utc,
        )

    def test_invalid_ingress_rejected(self):
        self.payload["sid"] = "wrong-id"

        with self.assertRaises(ValueError):
            self.map_data()


if __name__ == "__main__":
    unittest.main()
