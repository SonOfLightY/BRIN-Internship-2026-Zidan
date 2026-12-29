# Experiment 18 - Standalone HMI Validation

Baseline: Experiment 17
Board: ESP32-2432S024C
LVGL: 9.3.0
Data source: Simulation

Purpose:
- Source integrity verification
- Reproducible firmware build
- Functional regression testing
- Navigation stress testing
- Standalone endurance testing
- Memory and timing validation

The firmware source and configuration are preserved without modification from Experiment 17.

The runtime banner intentionally remains Experiment 17.

Validation status: ACCEPTED WITH DOCUMENTED DEVIATION


## Final Validation Results

- Source SHA-256 integrity: 10/10 PASS
- Firmware build and upload: PASS
- Functional regression: PASS
- Navigation stress test: 10 complete cycles
- Total observed uptime: 1055.440 seconds
- Generated telemetry samples: 1031
- Recorded unique samples: 601
- Successful I2C reads: 46993
- I2C failures: 0
- Invalid coordinates: 0
- Runtime free heap: 252736 bytes
- LVGL minimum free memory: 34080 bytes
- LVGL fragmentation: 4 percent
- Mean sampling interval: 1003.260 ms
- Static RAM: 104324 bytes
- Application flash: 619225 bytes
- Firmware binary: 625440 bytes

## Validation Limitations

- HOME endurance duration was approximately 284 seconds.
- Serial logging contained a gap of approximately 432 seconds.
- Endurance accepted with documented procedural deviation.
- All modem and connectivity states remain simulated.
- UART integration has not yet been performed.

## Release Baseline

Standalone HMI v1.0.0
