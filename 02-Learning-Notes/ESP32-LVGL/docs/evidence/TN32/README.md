# TN 32 — Capacitive Touchscreen Characterization

Source baseline `aa213e3383d8195ffd5dc666931f50a4a6a7e26c`. Historical serial extracts and screenshot-derived retest CSV are separate. Device address 0x15 and chip ID 0xB7 suggest CST820-family compatibility, not independently verified silicon identification. Manual touch targets are not calibration ground truth. HMI buttons simulate power only.

- Historical captures: [EXP08](historical/EXP08_historical_extract.txt), [EXP09](historical/EXP09_historical_extract.txt), [EXP10](historical/EXP10_historical_extract.txt), [capture inventory](historical/capture_inventory.tsv).
- Retest: [description](retest/README.md), [I2C scans](retest/EXP08_scans.csv), [raw touch samples](retest/EXP09_touch_samples.csv), [button events](retest/EXP10_button_events.csv), [final status](retest/final_status.csv).
- Offline verification: [analyze.py](verification/analyze.py), [results.json](verification/results.json), [run context](verification/run_context.txt).
- Native sources: [source inventory](source_inventory.tsv), [read-only export script](verification/export_native_source.py).
- Image provenance: [TSV](../../TN32_IMAGE_PROVENANCE.tsv); galleries: [EXP08](../../../experiments/08-Capacitive-Touchscreen/README.md), [EXP09](../../../experiments/09-Touch-Controller-and-Raw-Coordinates/README.md), [EXP10](../../../experiments/10-Touch-Mapping-and-Interactive-HMI/README.md).
- [SHA-256 manifest](SHA256SUMS.txt) covers evidence directory only. Images are checked separately using provenance TSV.

`python verification/analyze.py` recalculates statistics and verifies mapping without modifying files. Private full logs and original uncropped images are not published.
