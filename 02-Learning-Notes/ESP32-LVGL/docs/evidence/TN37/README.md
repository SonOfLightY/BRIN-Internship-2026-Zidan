# TN37 — Engineering evidence

31 December 2026; standalone ESP-NOW tests using ESP32-S3 (COM11) and ESP32-2432S024C (COM7), channel 6, no inter-board data wiring. All modem telemetry simulated.

- [Reproducible analysis](analyze.py) (`python analyze.py`) and [results](results.json).
- [Provenance](PROVENANCE.tsv), [source inventory](SOURCE_INVENTORY.tsv), [checksums](SHA256SUMS.txt).
- EXP19: 23-packet initial RX session then 100/100 complete session. Sender capture starts at complete session; earlier TX not recorded in supplied sender log. Zero MAC reporting anomaly.
- EXP20: two TX sessions of 100 each, RX counters 100 each on screenshots. Second RX text extract covers seq 2–100; seq1 visible in screenshot. First RX full capture not supplied; no claim of full unique-sequence validation of first session.
- EXP21: 123/123 cases matched, 108 accept, 15 expected rejection, 2 sessions, one intentional sequence gap, zero queue drops. Source filtering and other non-injected cases not validated by this radio suite.
- All intervals derive from sender uptime, not link latency. No encrypted unicast, application ACK or actual SIM800L/LVGL integration. CRC32 is not authentication.
- Logs normalized to LF and device MAC addresses masked when present; original files stay outside repository. Screenshot masks are only for privacy.
