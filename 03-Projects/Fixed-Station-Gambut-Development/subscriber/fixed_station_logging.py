"""Logging configuration for Fixed Station Gambut."""

import logging

from logging.handlers import RotatingFileHandler

from subscriber.logging_config import (
    WIBFormatter,
    LOG_DIRECTORY,
    LOG_MAX_BYTES,
    LOG_BACKUP_COUNT,
)


LOGGER_NAME = "fixed_station_ingestion_dev"

LOG_FILE = (
    LOG_DIRECTORY / "fixed_station_gambut_ingestion.log"
)


def setup_fixed_station_logger():

    logger = logging.getLogger(LOGGER_NAME)

    logger.setLevel(logging.DEBUG)
    logger.propagate = False

    if logger.handlers:
        return logger

    LOG_DIRECTORY.mkdir(
        parents=True,
        exist_ok=True,
    )

    formatter = WIBFormatter(
        "%(asctime)s | "
        "%(levelname)-8s | "
        "%(name)s | "
        "%(message)s"
    )

    file_handler = RotatingFileHandler(
        filename=LOG_FILE,
        maxBytes=LOG_MAX_BYTES,
        backupCount=LOG_BACKUP_COUNT,
        encoding="utf-8",
    )

    file_handler.setLevel(logging.DEBUG)
    file_handler.setFormatter(formatter)

    console_handler = logging.StreamHandler()

    console_handler.setLevel(logging.INFO)
    console_handler.setFormatter(formatter)

    logger.addHandler(file_handler)
    logger.addHandler(console_handler)

    return logger
