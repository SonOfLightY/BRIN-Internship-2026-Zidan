"""MQTT transport for Fixed Station Gambut simulator."""

from contextlib import closing
from queue import Queue, Empty
from threading import Event
from time import monotonic

import paho.mqtt.client as mqtt

from publisher.fixed_station_simulator import (
    STATION_ID,
    DATA_TOPIC,
    ACK_TOPIC,
    open_queue,
)

from subscriber.fixed_station_mqtt import connect_broker
from subscriber.fixed_station_validator import decode_payload


ACK_TIMEOUT = 30


def get_pending_records():

    with closing(open_queue()) as conn:

        return conn.execute("""
            SELECT sample_id, payload
            FROM local_queue
            WHERE state = 'PENDING'
            ORDER BY seq
        """).fetchall()


def retire_sample(sample_id):

    with closing(open_queue()) as conn:

        with conn:

            result = conn.execute("""
                UPDATE local_queue
                SET state = 'RETIRED'
                WHERE sample_id = ?
                AND state = 'PENDING'
            """, (sample_id,))

            if result.rowcount != 1:
                raise RuntimeError("Unexpected queue state")


def wait_for_ack(inbox, sample_id):

    deadline = monotonic() + ACK_TIMEOUT

    while True:

        remaining = deadline - monotonic()

        if remaining <= 0:
            raise TimeoutError("Application ACK timeout")

        try:
            topic, payload, qos, retain = inbox.get(
                timeout=remaining
            )

        except Empty:
            raise TimeoutError(
                "Application ACK timeout"
            ) from None

        if topic != ACK_TOPIC or qos != 1 or retain:
            continue

        try:
            ack = decode_payload(payload)

        except ValueError:
            continue

        if ack.get("sid") != sample_id:
            continue

        if ack.get("ok") is not True:
            continue

        if "dup" in ack and ack["dup"] is not True:
            continue

        return ack


def send_pending():

    records = get_pending_records()

    print("Pending records:", len(records))

    if not records:
        print("[INFO] No pending records to send")
        return 0

    inbox = Queue()
    ready = Event()

    state = {"subscribed": False}

    def on_connect(
        client, userdata, flags,
        reason_code, properties
    ):

        print("MQTT connection:", reason_code)

        if reason_code != 0:
            ready.set()
            return

        rc, mid = client.subscribe(
            ACK_TOPIC,
            qos=1,
        )

        if rc != mqtt.MQTT_ERR_SUCCESS:
            ready.set()

    def on_subscribe(
        client, userdata, mid,
        reason_codes, properties
    ):

        state["subscribed"] = (
            len(reason_codes) == 1
            and reason_codes[0] == 1
        )

        ready.set()

    def on_message(client, userdata, message):

        inbox.put((
            message.topic,
            message.payload,
            message.qos,
            message.retain,
        ))

    client = mqtt.Client(
        callback_api_version=mqtt.CallbackAPIVersion.VERSION2,
        client_id=f"{STATION_ID}-DEVICE",
        clean_session=True,
        protocol=mqtt.MQTTv311,
        reconnect_on_failure=False,
    )

    client.on_connect = on_connect
    client.on_subscribe = on_subscribe
    client.on_message = on_message

    sent = 0

    try:

        if connect_broker(client) != mqtt.MQTT_ERR_SUCCESS:
            raise RuntimeError("Broker connection failed")

        client.loop_start()

        if not ready.wait(10) or not state["subscribed"]:
            raise RuntimeError("ACK subscription failed")

        print("[PASS] ACK subscription ready")

        for sample_id, payload in records:

            print("\nSending:", sample_id)

            info = client.publish(
                DATA_TOPIC,
                payload,
                qos=1,
                retain=False,
            )

            if info.rc != mqtt.MQTT_ERR_SUCCESS:
                raise RuntimeError("Publish failed")

            info.wait_for_publish(timeout=10)

            if not info.is_published():
                raise TimeoutError("MQTT PUBACK timeout")

            print("[PASS] MQTT PUBACK received")

            ack = wait_for_ack(
                inbox,
                sample_id,
            )

            print("Application ACK:", ack)

            retire_sample(sample_id)

            sent += 1

            print("[PASS] State changed to RETIRED")

    finally:

        client.disconnect()
        client.loop_stop()

    print("\nRetired this session:", sent)

    return sent


if __name__ == "__main__":

    try:
        send_pending()

    except Exception as error:

        print("[FAIL]", error)
        print("[INFO] Unconfirmed records remain PENDING")

        raise SystemExit(1)
