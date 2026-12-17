"""MQTT configuration for Fixed Station Gambut Development."""

import paho.mqtt.client as mqtt

from subscriber.fixed_station_contract import (
    INGRESS_TOPIC_FILTERS,
    MQTT_QOS,
)


BROKER_HOST = "127.0.0.1"
BROKER_PORT = 1885

CLIENT_ID = "FS-GBT-INGESTION-DEV-01"

KEEP_ALIVE = 60

RECONNECT_MIN_DELAY = 1
RECONNECT_MAX_DELAY = 30

SUBSCRIPTION_TIMEOUT = 10


def build_subscriptions():
    """Return DATA and STATUS topic subscriptions."""

    return [
        (topic, MQTT_QOS)
        for topic in INGRESS_TOPIC_FILTERS
    ]


def create_mqtt_client(
    *,
    client_id=CLIENT_ID,
    clean_session=False,
):
    """Create a configured MQTT client."""

    client = mqtt.Client(
        callback_api_version=mqtt.CallbackAPIVersion.VERSION2,
        client_id=client_id,
        clean_session=clean_session,
        protocol=mqtt.MQTTv311,
        reconnect_on_failure=True,
        manual_ack=True,
    )

    client.reconnect_delay_set(
        min_delay=RECONNECT_MIN_DELAY,
        max_delay=RECONNECT_MAX_DELAY,
    )

    return client


def subscribe_ingress(client):
    """Subscribe to both Fixed Station ingress topics."""

    return client.subscribe(
        build_subscriptions()
    )


def subscriptions_granted(reason_codes):
    """Require every subscription to be granted at QoS 1."""

    return (
        len(reason_codes) == len(INGRESS_TOPIC_FILTERS)
        and all(
            code == MQTT_QOS
            for code in reason_codes
        )
    )


def connect_broker(client):
    """Connect only to the Development MQTT broker."""

    return client.connect(
        BROKER_HOST,
        BROKER_PORT,
        KEEP_ALIVE,
    )
