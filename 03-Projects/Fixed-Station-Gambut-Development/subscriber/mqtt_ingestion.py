
import logging

from datetime import datetime, timedelta, timezone
from threading import Event

import paho.mqtt.client as mqtt
import psycopg

from telemetry_validator import (
    validate_telemetry,
    TelemetryValidationError
)

from database import (
    get_db_connection,
    MessageIdConflictError
)

from database_retry import store_with_retry

from logging_config import (
    setup_logger,
    LOG_FILE
)


# ==========================================
# MQTT BROKER CONFIGURATION
# ==========================================

BROKER_HOST = "127.0.0.1"
BROKER_PORT = 1885
KEEP_ALIVE = 60
RECONNECT_MIN_DELAY = 1
RECONNECT_MAX_DELAY = 30

CLIENT_ID = "FS-BACKEND-INGESTION-DEV-01"

TOPIC = "fixed-station/+/telemetry"
QOS = 1

WIB = timezone(timedelta(hours=7))


# ==========================================
# LOGGER INITIALIZATION
# ==========================================

logger = setup_logger()


# ==========================================
# INGESTION STATISTICS
# ==========================================

received_messages = 0
valid_messages = 0
invalid_messages = 0

stored_messages = 0
stored_readings = 0

duplicate_messages = 0
conflict_messages = 0

database_errors = 0
processing_errors = 0

recovery_required = Event()
subscription_event = Event()
subscription_successful = False


# ==========================================
# DATABASE STARTUP CHECK
# ==========================================

def check_database():

    logger.info(
        "Checking PostgreSQL connection"
    )

    with get_db_connection() as connection:

        with connection.cursor() as cursor:

            cursor.execute(
                "SELECT current_database(), current_user;"
            )

            database, username = cursor.fetchone()

            if database != "fixed_station_dev":
                raise RuntimeError(
                    "Unexpected database name"
                )

            if username != "fixed_station_ingest_dev":
                raise RuntimeError(
                    "Unexpected database user"
                )

            logger.info(
                "PostgreSQL connection verified | "
                "database=%s | user=%s",
                database,
                username
            )


# ==========================================
# MQTT CONNECTION CALLBACK
# ==========================================

def on_connect(
    client, userdata, flags,
    reason_code, properties
):

    global subscription_successful

    subscription_successful = False

    if reason_code == 0:

        logger.info(
            "Connected to MQTT Broker | session_present=%s",
            flags.session_present
        )

        logger.info(
            "Subscribing to topic=%s | qos=%s",
            TOPIC,
            QOS
        )

        result, message_id = client.subscribe(
            TOPIC,
            qos=QOS
        )

        if result != mqtt.MQTT_ERR_SUCCESS:

            logger.error(
                "MQTT subscribe failed | code=%s",
                result
            )

            subscription_event.set()

    else:

        logger.error(
            "MQTT connection refused | reason=%s",
            reason_code
        )

        subscription_event.set()


# ==========================================
# MQTT SUBSCRIPTION CALLBACK
# ==========================================

def on_subscribe(
    client, userdata, mid,
    reason_code_list, properties
):

    global subscription_successful

    subscription_successful = (
        bool(reason_code_list)
        and all(
            not code.is_failure
            for code in reason_code_list
        )
    )

    if subscription_successful:

        logger.info(
            "MQTT subscription acknowledged"
        )

        logger.info(
            "Waiting for telemetry messages"
        )

    else:

        logger.error(
            "MQTT subscription rejected"
        )

    subscription_event.set()


# ==========================================
# DISPLAY VALIDATED TELEMETRY
# ==========================================

def display_telemetry(data):

    logger.info(
        "Validated telemetry | "
        "station=%s | message_id=%s | "
        "sequence=%s | sensors=%s",
        data["station_id"],
        data["message_id"],
        data["sequence_number"],
        len(data["sensors"])
    )

    logger.debug(
        "Telemetry details | "
        "schema=%s | data_type=%s | "
        "window_start=%s | window_end=%s",
        data["schema_version"],
        data["data_type"],
        data["window_start"],
        data["window_end"]
    )

    for sensor in data["sensors"]:

        logger.debug(
            "Sensor reading | "
            "sensor_id=%s | value=%s | "
            "unit=%s | status=%s",
            sensor["id"],
            sensor["value"],
            sensor["unit"],
            sensor["status"]
        )


