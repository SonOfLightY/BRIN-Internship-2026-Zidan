# Remote MQTT Server Testing — 1 December 2026

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](testing.md) · [🇬🇧 English](testing.en.md)

The numbers below were **reported from earlier tests**, not rerun or independently substantiated by raw test logs in this GitHub package. No screenshots or new test evidence were fabricated.

## Reported scenarios

| Scenario | Reported outcome |
|---|---|
| Mosquitto Windows service | Running, Automatic startup in read-only audit |
| Authentication and ACL | Anonymous/unauthorized publishes reportedly rejected; active config not independently inspected |
| Reverse TCP forwarding | Pinggy with dynamic public host/port |
| Dummy publisher over public endpoint | PowerShell, not a physical SIM800L |
| Backend → PostgreSQL → Grafana | Remote telemetry stored and displayed |
| Consecutive/duplicate/invalid JSON | Handled as recorded in earlier backend test notes |
| Broker restart | Backend reconnected automatically; one logged observation: 1.004 seconds |
| Tunnel disconnect | **Manual** recovery using a new public endpoint |
| Credential rotation | Old password rejected and new password accepted in earlier tests |
| Database restore | Restored to a separate test DB on the **same laptop** |

## Test telemetry identity

| Parameter | Value |
|---|---|
| Station ID | `FS-SIM800L-01` (**simulated; no physical SIM800L**) |
| MQTT topic | `fixed-station/FS-SIM800L-01/telemetry` |
| MQTT protocol | 3.1.1 |
| MQTT QoS | 1 |
| Data type | dummy |

## Final reported ingestion statistics

| Metric | Value |
|---|---:|
| Received | 9 |
| Valid | 8 |
| Invalid | 1 |
| Stored | 7 |
| Sensor readings | 14 |
| Duplicates handled | 1 |
| Conflicts | 0 |
| Database errors | 0 |
| Processing errors | 0 |

Remote station: sequences 1–7, seven unique stored messages, 14 readings, zero missing sequences, and zero duplicate sequences in the database.

Complete database checkpoint: **50 telemetry messages**, **100 sensor readings**, **five stations**. Earlier local restore reportedly reproduced these counts plus all 14 remote readings. This was not a restoration onto any BRIN server.

## Validation boundaries

1. The remote publisher was PowerShell, not a physical SIM800L or independently connected cellular client.
2. MQTT QoS 1/PUBACK does not confirm PostgreSQL storage to the publisher. End-to-end checks require backend logs/database evidence.
3. The single 1.004-second reconnection observation is not an SLA.
4. Manual tunnel recovery is not automatic recovery.
5. Listener 1883/1884 presence was found, but Mosquitto version, active plugins, and effective ACL/authentication remain unchecked in the documentation audit.
6. Private raw logs and backups are intentionally excluded; no testing was rerun for the package.
7. MQTT end-to-end TLS and long-duration reliability tests are not established.
