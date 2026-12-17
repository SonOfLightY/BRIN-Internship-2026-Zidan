
import json
import random
import uuid
import time

from datetime import datetime, timedelta, timezone
from pathlib import Path
from threading import Event

import paho.mqtt.client as mqtt

# ==========================================
# MQTT BROKER CONFIGURATION
# ==========================================
BROKER_HOST = "127.0.0.1"
BROKER_PORT = 1885
KEEP_ALIVE = 60

STATION_ID = "FS-DEV-TEST-01"
CLIENT_ID = f"{STATION_ID}-PUBLISHER"

TOPIC = f"fixed-station/{STATION_ID}/telemetry"
QOS = 1

# ==========================================
# TELEMETRY CONFIGURATION
# ==========================================
SCHEMA_VERSION = "1.0"
MEASUREMENT_DURATION = 30

FAST_TEST_INTERVAL = 10
HOURLY_INTERVAL = 3600

WIB = timezone(timedelta(hours=7))

STATE_FILE = Path(__file__).resolve().parent / "publisher_state.json"

connection_event = Event()
connected = False


# ==========================================
# SEQUENCE NUMBER MANAGEMENT
# ==========================================
def get_next_sequence():

    last_sequence = 1

    if STATE_FILE.exists():
        state = json.loads(
            STATE_FILE.read_text(encoding="utf-8")
        )

        last_sequence = state["last_sequence"]

    next_sequence = last_sequence + 1

    state = {
        "last_sequence": next_sequence
    }

    temp_file = STATE_FILE.with_suffix(".tmp")

    temp_file.write_text(
        json.dumps(state, indent=4),
        encoding="utf-8"
    )

    temp_file.replace(STATE_FILE)

    return next_sequence


# ==========================================
# DYNAMIC DUMMY TELEMETRY
# ==========================================
def generate_dummy_data():

    sequence_number = get_next_sequence()

    message_id = f"{STATION_ID}-{uuid.uuid4().hex}"

    window_end = datetime.now(WIB).replace(
        microsecond=0
    )

    window_start = window_end - timedelta(
        seconds=MEASUREMENT_DURATION
    )

    sensor_1 = round(random.uniform(30.0, 80.0), 2)
    sensor_2 = round(random.uniform(24.0, 35.0), 2)

    return {
        "schema_version": SCHEMA_VERSION,
        "station_id": STATION_ID,
        "message_id": message_id,
        "sequence_number": sequence_number,
        "data_type": "dummy",
        "window_start": window_start.isoformat(),
        "window_end": window_end.isoformat(),
        "position": None,
        "sensors": [
            {
                "id": "sensor_1",
                "value": sensor_1,
                "unit": "%",
                "status": "dummy"
            },
            {
                "id": "sensor_2",
                "value": sensor_2,
                "unit": "C",
                "status": "dummy"
            }
        ]
    }


# ==========================================
# MQTT CALLBACKS
# ==========================================
def on_connect(client, userdata, flags, reason_code, properties):

    global connected

    connected = reason_code == 0

    if connected:
        print("\n[SUCCESS] Connected to MQTT Broker")
    else:
        print(f"\n[ERROR] Connection refused: {reason_code}")

    connection_event.set()


def on_disconnect(
    client, userdata, disconnect_flags,
    reason_code, properties
):

    global connected

    connected = False

    print(f"\n[INFO] MQTT disconnected: {reason_code}")


# ==========================================
# PUBLISH TELEMETRY
# ==========================================
def publish_telemetry(client):

    if not client.is_connected():
        print("[FAIL] MQTT Broker is not connected")
        return False

    data = generate_dummy_data()

    payload = json.dumps(
        data,
        separators=(",", ":"),
        ensure_ascii=False,
        allow_nan=False
    )

    payload_bytes = payload.encode("utf-8")

    print("\n=== DUMMY TELEMETRY DATA ===")
    print(json.dumps(data, indent=4))

    print("\n=== MQTT TRANSMISSION ===")
    print(f"Topic        : {TOPIC}")
    print(f"Message ID   : {data['message_id']}")
    print(f"Sequence     : {data['sequence_number']}")
    print(f"QoS          : {QOS}")
    print(f"Payload Size : {len(payload_bytes)} bytes")

    result = client.publish(
        topic=TOPIC,
        payload=payload_bytes,
        qos=QOS,
        retain=False
    )

    if result.rc != mqtt.MQTT_ERR_SUCCESS:
        print(f"[FAIL] Publish error: {result.rc}")
        return False

    result.wait_for_publish(timeout=10)

    if result.is_published():
        print("[PASS] MQTT publish acknowledged")
        return True

    print("[FAIL] MQTT publish timeout")
    return False