# ==========================================
# INGESTION STATISTICS
# ==========================================

def display_statistics():

    logger.info(
        "Ingestion statistics | "
        "received=%s | valid=%s | invalid=%s | "
        "stored=%s | readings=%s | "
        "duplicates=%s | conflicts=%s | "
        "db_errors=%s | processing_errors=%s",
        received_messages,
        valid_messages,
        invalid_messages,
        stored_messages,
        stored_readings,
        duplicate_messages,
        conflict_messages,
        database_errors,
        processing_errors
    )


# ==========================================
# MQTT MESSAGE CALLBACK
# ==========================================

def require_recovery(client, message):
    recovery_required.set()
    logger.error(
        "ACK withheld | mid=%s | restart required to recover session",
        message.mid
    )
    client.disconnect()


def acknowledge_message(client, message, outcome):
    if message.qos != 1:
        logger.warning("No QoS 1 PUBACK applicable | qos=%s", message.qos)
        return
    try:
        rc = client.ack(message.mid, message.qos)
    except Exception:
        logger.error("PUBACK call failed | mid=%s", message.mid)
        require_recovery(client, message)
        return
    if rc == mqtt.MQTT_ERR_SUCCESS:
        logger.info("PUBACK submitted | mid=%s | outcome=%s", message.mid, outcome)
    else:
        logger.error("PUBACK submission failed | mid=%s | rc=%s", message.mid, rc)
        require_recovery(client, message)


def on_message(client, userdata, message):

    global received_messages
    global valid_messages
    global invalid_messages

    global stored_messages
    global stored_readings

    global duplicate_messages
    global conflict_messages

    global database_errors
    global processing_errors

    if recovery_required.is_set():
        return

    received_messages += 1

    received_at = datetime.now(WIB)

    logger.info(
        "Telemetry received | "
        "count=%s | topic=%s | "
        "qos=%s | payload_bytes=%s",
        received_messages,
        message.topic,
        message.qos,
        len(message.payload)
    )

    message_id = None
    outcome = None

    try:

        # Step 1: Validate telemetry

        data = validate_telemetry(
            message.payload,
            message.topic
        )

        message_id = data["message_id"]

        valid_messages += 1

        logger.info(
            "Telemetry validation successful | "
            "message_id=%s",
            message_id
        )

        display_telemetry(data)


        # Step 2: Store telemetry

        logger.info(
            "Processing database storage | "
            "message_id=%s",
            message_id
        )

        result = store_with_retry(
            data,
            received_at
        )

        # Step 3: Handle database result

        if result["status"] == "stored":

            stored_messages += (
                result["messages_stored"]
            )

            stored_readings += (
                result["readings_stored"]
            )


            logger.info(
                "Database transaction committed | "
                "message_id=%s | "
                "messages_stored=%s | "
                "readings_stored=%s",
                message_id,
                result["messages_stored"],
                result["readings_stored"]
            )

            outcome = "stored"

        elif result["status"] == "duplicate":

            duplicate_messages += 1

            logger.info(
                "Duplicate telemetry skipped | "
                "message_id=%s",
                message_id
            )

            outcome = "duplicate"

        else:

            raise RuntimeError(
                "Unknown database storage result"
            )

    except TelemetryValidationError as error:

        invalid_messages += 1

        logger.warning(
            "Invalid telemetry rejected | reason=%s",
            error
        )

        outcome = "invalid"

    except MessageIdConflictError as error:

        conflict_messages += 1

        logger.warning(
            "Message ID conflict rejected | "
            "message_id=%s | reason=%s",
            message_id,
            error
        )

        outcome = "conflict"

    except psycopg.Error as error:

        database_errors += 1

        logger.error(
            "PostgreSQL operation failed | "
            "message_id=%s | "
            "error_type=%s | sqlstate=%s",
            message_id,
            type(error).__name__,
            error.sqlstate
        )

    except Exception as error:

        processing_errors += 1

        logger.error(
            "Unexpected processing error | "
            "message_id=%s | error_type=%s",
            message_id,
            type(error).__name__
        )

    finally:

        if outcome is not None:
            acknowledge_message(client, message, outcome)
        else:
            require_recovery(client, message)

        display_statistics()


