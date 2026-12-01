# Testing and Limitations — ESP8266

[🇮🇩 Bahasa Indonesia](testing.md) · [🇬🇧 English](testing.en.md)  
[Back to README](../README.en.md)

## Verification scope

This summarizes **tests reported on November 30, 2026**, not tests performed when assembling this publication package. The included source is firmware v0.6.0. Raw Serial logs and PostgreSQL exports are not part of the review archive.

| Test area | Reported status |
|---|---|
| Wi-Fi and TCP connectivity | Previously tested |
| NTP synchronization | Previously tested |
| MQTT authentication / QoS 1 / PUBACK | Previously tested |
| Manual and consecutive publishing | Previously tested |
| Wi-Fi and MQTT broker outage/reconnection | Previously tested |
| USB power cycle and sequence persistence | Previously tested |
| PostgreSQL consistency and Grafana visualization | Previously tested |
| One full 3,600-second Hourly period | **Not verified** |
| Physical sensor / SIM800L / cellular connection | **Not tested** |

**Reported checkpoint:** 22 ESP8266 messages, 44 sensor readings, sequence numbers 1–22, 0 missing, 0 duplicate. The overall database was reported to contain 43 messages, 86 sensor readings, and 4 stations after this integration.

## Engineering caveats

- `INITIAL_SEQUENCE = 7` was specific to the previously established test state, not a general installation default.
- MQTT publish acceptance and `PUBACK` do not prove PostgreSQL ingestion; check the database separately.
- The sequence is persisted before MQTT submission; an unsuccessful publish can leave an unused sequence number.
- ACK timeout or connection interruption while awaiting ACK pauses automatic mode. No durable restart-safe offline queue or application-level acknowledgement is implemented.
- `setCleanSession(true)` means there is no persistent MQTT broker session in this firmware.
- The 30-second time window is **metadata**, not physical sensor sampling.
- Replace the sanitized example broker host before rebuilding and retesting.

## Suggested follow-up validation

1. Compile the firmware with the dependencies pinned in `platformio.ini`.
2. Check that `include/secrets.h`, `.pio/`, and real credentials are absent from Git staging.
3. Confirm broker address, access control, and payload compatibility with the backend.
4. When rerunning tests, provide sanitized original Serial output, SQL evidence, or authentic screenshots.
