import unittest

from publisher.fixed_station_payload import build_example_payload

from subscriber.fixed_station_sensors import (
    validate_flags,
    validate_sensor_payload,
    FLAG_SOIL_10,
    FLAG_SOIL_25,
    FLAG_WIND_SPEED,
    FLAG_WIND_DIRECTION,
    FLAG_BATTERY,
    FLAG_BOX,
)


class TestFixedStationSensors(unittest.TestCase):

    def setUp(self):
        self.payload = build_example_payload()

    def test_normal_payload(self):
        self.assertEqual(
            validate_sensor_payload(self.payload),
            0,
        )

    def test_invalid_flag_values(self):
        for flags in (-1, 128, 255, 256, True, 1.5, "24", None):
            with self.subTest(flags=flags):
                with self.assertRaises(ValueError):
                    validate_flags(flags)

    def test_wind_failure(self):
        self.payload["wind"] = {
            "ms": None,
            "gust": None,
            "dir": None,
        }

        self.payload["flags"] = (
            FLAG_WIND_SPEED | FLAG_WIND_DIRECTION
        )

        self.assertEqual(
            validate_sensor_payload(self.payload),
            24,
        )

    def test_wind_shared_flag(self):
        self.payload["flags"] = FLAG_WIND_SPEED
        self.payload["wind"]["ms"] = None

        with self.assertRaises(ValueError):
            validate_sensor_payload(self.payload)

    def test_null_without_flag(self):
        self.payload["bat"] = None

        with self.assertRaises(ValueError):
            validate_sensor_payload(self.payload)

    def test_value_with_invalid_flag(self):
        self.payload["flags"] = FLAG_BATTERY

        with self.assertRaises(ValueError):
            validate_sensor_payload(self.payload)

    def test_battery_failure(self):
        self.payload["bat"] = None
        self.payload["flags"] = FLAG_BATTERY

        self.assertEqual(
            validate_sensor_payload(self.payload),
            32,
        )

    def test_valid_zero(self):
        self.payload["wind"]["ms"] = 0
        self.payload["wind"]["gust"] = 0
        self.payload["wind"]["dir"] = 0

        self.assertEqual(
            validate_sensor_payload(self.payload),
            0,
        )

    def test_soil_failure_with_raw_current(self):
        self.payload["soil"][0]["pct"] = None
        self.payload["soil"][0]["ma"] = 2.1
        self.payload["flags"] = FLAG_SOIL_10

        self.assertEqual(
            validate_sensor_payload(self.payload),
            1,
        )

    def test_absent_soil_with_invalid_flag(self):
        self.payload["flags"] = FLAG_SOIL_25

        with self.assertRaises(ValueError):
            validate_sensor_payload(self.payload)

    def test_invalid_soil_depth(self):
        self.payload["soil"][0]["d"] = 50

        with self.assertRaises(ValueError):
            validate_sensor_payload(self.payload)

    def test_duplicate_soil_depth(self):
        self.payload["soil"].append(
            self.payload["soil"][0].copy()
        )

        with self.assertRaises(ValueError):
            validate_sensor_payload(self.payload)

    def test_optional_box_absent(self):
        del self.payload["box"]

        self.assertEqual(
            validate_sensor_payload(self.payload),
            0,
        )

    def test_absent_box_with_invalid_flag(self):
        del self.payload["box"]
        self.payload["flags"] = FLAG_BOX

        with self.assertRaises(ValueError):
            validate_sensor_payload(self.payload)

    def test_box_failure(self):
        self.payload["box"] = {
            "t": None,
            "rh": None,
        }

        self.payload["flags"] = FLAG_BOX

        self.assertEqual(
            validate_sensor_payload(self.payload),
            64,
        )

    def test_invalid_wind_direction(self):
        for value in (-1, 360, 90.5, True):
            with self.subTest(value=value):
                self.payload["wind"]["dir"] = value

                with self.assertRaises(ValueError):
                    validate_sensor_payload(self.payload)

    def test_non_numeric_sensor_values(self):
        for value in ("12.6", True, float("nan"), float("inf")):
            with self.subTest(value=value):
                self.payload["bat"] = value

                with self.assertRaises(ValueError):
                    validate_sensor_payload(self.payload)

    def test_missing_sensor_field(self):
        del self.payload["wind"]["gust"]

        with self.assertRaises(ValueError):
            validate_sensor_payload(self.payload)


if __name__ == "__main__":
    unittest.main()
