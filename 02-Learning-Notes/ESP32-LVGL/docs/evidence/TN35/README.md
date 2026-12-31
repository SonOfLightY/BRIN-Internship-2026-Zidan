# TN35 — Engineering evidence / Bukti teknis

Experiment 15–17, ESP32-2432S024C, LVGL 9.3.0. Historical records (29 December 2026) are separate from Experiment 15 screenshot retest (31 December 2026). All signal and cellular states are simulated.

- [Source inventory](source_inventory.tsv) — verified Git blob baseline.
- [Build/upload evidence](build_upload.tsv)
- [Historical capture inventory](historical/capture_inventory.tsv)
- [Reproducible timing analysis](verification/analyze.py) and [results](verification/results.json)
- [Retest checkpoints](retest/EXP15_checkpoints.tsv) — full retest serial log `device-monitor-261231-095404.log` not supplied.
- [Image provenance](../../TN35_TN36_IMAGE_PROVENANCE.tsv)
- [Experiment 15 gallery](../../../experiments/15-LVGL-Multi-Screen-Interface/README.md)
- [Shared Experiment 17/18 images](../../../shared-evidence/cellular-gateway-hmi/README.md)

Historical captures are selected structured records, not complete raw serial logs. Missing IDs, resets, control events and recording gaps must not be interpreted as sample loss on the device. Timing analysis uses adjacent IDs in uninterrupted captured segments; population SD. Experiment 15 retest idle was performed on DIAG instead of DATA; screenshots span about 161 seconds with the same cumulative navigation count, but the full retest log is unavailable. The historical Experiment 16/17 captures do not establish a full 120-second idle interval. No new Experiment 16/17 retest is claimed. No physical SIM800L, UART, actual RSSI or MQTT service test is claimed.
