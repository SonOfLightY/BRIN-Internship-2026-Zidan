"""Fixed Station Gambut Development MQTT subscriber."""

import logging

from datetime import datetime, timezone
from threading import Event
from collections import Counter

import paho.mqtt.client as mqtt
import psycopg

from subscriber.database import get_db_connection

from subscriber.fixed_station_ack import build_success_ack

from subscriber.fixed_station_mqtt import (
    BROKER_HOST,
    BROKER_PORT,
    CLIENT_ID,
    SUBSCRIPTION_TIMEOUT,
    create_mqtt_client,
    connect_broker,
    subscribe_ingress,
    subscriptions_granted,
)

from subscriber.fixed_station_processing import (
    InvalidIngressMessage,
    verify_database_connection,
)

from subscriber.fixed_station_retry import (
    process_with_retry,
)

from subscriber.fixed_station_storage import (
    SampleConflictError,
)

from subscriber.fixed_station_logging import (
    setup_fixed_station_logger,
    LOG_FILE,
)


class FixedStationIngestion:

    def __init__(self, logger):

        self.logger = logger

        self.ready = Event()
        self.startup_done = Event()
        self.recovery_required = Event()

        self.subscription_mid = None
        self.pending_application_acks = {}

        self.stats = Counter({
            "received": 0,
            "inserted": 0,
            "duplicate": 0,
            "event_inserted": 0,
            "invalid": 0,
            "conflict": 0,
            "database_errors": 0,
            "processing_errors": 0,
            "puback_submitted": 0,
            "puback_errors": 0,
            "app_ack_submitted": 0,
            "app_ack_confirmed": 0,
            "app_ack_errors": 0,
        })

    def require_recovery(self, client, reason):

        self.ready.clear()
        self.recovery_required.set()
        self.startup_done.set()

        self.logger.error(
            "Recovery required | reason=%s",
            reason,
        )

        try:
            client.disconnect()

        except Exception as error:
            self.logger.error(
                "Disconnect failed | error_type=%s",
                type(error).__name__,
            )

    def on_connect(
        self, client, userdata, flags,
        reason_code, properties
    ):

        self.ready.clear()
        self.subscription_mid = None

        if self.recovery_required.is_set():
            client.disconnect()
            return

        if reason_code != 0:
            self.require_recovery(
                client,
                "MQTT connection refused",
            )
            return

        self.logger.info(
            "MQTT connected | session_present=%s",
            flags.session_present,
        )

        result, mid = subscribe_ingress(client)

        if result != mqtt.MQTT_ERR_SUCCESS:
            self.require_recovery(
                client,
                "MQTT subscription submission failed",
            )
            return

        self.subscription_mid = mid

        self.logger.info(
            "Subscription submitted | mid=%s",
            mid,
        )

    def on_subscribe(
        self, client, userdata, mid,
        reason_codes, properties
    ):

        if self.recovery_required.is_set():
            return

        if (
            mid != self.subscription_mid
            or not subscriptions_granted(reason_codes)
        ):
            self.require_recovery(
                client,
                "MQTT subscription rejected",
            )
            return

        self.ready.set()
        self.startup_done.set()

        self.logger.info(
            "DATA and STATUS subscriptions granted at QoS 1"
        )

    def on_disconnect(
        self, client, userdata, disconnect_flags,
        reason_code, properties
    ):

        self.ready.clear()

        self.logger.info(
            "MQTT disconnected | reason=%s",
            reason_code,
        )

    def acknowledge(self, client, message, outcome):

        try:

            result = client.ack(
                message.mid,
                message.qos,
            )

            if result != mqtt.MQTT_ERR_SUCCESS:
                raise RuntimeError(
                    "PUBACK submission unsuccessful"
                )

        except Exception as error:

            self.stats["puback_errors"] += 1

            self.logger.error(
                "PUBACK failed | mid=%s | error_type=%s",
                message.mid,
                type(error).__name__,
            )

            self.require_recovery(
                client,
                "PUBACK failure",
            )

            return

        self.stats["puback_submitted"] += 1

        self.logger.info(
            "PUBACK submitted | mid=%s | outcome=%s",
            message.mid,
            outcome,
        )

    def publish_application_ack(self, client, result):

        try:

            ack = build_success_ack(result)

            info = client.publish(
                topic=ack["topic"],
                payload=ack["payload"],
                qos=ack["qos"],
                retain=ack["retain"],
            )

            if info.rc != mqtt.MQTT_ERR_SUCCESS:
                raise RuntimeError("ACK publish submission failed")

            if info.mid in self.pending_application_acks:
                raise RuntimeError("Unexpected duplicate outbound MID")

            self.pending_application_acks[info.mid] = (
                result["sample_id"]
            )

        except Exception as error:

            self.stats["app_ack_errors"] += 1

            self.logger.error(
                "Application ACK submission failed | error_type=%s",
                type(error).__name__,
            )

            self.require_recovery(
                client,
                "Application ACK publish failure",
            )

            return

        self.stats["app_ack_submitted"] += 1

        self.logger.info(
            "Application ACK submitted | topic=%r | sid=%r | mid=%s",
            ack["topic"],
            result["sample_id"],
            info.mid,
        )


    def on_publish(
        self, client, userdata, mid,
        reason_code, properties
    ):

        sample_id = self.pending_application_acks.pop(
            mid,
            None,
        )

        if sample_id is None:
            self.logger.warning(
                "Untracked outbound MID | mid=%s",
                mid,
            )
            return

        if reason_code != 0:

            self.stats["app_ack_errors"] += 1

            self.require_recovery(
                client,
                "Application ACK broker failure",
            )

            return

        self.stats["app_ack_confirmed"] += 1

        self.logger.info(
            "Application ACK broker confirmed | sid=%r | mid=%s",
            sample_id,
            mid,
        )


    def on_message(self, client, userdata, message):

        if self.recovery_required.is_set():
            return

        received_at = datetime.now(timezone.utc)

        self.stats["received"] += 1

        self.logger.info(
            "Message received | topic=%r | "
            "qos=%s | bytes=%s | mid=%s",
            message.topic,
            message.qos,
            len(message.payload),
            message.mid,
        )

        outcome = None

        try:

            if message.qos != 1:
                raise InvalidIngressMessage(
                    "QoS 1 required"
                )

            if message.retain:
                raise InvalidIngressMessage(
                    "Retained message rejected"
                )

            result = process_with_retry(
                message.topic,
                message.payload,
                received_at,
            )

            outcome = result["outcome"]

            if outcome not in (
                "inserted",
                "duplicate",
                "event_inserted",
            ):
                outcome = None

                raise RuntimeError(
                    "Unexpected processing outcome"
                )

            self.stats[outcome] += 1

            self.logger.info(
                "Database transaction completed | result=%r",
                result,
            )

            if outcome in ("inserted", "duplicate"):
                self.publish_application_ack(
                    client,
                    result,
                )

        except InvalidIngressMessage as error:

            outcome = "invalid"

            self.stats["invalid"] += 1

            self.logger.warning(
                "Invalid message rejected | reason=%r",
                str(error),
            )

        except SampleConflictError as error:

            outcome = "conflict"

            self.stats["conflict"] += 1

            self.logger.warning(
                "Sample conflict rejected | reason=%r",
                str(error),
            )

        except psycopg.Error as error:

            self.stats["database_errors"] += 1

            self.logger.error(
                "Database failure | error_type=%s | "
                "sqlstate=%s",
                type(error).__name__,
                error.sqlstate,
            )

            self.require_recovery(
                client,
                "Database operation failed",
            )

        except Exception as error:

            self.stats["processing_errors"] += 1

            self.logger.error(
                "Internal processing failure | error_type=%s",
                type(error).__name__,
            )

            self.require_recovery(
                client,
                "Internal processing failure",
            )

        finally:

            if (
                outcome is not None
                and message.qos == 1
                and not self.recovery_required.is_set()
            ):
                self.acknowledge(
                    client,
                    message,
                    outcome,
                )

            self.logger.info(
                "Statistics | %s",
                dict(self.stats),
            )