# ==========================================
# MANUAL PUBLISH MODE
# ==========================================
def manual_mode(client):

    successful_publishes = 0

    print("\n=== MANUAL PUBLISH MODE ===")
    print("Press ENTER to publish telemetry.")
    print("Type q to exit.")

    while True:

        command = input(
            "\n[ENTER = Publish | q = Exit] > "
        ).strip().lower()

        if command == "q":
            break

        if command != "":
            print("[WARNING] Invalid command")
            continue

        try:
            if publish_telemetry(client):
                successful_publishes += 1

        except Exception as error:
            print(f"[ERROR] {error}")

        print(
            f"[INFO] Acknowledged publishes: "
            f"{successful_publishes}"
        )


# ==========================================
# AUTOMATIC PERIODIC MODE
# ==========================================
def automatic_mode(client, interval):

    successful_publishes = 0
    total_cycles = 0

    print("\n=== AUTOMATIC PUBLISH MODE ===")
    print(f"Publish interval: {interval} seconds")
    print("Press CTRL+C to stop.")

    while True:

        cycle_start = time.monotonic()

        total_cycles += 1

        print(f"\n=== CYCLE {total_cycles} ===")

        try:
            if publish_telemetry(client):
                successful_publishes += 1

        except Exception as error:
            print(f"[ERROR] {error}")

        print(
            f"[INFO] Acknowledged publishes: "
            f"{successful_publishes}"
        )

        elapsed = time.monotonic() - cycle_start

        remaining = max(0, interval - elapsed)

        next_publish = datetime.now(WIB) + timedelta(
            seconds=remaining
        )

        print(
            f"[INFO] Next scheduled cycle: "
            f"{next_publish.strftime('%H:%M:%S')} WIB"
        )

        print(
            f"[INFO] Waiting {remaining:.1f} seconds..."
        )

        time.sleep(remaining)


# ==========================================
# MODE SELECTION
# ==========================================
def select_mode():

    print("\n=== SELECT OPERATION MODE ===")
    print("1. Manual Publish Mode")
    print("2. Fast Test Mode (10 seconds)")
    print("3. Hourly Mode (3600 seconds)")
    print("q. Exit")

    while True:

        choice = input("\nSelect mode: ").strip().lower()

        if choice in ("1", "2", "3", "q"):
            return choice

        print("[WARNING] Invalid selection")


# ==========================================
# MAIN PROGRAM
# ==========================================
def main():

    print("=== FIXED STATION DUMMY PUBLISHER ===")
    print(f"Broker Host : {BROKER_HOST}")
    print(f"Broker Port : {BROKER_PORT}")
    print(f"Client ID   : {CLIENT_ID}")

    choice = select_mode()

    if choice == "q":
        print("[INFO] Program finished")
        return

    client = mqtt.Client(
        callback_api_version=mqtt.CallbackAPIVersion.VERSION2,
        client_id=CLIENT_ID,
        protocol=mqtt.MQTTv311
    )

    client.on_connect = on_connect
    client.on_disconnect = on_disconnect

    try:

        print("[INFO] Connecting to MQTT Broker...")

        client.connect(
            BROKER_HOST,
            BROKER_PORT,
            KEEP_ALIVE
        )

        client.loop_start()

        if not connection_event.wait(timeout=10):
            print("[ERROR] Connection timeout")
            return

        if not connected:
            print("[FAIL] MQTT connection failed")
            return

        if choice == "1":
            manual_mode(client)

        elif choice == "2":
            automatic_mode(client, FAST_TEST_INTERVAL)

        elif choice == "3":
            automatic_mode(client, HOURLY_INTERVAL)

    except (KeyboardInterrupt, EOFError):
        print("\n[INFO] Program stopped by user")

    except Exception as error:
        print(f"[ERROR] {error}")

    finally:
        client.disconnect()
        client.loop_stop()
        print("[INFO] Program finished")


if __name__ == "__main__":
    main()