# ==========================================
# MQTT DISCONNECTION CALLBACK
# ==========================================

def on_disconnect(
    client, userdata, disconnect_flags,
    reason_code, properties
):

    global subscription_successful

    subscription_successful = False

    if reason_code == 0:

        logger.info(
            "MQTT disconnected normally"
        )

    else:

        logger.warning(
            "Unexpected MQTT disconnection | reason=%s",
            reason_code
        )


# ==========================================
# MAIN PROGRAM
# ==========================================

def main():

    logger.info(
        "========================================"
    )

    logger.info(
        "FIXED STATION BACKEND INGESTION STARTED"
    )

    logger.info(
        "========================================"
    )

    logger.info(
        "Broker=%s:%s | client_id=%s | topic=%s | qos=%s",
        BROKER_HOST,
        BROKER_PORT,
        CLIENT_ID,
        TOPIC,
        QOS
    )

    logger.info(
        "Validation=Enabled | Database=Enabled | "
        "DuplicateHandling=Enabled | "
        "ConflictDetection=Enabled | "
        "PersistentLogging=Enabled | "
        "DatabaseRetry=Enabled | "
        "PersistentSession=Enabled | "
        "AutomaticReconnection=Enabled | ManualACK=Enabled"
    )

    logger.info(
        "Log file=%s",
        LOG_FILE
    )

    # Verify database connectivity

    try:

        check_database()

    except Exception as error:

        logger.critical(
            "Database startup check failed | "
            "error_type=%s",
            type(error).__name__
        )

        if isinstance(error, psycopg.Error):

            logger.critical(
                "PostgreSQL SQLSTATE=%s",
                error.sqlstate
            )

        return 1

    # Initialize MQTT client

    client = mqtt.Client(
        callback_api_version=mqtt.CallbackAPIVersion.VERSION2,
        client_id=CLIENT_ID,
        clean_session=False,
        protocol=mqtt.MQTTv311,
        reconnect_on_failure=True,
        manual_ack=True
    )

    client.reconnect_delay_set(
        min_delay=RECONNECT_MIN_DELAY,
        max_delay=RECONNECT_MAX_DELAY
    )

    client.on_connect = on_connect
    client.on_subscribe = on_subscribe
    client.on_message = on_message
    client.on_disconnect = on_disconnect

    try:

        logger.info(
            "Connecting to MQTT Broker"
        )

        client.connect(
            BROKER_HOST,
            BROKER_PORT,
            KEEP_ALIVE
        )

        client.loop_start()

        if not subscription_event.wait(timeout=10):

            logger.critical(
                "MQTT subscription timeout"
            )

            return 1

        if not subscription_successful:

            logger.critical(
                "MQTT subscription unsuccessful"
            )

            return 1

        logger.info(
            "Backend running | Press CTRL+C to stop"
        )

        while not recovery_required.wait(1):
            pass

        logger.error("Backend stopped for recovery; restart after resolving failure")
        return 1

    except KeyboardInterrupt:

        logger.info(
            "Program stopped by user"
        )

    except Exception as error:

        logger.critical(
            "Backend operation failed | error_type=%s",
            type(error).__name__
        )

        return 1

    finally:

        client.disconnect()
        client.loop_stop()

        display_statistics()

        logger.info(
            "BACKEND INGESTION STOPPED"
        )

    return 0


if __name__ == "__main__":

    try:

        exit_code = main()

    finally:

        logging.shutdown()

    raise SystemExit(exit_code)