def main():

    logger = setup_fixed_station_logger()

    service = FixedStationIngestion(logger)

    client = None

    try:

        logger.info(
            "FIXED STATION GAMBUT INGESTION STARTED"
        )

        logger.info(
            "Broker=%s:%s | client_id=%s",
            BROKER_HOST,
            BROKER_PORT,
            CLIENT_ID,
        )

        logger.info("Log file=%s", LOG_FILE)

        with get_db_connection() as conn:
            with conn.cursor() as cur:
                verify_database_connection(cur)

        logger.info(
            "Development database connection verified"
        )

        client = create_mqtt_client()

        client.on_connect = service.on_connect
        client.on_subscribe = service.on_subscribe
        client.on_disconnect = service.on_disconnect
        client.on_message = service.on_message
        client.on_publish = service.on_publish

        result = connect_broker(client)

        if result != mqtt.MQTT_ERR_SUCCESS:
            raise RuntimeError(
                "MQTT connection unsuccessful"
            )

        client.loop_start()

        if not service.startup_done.wait(
            SUBSCRIPTION_TIMEOUT
        ):
            raise RuntimeError(
                "MQTT subscription timeout"
            )

        if not service.ready.is_set():
            raise RuntimeError(
                "MQTT subscriber not ready"
            )

        logger.info(
            "Backend running | Press CTRL+C to stop"
        )

        while not service.recovery_required.wait(1):
            pass

        logger.error(
            "Backend stopped for recovery"
        )

        return 1

    except KeyboardInterrupt:

        logger.info("Backend stopped by user")

        return 0

    except Exception as error:

        logger.error(
            "Backend startup or runtime failure | "
            "error_type=%s",
            type(error).__name__,
        )

        return 1

    finally:

        if client is not None:
            client.disconnect()
            client.loop_stop()

        logger.info(
            "Application ACK pending at shutdown | count=%s",
            len(service.pending_application_acks),
        )

        logger.info(
            "Final statistics | %s",
            dict(service.stats),
        )

        logger.info(
            "FIXED STATION GAMBUT INGESTION STOPPED"
        )

        logging.shutdown()


if __name__ == "__main__":
    raise SystemExit(main())
