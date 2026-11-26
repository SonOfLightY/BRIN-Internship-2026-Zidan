# Architecture and message lifecycle

## Implemented local data path

1. `publisher/dummy_publisher.py` creates JSON telemetry and sends it to `fixed-station/FS-TEST-01/telemetry`, using QoS 1 and MQTT 3.1.1.
2. Mosquitto receives the publish request and forwards the message to a subscriber listening on `fixed-station/+/telemetry`.
3. `subscriber/mqtt_ingestion.py` validates the MQTT topic and JSON payload through `subscriber/telemetry_validator.py`.
4. `subscriber/database_retry.py` calls `database.store_telemetry()` with retry logic for qualifying temporary PostgreSQL errors.
5. `database.store_telemetry()` inserts a telemetry row and associated sensor rows in one transaction. An existing `message_id` with the same raw JSON payload is treated as a duplicate; a different payload under the same ID is a conflict.
6. The MQTT subscriber explicitly submits PUBACK on **stored, duplicate, invalid, or conflict** outcomes. When a database or unexpected processing failure prevents a defined outcome, it withholds acknowledgement and disconnects, requesting a restart/recovery.
7. Grafana queries PostgreSQL through a separate, read-only account (reported previously; not validated against a live DB in this package).

```mermaid
flowchart TD
    A[MQTT QoS 1 message] --> B{Validate topic and JSON}
    B -->|Invalid| C[Record rejection]
    B -->|Valid| D[Insert message + sensor readings]
    D --> E{Database result}
    E -->|Committed| F[Stored]
    E -->|Same message_id and payload| G[Duplicate]
    E -->|Same message_id different payload| H[Conflict]
    E -->|DB error after retries| I[Withhold PUBACK and disconnect]
    C --> J[Submit PUBACK]
    F --> J
    G --> J
    H --> J
```

## Important behavior and constraints

- **MQTT QoS 1 is at-least-once protocol delivery**, not an assertion of exactly-once PostgreSQL storage. Application-level duplicate detection handles retransmissions for equal `message_id` and identical payload.
- Subscriber `CLIENT_ID` is `FS-BACKEND-INGESTION-01`, configured with `clean_session=False` and `manual_ack=True`. Whether broker sessions survive broker restarts and all failure modes depends on broker state/configuration and must be separately tested.
- The retry policy has up to three attempts; it uses two seconds and then four seconds between attempts (when classified as retryable).
- Logger writes rotating logs to `%LOCALAPPDATA%\Fixed-Station-Gateway-Backend\logs\backend_ingestion.log`. Logs are not intended for Git.
- On a failure requiring recovery, the subscriber stops rather than silently dropping the unacknowledged message.
- The publisher increments its local sequence state when generating telemetry, **before** successful MQTT acknowledgement. Sequence gaps therefore do not always mean database loss.
- Each message has an illustrative 30-second `window_start`/`window_end`; the dummy publisher does **not** continuously sample a sensor over that period.

## Planned architecture (not implemented)

Physical sensors → ESP32 → SIM800L cellular communication → MQTT Broker → Backend ingestion → PostgreSQL → Grafana.

No claim of production deployment, field connectivity, or end-to-end physical hardware testing is made here.
