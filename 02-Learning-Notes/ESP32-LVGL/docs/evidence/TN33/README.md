# TN33 — LVGL Porting and Display-Touch Driver Integration

Experiment 11, historical test 29 December 2026 and retest evidence supplied 30 December 2026. Source firmware unchanged.

- [ERR-008 assembler evidence](historical/ERR008_assembler_extract.txt): selected errors and failed build. Local user directory redacted.
- [Successful build and historical runtime](historical/EXP11_historical_extract.txt): ARM assembly exclusion, RAM/Flash, upload and reports.
- [Capture inventory](historical/capture_inventory.tsv), [retest notes](retest/README.md), [initialization](retest/initialization.txt), [status reports](retest/status_reports.csv), [click events](retest/click_events.csv).
- [Source inventory](source_inventory.tsv), [native export script](verification/export_native_source.py), [analysis](verification/analyze.py), [results](verification/results.json), [run context](verification/run_context.txt), [SHA-256 manifest](SHA256SUMS.txt).
- [Experiment 11 gallery](../../../experiments/11-LVGL-Porting-and-Initialization/README.md), [image provenance](../../TN33_IMAGE_PROVENANCE.tsv).

Run `python verification/analyze.py` from this folder to reproduce numerical results. Manifest covers evidence files only; image hashes are separately recorded in image provenance. Historical excerpts are not full raw logs. Retest is screenshot transcription. Neither establishes long-term stability or independently verifies the touch controller model.
