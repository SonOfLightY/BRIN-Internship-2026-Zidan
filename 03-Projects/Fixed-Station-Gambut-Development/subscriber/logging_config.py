
import os
import logging

from pathlib import Path
from datetime import datetime, timedelta, timezone
from logging.handlers import RotatingFileHandler


# ==========================================
# LOGGING CONFIGURATION
# ==========================================

WIB = timezone(timedelta(hours=7))

LOG_DIRECTORY = (
    Path(os.environ["LOCALAPPDATA"])
    / "Fixed-Station-Gateway-Backend-Dev"
    / "logs"
)

LOG_FILE = LOG_DIRECTORY / "backend_ingestion.log"

LOG_MAX_BYTES = 5 * 1024 * 1024
LOG_BACKUP_COUNT = 5


# ==========================================
# CUSTOM WIB TIME FORMATTER
# ==========================================

class WIBFormatter(logging.Formatter):

    def formatTime(self, record, datefmt=None):

        timestamp = datetime.fromtimestamp(
            record.created,
            tz=WIB
        )

        return timestamp.isoformat(
            timespec="milliseconds"
        )


# ==========================================
# CONFIGURE BACKEND LOGGER
# ==========================================

def setup_logger():

    logger = logging.getLogger(
        "fixed_station_ingestion_dev"
    )

    logger.setLevel(logging.DEBUG)
    logger.propagate = False

    # Prevent duplicate handlers

    if logger.handlers:
        return logger

    # Create private local log directory

    LOG_DIRECTORY.mkdir(
        parents=True,
        exist_ok=True
    )

    # Define log message format

    formatter = WIBFormatter(
        "%(asctime)s | "
        "%(levelname)-8s | "
        "%(name)s | "
        "%(message)s"
    )

    # Persistent rotating log file

    file_handler = RotatingFileHandler(
        filename=LOG_FILE,
        maxBytes=LOG_MAX_BYTES,
        backupCount=LOG_BACKUP_COUNT,
        encoding="utf-8"
    )

    file_handler.setLevel(logging.DEBUG)
    file_handler.setFormatter(formatter)

    # Terminal output

    console_handler = logging.StreamHandler()

    console_handler.setLevel(logging.INFO)
    console_handler.setFormatter(formatter)

    # Register logging handlers

    logger.addHandler(file_handler)
    logger.addHandler(console_handler)

    return logger


# ==========================================
# STANDALONE LOGGING TEST
# ==========================================

if __name__ == "__main__":

    logger = setup_logger()

    logger.debug("TEST: Debug logging successful")
    logger.info("TEST: Info logging successful")
    logger.warning("TEST: Warning logging successful")
    logger.error("TEST: Simulated error logging")
    logger.critical("TEST: Simulated critical logging")

    print("\n[PASS] Logging test completed")
    print(f"Log file: {LOG_FILE}")

    logging.shutdown()
