"""Fixed Station Gambut MQTT contract - Draft v0.2."""

SCHEMA_VERSION = 1

MQTT_QOS = 1
MQTT_RETAIN = False

DATA_TOPIC_FILTER = "fs/+/data"
STATUS_TOPIC_FILTER = "fs/+/status"

INGRESS_TOPIC_FILTERS = (
    DATA_TOPIC_FILTER,
    STATUS_TOPIC_FILTER,
)


def validate_station_id(station_id):
    if not isinstance(station_id, str) or not station_id:
        raise ValueError("Invalid station ID")

    if any(char in station_id for char in ("/", "+", "#", "\x00")):
        raise ValueError("Invalid station ID")

    return station_id


def build_data_topic(station_id):
    station_id = validate_station_id(station_id)
    return f"fs/{station_id}/data"


def build_status_topic(station_id):
    station_id = validate_station_id(station_id)
    return f"fs/{station_id}/status"


def build_ack_topic(station_id):
    station_id = validate_station_id(station_id)
    return f"fs/{station_id}/ack"


def parse_ingress_topic(topic):
    if not isinstance(topic, str):
        raise ValueError("Invalid MQTT topic")

    parts = topic.split("/")

    if len(parts) != 3:
        raise ValueError("Invalid MQTT topic structure")

    prefix, station_id, message_type = parts

    if prefix != "fs":
        raise ValueError("Unsupported topic prefix")

    validate_station_id(station_id)

    if message_type not in ("data", "status"):
        raise ValueError("Unsupported ingress message type")

    return station_id, message_type
