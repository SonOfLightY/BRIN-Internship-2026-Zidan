"""Fixed Station Gambut sensor validity validation."""

import math


FLAG_SOIL_10 = 1 << 0
FLAG_SOIL_25 = 1 << 1
FLAG_SOIL_40 = 1 << 2
FLAG_WIND_SPEED = 1 << 3
FLAG_WIND_DIRECTION = 1 << 4
FLAG_BATTERY = 1 << 5
FLAG_BOX = 1 << 6
FLAG_RESERVED = 1 << 7

SUPPORTED_FLAGS = 127

SOIL_DEPTH_FLAGS = {
    10: FLAG_SOIL_10,
    25: FLAG_SOIL_25,
    40: FLAG_SOIL_40,
}


def validate_flags(flags):
    """Validate the supported validity bitmask."""

    if type(flags) is not int:
        raise ValueError("Flags must be an integer")

    if not 0 <= flags <= SUPPORTED_FLAGS:
        raise ValueError("Unsupported flags")

    return flags


def is_invalid(flags, mask):
    return bool(flags & mask)


def validate_number(value, field):
    """Reject non-numeric and non-finite values."""

    if type(value) not in (int, float):
        raise ValueError(f"{field} must be a number")

    if type(value) is float and not math.isfinite(value):
        raise ValueError(f"{field} must be finite")


def require_fields(obj, fields, name):
    if not isinstance(obj, dict):
        raise ValueError(f"{name} must be an object")

    for field in fields:
        if field not in obj:
            raise ValueError(f"Missing field: {name}.{field}")


def validate_channel(value, flags, mask, field):
    """Check consistency between a measurement and its flag."""

    invalid = is_invalid(flags, mask)

    if invalid:
        if value is not None:
            raise ValueError(
                f"{field} must be null when invalid"
            )
    else:
        if value is None:
            raise ValueError(
                f"{field} cannot be null when valid"
            )

        validate_number(value, field)


def validate_soil(soil, flags):
    if not isinstance(soil, list):
        raise ValueError("Soil must be an array")

    seen_depths = set()

    for sensor in soil:
        require_fields(
            sensor,
            ("d", "pct", "ma"),
            "soil",
        )

        depth = sensor["d"]

        if (
            type(depth) is not int
            or depth not in SOIL_DEPTH_FLAGS
        ):
            raise ValueError("Unsupported soil depth")

        if depth in seen_depths:
            raise ValueError("Duplicate soil depth")

        seen_depths.add(depth)

        validate_channel(
            sensor["pct"],
            flags,
            SOIL_DEPTH_FLAGS[depth],
            f"soil[{depth}].pct",
        )

        # Raw current may remain available for diagnostics.
        if sensor["ma"] is not None:
            validate_number(
                sensor["ma"],
                f"soil[{depth}].ma",
            )

    for depth, mask in SOIL_DEPTH_FLAGS.items():
        if depth not in seen_depths and is_invalid(flags, mask):
            raise ValueError(
                f"Flag set for absent soil sensor: {depth}"
            )


def validate_wind(wind, flags):
    require_fields(
        wind,
        ("ms", "gust", "dir"),
        "wind",
    )

    for field in ("ms", "gust"):
        validate_channel(
            wind[field],
            flags,
            FLAG_WIND_SPEED,
            f"wind.{field}",
        )

    validate_channel(
        wind["dir"],
        flags,
        FLAG_WIND_DIRECTION,
        "wind.dir",
    )

    if wind["dir"] is not None:
        direction = wind["dir"]

        if (
            type(direction) is not int
            or not 0 <= direction <= 359
        ):
            raise ValueError("Invalid wind direction")


def validate_box(payload, flags):
    if "box" not in payload:
        if is_invalid(flags, FLAG_BOX):
            raise ValueError(
                "Box flag set for absent sensor"
            )

        return

    box = payload["box"]

    require_fields(box, ("t", "rh"), "box")

    for field in ("t", "rh"):
        validate_channel(
            box[field],
            flags,
            FLAG_BOX,
            f"box.{field}",
        )


def validate_sensor_payload(payload):
    """Validate sensor structure and validity flags."""

    require_fields(
        payload,
        ("soil", "wind", "bat", "flags"),
        "payload",
    )

    flags = validate_flags(payload["flags"])

    validate_soil(payload["soil"], flags)

    validate_wind(payload["wind"], flags)

    validate_channel(
        payload["bat"],
        flags,
        FLAG_BATTERY,
        "bat",
    )

    validate_box(payload, flags)

    return flags
