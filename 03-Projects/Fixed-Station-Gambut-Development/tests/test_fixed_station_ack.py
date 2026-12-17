import json
import unittest

from subscriber.fixed_station_ack import (
    build_success_ack,
)


class TestFixedStationACK(unittest.TestCase):

    def setUp(self):

        self.result = {
            "outcome": "inserted",
            "message_type": "data",
            "station_id": "FS-GBT-TEST-01",
            "sample_id": "FS-GBT-TEST-01-000412",
        }

    def test_inserted_ack(self):

        ack = build_success_ack(self.result)

        self.assertEqual(
            json.loads(ack["payload"]),
            {
                "sid": self.result["sample_id"],
                "ok": True,
            },
        )

    def test_duplicate_ack(self):

        self.result["outcome"] = "duplicate"

        ack = build_success_ack(self.result)

        self.assertEqual(
            json.loads(ack["payload"]),
            {
                "sid": self.result["sample_id"],
                "ok": True,
                "dup": True,
            },
        )

    def test_ack_topic(self):

        ack = build_success_ack(self.result)

        self.assertEqual(
            ack["topic"],
            "fs/FS-GBT-TEST-01/ack",
        )

    def test_mqtt_configuration(self):

        ack = build_success_ack(self.result)

        self.assertEqual(ack["qos"], 1)
        self.assertIs(ack["retain"], False)
        self.assertIsInstance(ack["payload"], bytes)

    def test_status_rejected(self):

        self.result["message_type"] = "status"
        self.result["outcome"] = "event_inserted"

        with self.assertRaises(ValueError):
            build_success_ack(self.result)

    def test_failure_outcomes_rejected(self):

        for outcome in (
            "invalid",
            "conflict",
            "database_error",
            "commit_failed",
            "unknown",
            None,
        ):
            with self.subTest(outcome=outcome):

                self.result["outcome"] = outcome

                with self.assertRaises(ValueError):
                    build_success_ack(self.result)

    def test_station_mismatch_rejected(self):

        self.result["sample_id"] = (
            "FS-GBT-OTHER-01-000412"
        )

        with self.assertRaises(ValueError):
            build_success_ack(self.result)

    def test_invalid_sample_ids(self):

        for sample_id in (
            None,
            "",
            "FS-GBT-TEST-01-412",
            "FS-GBT-TEST-01-abcdef",
            "FS-GBT-TEST-01-1000000",
        ):
            with self.subTest(sample_id=sample_id):

                self.result["sample_id"] = sample_id

                with self.assertRaises(ValueError):
                    build_success_ack(self.result)

    def test_missing_identity_fields(self):

        for field in ("station_id", "sample_id"):

            with self.subTest(field=field):

                result = self.result.copy()
                del result[field]

                with self.assertRaises(ValueError):
                    build_success_ack(result)


if __name__ == "__main__":
    unittest.main()
