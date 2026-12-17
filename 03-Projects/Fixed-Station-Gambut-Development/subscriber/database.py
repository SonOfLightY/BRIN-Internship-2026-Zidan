
import os
from pathlib import Path
from datetime import datetime

import psycopg

from psycopg.types.json import Jsonb
from dotenv import dotenv_values


# ==========================================
# CUSTOM DATABASE ERROR
# ==========================================

class MessageIdConflictError(ValueError):
    pass


# ==========================================
# PRIVATE ENVIRONMENT CONFIGURATION
# ==========================================

ENV_FILE = (
    Path(os.environ["LOCALAPPDATA"])
    / "Fixed-Station-Gateway-Backend-Dev"
    / ".env"
)

REQUIRED_VARIABLES = (
    "DB_HOST",
    "DB_PORT",
    "DB_NAME",
    "DB_USER",
    "DB_PASSWORD"
)


# ==========================================
# LOAD DATABASE CONFIGURATION
# ==========================================

def load_database_config():

    if not ENV_FILE.is_file():

        raise FileNotFoundError(
            "Private environment file not found"
        )

    config = dotenv_values(
        ENV_FILE,
        interpolate=False
    )

    for variable in REQUIRED_VARIABLES:

        if not config.get(variable):

            raise ValueError(
                f"Missing configuration: {variable}"
            )

    if config["DB_PASSWORD"] == "YOUR_DATABASE_PASSWORD":

        raise ValueError(
            "Database password has not been configured"
        )

    if (
        config["DB_HOST"] != "127.0.0.1"
        or config["DB_PORT"] != "5432"
        or config["DB_NAME"] != "fixed_station_dev"
        or config["DB_USER"] != "fixed_station_ingest_dev"
    ):
        raise ValueError(
            "Unsafe Development database configuration"
        )

    return config


# ==========================================
# CREATE DATABASE CONNECTION
# ==========================================


def get_db_connection():

    config = load_database_config()

    return psycopg.connect(
        host=config["DB_HOST"],
        port=int(config["DB_PORT"]),
        dbname=config["DB_NAME"],
        user=config["DB_USER"],
        password=config["DB_PASSWORD"],
        connect_timeout=5,
        options=(
            "-c statement_timeout=5000 "
            "-c lock_timeout=3000"
        )
    )


# ==========================================
# INSERT TELEMETRY MESSAGE QUERY
# ==========================================

INSERT_TELEMETRY_SQL = """
    INSERT INTO public.telemetry_messages (
        message_id,
        station_id,
        schema_version,
        sequence_number,
        data_type,
        window_start,
        window_end,
        position,
        received_at,
        raw_payload
    )
    VALUES (
        %s, %s, %s, %s, %s,
        %s, %s, %s, %s, %s
    )
    ON CONFLICT (message_id)
    DO NOTHING
    RETURNING message_id;
"""


# ==========================================
# VERIFY EXISTING MESSAGE PAYLOAD
# ==========================================

CHECK_DUPLICATE_SQL = """
    SELECT raw_payload = %s
    FROM public.telemetry_messages
    WHERE message_id = %s;
"""


# ==========================================
# INSERT SENSOR READINGS QUERY
# ==========================================

INSERT_SENSOR_SQL = """
    INSERT INTO public.sensor_readings (
        message_id,
        sensor_id,
        value,
        unit,
        status
    )
    VALUES (
        %s, %s, %s, %s, %s
    );
"""


# ==========================================
# STORE VALIDATED TELEMETRY
# ==========================================

def store_telemetry(data, received_at):

    window_start = datetime.fromisoformat(
        data["window_start"]
    )

    window_end = datetime.fromisoformat(
        data["window_end"]
    )

    position = (
        Jsonb(data["position"])
        if data["position"] is not None
        else None
    )

    message_values = (
        data["message_id"],
        data["station_id"],
        data["schema_version"],
        data["sequence_number"],
        data["data_type"],
        window_start,
        window_end,
        position,
        received_at,
        Jsonb(data)
    )

    sensor_values = [
        (
            data["message_id"],
            sensor["id"],
            sensor["value"],
            sensor["unit"],
            sensor["status"]
        )
        for sensor in data["sensors"]
    ]

    result = None

    with get_db_connection() as connection:

        with connection.cursor() as cursor:

            # Attempt to insert telemetry message

            cursor.execute(
                INSERT_TELEMETRY_SQL,
                message_values
            )

            inserted_message = cursor.fetchone()

            # Handle an existing Message ID

            if inserted_message is None:

                cursor.execute(
                    CHECK_DUPLICATE_SQL,
                    (
                        Jsonb(data),
                        data["message_id"]
                    )
                )

                existing_message = cursor.fetchone()

                if existing_message is None:

                    raise RuntimeError(
                        "Existing message could not be verified"
                    )

                if not existing_message[0]:

                    raise MessageIdConflictError(
                        "Message ID already exists "
                        "with different payload"
                    )

                result = {
                    "status": "duplicate",
                    "messages_stored": 0,
                    "readings_stored": 0
                }

            else:

                # Insert associated sensor readings

                cursor.executemany(
                    INSERT_SENSOR_SQL,
                    sensor_values
                )

                result = {
                    "status": "stored",
                    "messages_stored": 1,
                    "readings_stored": len(sensor_values)
                }

        # Commit automatically on success.
        # Roll back automatically on exception.

    return result
