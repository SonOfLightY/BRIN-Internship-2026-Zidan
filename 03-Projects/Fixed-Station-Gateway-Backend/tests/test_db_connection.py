
import os
from pathlib import Path

import psycopg
from dotenv import dotenv_values


# ==========================================
# PRIVATE ENVIRONMENT CONFIGURATION
# ==========================================

ENV_FILE = (
    Path(os.environ["LOCALAPPDATA"])
    / "Fixed-Station-Gateway-Backend-Dev"
    / ".env"
)


# ==========================================
# MAIN PROGRAM
# ==========================================

def main():

    print("=== FIXED STATION DATABASE CONNECTION TEST ===")

    try:

        # Check private configuration file
        if not ENV_FILE.is_file():
            raise FileNotFoundError(
                "Private environment file not found"
            )

        config = dotenv_values(
            ENV_FILE,
            interpolate=False
        )

        print("[PASS] Private environment file found")

        # Validate required configuration
        required_variables = [
            "DB_HOST",
            "DB_PORT",
            "DB_NAME",
            "DB_USER",
            "DB_PASSWORD"
        ]

        for variable in required_variables:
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

        print("[PASS] Database configuration loaded")

        # Display non-sensitive configuration
        print(f"Host     : {config['DB_HOST']}")
        print(f"Port     : {config['DB_PORT']}")
        print(f"Database : {config['DB_NAME']}")
        print(f"Username : {config['DB_USER']}")
        print("Password : [HIDDEN]")

        # Connect to PostgreSQL
        print("\n[INFO] Connecting to PostgreSQL...")

        with psycopg.connect(
            host=config["DB_HOST"],
            port=int(config["DB_PORT"]),
            dbname=config["DB_NAME"],
            user=config["DB_USER"],
            password=config["DB_PASSWORD"],
            connect_timeout=10
        ) as connection:

            print("[PASS] Connected to PostgreSQL")

            with connection.cursor() as cursor:

                # Verify database and user
                cursor.execute(
                    "SELECT current_database(), current_user;"
                )

                database, username = cursor.fetchone()

                if (
                    database != "fixed_station_dev"
                    or username != "fixed_station_ingest_dev"
                ):
                    raise RuntimeError(
                        "Unexpected database or username"
                    )

                print("\n=== DATABASE IDENTITY ===")
                print(f"Database : {database}")
                print(f"User     : {username}")

                # Check superuser status
                cursor.execute("""
                    SELECT rolsuper
                    FROM pg_roles
                    WHERE rolname = current_user;
                """)

                is_superuser = cursor.fetchone()[0]

                print(f"Superuser: {is_superuser}")

                if is_superuser:
                    raise RuntimeError(
                        "Backend account must not be a superuser"
                    )

                # Read telemetry messages
                cursor.execute("""
                    SELECT COUNT(*)
                    FROM public.telemetry_messages;
                """)

                total_messages = cursor.fetchone()[0]

                # Read sensor readings
                cursor.execute("""
                    SELECT COUNT(*)
                    FROM public.sensor_readings;
                """)

                total_readings = cursor.fetchone()[0]

                print("\n=== DATABASE CONTENT ===")
                print(f"Total Messages : {total_messages}")
                print(f"Total Readings : {total_readings}")

                # Verify effective table privileges
                print("\n=== TABLE PRIVILEGES ===")

                for table in (
                    "telemetry_messages",
                    "sensor_readings"
                ):

                    cursor.execute("""
                        SELECT
                            has_table_privilege(%s, 'SELECT'),
                            has_table_privilege(%s, 'INSERT'),
                            has_table_privilege(%s, 'UPDATE'),
                            has_table_privilege(%s, 'DELETE');
                    """, (f"public.{table}",) * 4)

                    permissions = cursor.fetchone()

                    print(f"\nTable: {table}")

                    for name, allowed in zip(
                        ("SELECT", "INSERT", "UPDATE", "DELETE"),
                        permissions
                    ):
                        print(f"{name:6} : {allowed}")

                    if permissions != (
                        True, True, False, False
                    ):
                        raise RuntimeError(
                            f"Unexpected privileges: {table}"
                        )

        print("\n[PASS] Database connection test successful")
        print("[INFO] Database connection closed")

        return 0

    except psycopg.Error as error:

        print("[FAIL] PostgreSQL operation failed")
        print(f"Error type: {type(error).__name__}")
        print(f"SQL state : {error.sqlstate}")

        return 1

    except Exception as error:

        print(f"[ERROR] {error}")

        return 1


if __name__ == "__main__":
    raise SystemExit(main())
