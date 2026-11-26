
import json
import math

from datetime import datetime


# ==========================================
# CUSTOM VALIDATION ERROR
# ==========================================

class TelemetryValidationError(ValueError):
    pass


# ==========================================
# REQUIRED TELEMETRY FIELDS
# ==========================================

REQUIRED_FIELDS = (
    "schema_version",
    "station_id",
    "message_id",
    "sequence_number",
    "data_type",
    "window_start",
    "window_end",
    "position",
    "sensors"
)

REQUIRED_SENSOR_FIELDS = (
    "id",
    "value",
    "unit",
    "status"
)


# ==========================================
# VALIDATION HELPERS
# ==========================================

def validate_string(value, field_name):

    if not isinstance(value, str) or not value.strip():
        raise TelemetryValidationError(
            f"{field_name} must be a non-empty string"
        )


def validate_timestamp(value, field_name):

    validate_string(value, field_name)

    try:
        timestamp = datetime.fromisoformat(value)

    except ValueError:
        raise TelemetryValidationError(
            f"{field_name} is not a valid timestamp"
        )

    if timestamp.utcoffset() is None:
        raise TelemetryValidationError(
            f"{field_name} must include a timezone"
        )

    return timestamp


def reject_invalid_constant(value):

    raise TelemetryValidationError(
        f"Invalid JSON numeric constant: {value}"
    )


# ==========================================
# MAIN TELEMETRY VALIDATOR
# ==========================================

def validate_telemetry(payload, topic):

    # 1. Decode and parse JSON

    try:

        data = json.loads(
            payload.decode("utf-8"),
            parse_constant=reject_invalid_constant
        )

    except UnicodeDecodeError:

        raise TelemetryValidationError(
            "Payload is not valid UTF-8"
        )

    except json.JSONDecodeError:

        raise TelemetryValidationError(
            "Payload is not valid JSON"
        )

    # 2. Validate JSON object

    if not isinstance(data, dict):

        raise TelemetryValidationError(
            "Telemetry must be a JSON object"
        )

    # 3. Check required fields

    for field in REQUIRED_FIELDS:

        if field not in data:

            raise TelemetryValidationError(
                f"Missing required field: {field}"
            )

    # 4. Validate schema version

    if data["schema_version"] != "1.0":

        raise TelemetryValidationError(
            "Unsupported schema version"
        )

    # 5. Validate station and message identity

    validate_string(
        data["station_id"],
        "station_id"
    )

    validate_string(
        data["message_id"],
        "message_id"
    )

    # 6. Validate sequence number

    sequence = data["sequence_number"]

    if (
        type(sequence) is not int
        or sequence < 1
        or sequence > 9223372036854775807
    ):

        raise TelemetryValidationError(
            "Invalid sequence_number"
        )

    # 7. Validate data type

    if data["data_type"] not in ("dummy", "actual"):

        raise TelemetryValidationError(
            "Invalid data_type"
        )

    # 8. Validate MQTT topic

    expected_topic = (
        f"fixed-station/"
        f"{data['station_id']}/telemetry"
    )

    if "/" in data["station_id"] or topic != expected_topic:

        raise TelemetryValidationError(
            "MQTT topic and station_id do not match"
        )

    # 9. Validate measurement timestamps

    window_start = validate_timestamp(
        data["window_start"],
        "window_start"
    )

    window_end = validate_timestamp(
        data["window_end"],
        "window_end"
    )

    if window_end < window_start:

        raise TelemetryValidationError(
            "Invalid measurement window"
        )

    # 10. Validate position

    if (
        data["position"] is not None
        and not isinstance(data["position"], dict)
    ):

        raise TelemetryValidationError(
            "Position must be an object or null"
        )

    # 11. Validate sensor array

    sensors = data["sensors"]

    if not isinstance(sensors, list) or not sensors:

        raise TelemetryValidationError(
            "Sensors must be a non-empty array"
        )

    sensor_ids = set()

    for sensor in sensors:

        if not isinstance(sensor, dict):

            raise TelemetryValidationError(
                "Each sensor must be an object"
            )

        for field in REQUIRED_SENSOR_FIELDS:

            if field not in sensor:

                raise TelemetryValidationError(
                    f"Missing sensor field: {field}"
                )

        validate_string(sensor["id"], "sensor.id")
        validate_string(sensor["unit"], "sensor.unit")
        validate_string(sensor["status"], "sensor.status")

        value = sensor["value"]

        if type(value) not in (int, float):

            raise TelemetryValidationError(
                "Sensor value must be numeric"
            )

        try:
            finite = math.isfinite(value)
        except OverflowError:
            finite = False

        if not finite:

            raise TelemetryValidationError(
                "Sensor value must be finite"
            )

        if sensor["id"] in sensor_ids:

            raise TelemetryValidationError(
                f"Duplicate sensor ID: {sensor['id']}"
            )

        sensor_ids.add(sensor["id"])

    return data
