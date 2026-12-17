# Telemetry format and validation

## MQTT routing

| Purpose | Topic |
|:--|:--|
| Publisher | `fixed-station/FS-TEST-01/telemetry` |
| Subscriber filter | `fixed-station/+/telemetry` |
| QoS | 1 |
| Retained message | No (`retain=False`) |

`station_id` in the JSON payload must match the station segment of the MQTT topic.

## Example (illustrative dummy payload)

```json
{
  "schema_version": "1.0",
  "station_id": "FS-TEST-01",
  "message_id": "FS-TEST-01-EXAMPLE-UNIQUE-ID",
  "sequence_number": 26,
  "data_type": "dummy",
  "window_start": "2026-11-25T15:24:25+07:00",
  "window_end": "2026-11-25T15:24:55+07:00",
  "position": null,
  "sensors": [
    {"id": "sensor_1", "value": 47.18, "unit": "%", "status": "dummy"},
    {"id": "sensor_2", "value": 30.43, "unit": "C", "status": "dummy"}
  ]
}
```

The example is not a record of a physical measurement. Sensor names and units are dummy test labels, not identification of deployed hardware.

## Validation implemented in `subscriber/telemetry_validator.py`

- Payload must be valid UTF-8 JSON object; NaN/Infinity numeric constants are rejected.
- All top-level and per-sensor required fields must be present.
- `schema_version` must equal `1.0`.
- `station_id` and `message_id` must be non-empty strings. Topic and station ID must agree.
- `sequence_number` must be an integer from 1 through the signed 64-bit maximum.
- `data_type` must be `dummy` or `actual`.
- Measurement timestamps must parse as ISO 8601 with timezone offsets; `window_end` must not precede `window_start`.
- `position` must be `null` or an object.
- `sensors` must be a nonempty list; each sensor requires `id`, `value`, `unit`, and `status`.
- Sensor values must be finite integers or floats; duplicate IDs within a payload are rejected.

The validator does not currently enforce ranges by sensor type, station authorization, a maximum payload size, or physical measurement validity. Do not interpret a passed validation as sensor calibration or trustworthy field data.

## Storage model referenced by code

- `public.telemetry_messages`: message metadata and `raw_payload` JSONB.
- `public.sensor_readings`: sensor records referencing `message_id`.
- Identical duplicate `message_id`/payload is not inserted again. Different payload for an existing ID is flagged as a conflict.

The SQL table definitions are **not included in the supplied archive**; column names are inferred from `subscriber/database.py` and still require checking against the actual database.
