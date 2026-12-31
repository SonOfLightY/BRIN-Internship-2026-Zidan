# TN36 — Standalone HMI validation evidence

Experiment 18 preserves all 10 firmware/configuration files from Experiment 17. The runtime banner intentionally remains Experiment 17. Test identity relies on the historical run context, not the banner or shared images.

- [Original source SHA-256 manifest](../../../experiments/18-Standalone-HMI-Validation/SOURCE_SHA256.txt)
- [Source inventory](source_inventory.tsv)
- [Capture inventory](historical/capture_inventory.tsv)
- [Timing analysis](verification/analyze.py) and [results](verification/results.json)
- [Build/upload summary](build_upload.tsv)
- [Shared visual evidence](../../../shared-evidence/cellular-gateway-hmi/README.md)

The first capture is a structured extraction from the supplied native log; the second uses only records following the actual second monitor launch in the supplied console excerpt, excluding its earlier overlapping copy. 601 unique recorded samples, 430 unrecorded sample IDs (445–874) across a recording gap of about 432.360 seconds. The HOME endurance was approximately 284 seconds, less than the planned 300 seconds. Validation accepted with documented procedural deviation, not continuous full-duration proof. No hardware modem/UART integration; network stages are simulation. Exact run attribution for shared photos is unknown. No new Experiment 18 retest is claimed.
