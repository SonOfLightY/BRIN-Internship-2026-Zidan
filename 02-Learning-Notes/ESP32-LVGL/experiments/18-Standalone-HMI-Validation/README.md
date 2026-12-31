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


<!-- TN36-EVIDENCE-START -->
[Indonesia](README.md) | [English](README.en.md) | [Project index](../../README.md)

Validasi standalone menggunakan baseline Experiment 17 tanpa perubahan 10 file firmware/config. Banner tetap Experiment 17. Capture historis memiliki gap 430 ID dan HOME endurance kurang dari target; diterima dengan deviasi terdokumentasi.

Seluruh status jaringan dan sinyal merupakan simulasi, bukan hasil pengukuran modem fisik.

## Source / Evidence

- [`platformio.ini`](platformio.ini)
- [`scripts/lvgl_xtensa_fix.py`](scripts/lvgl_xtensa_fix.py)
- [`src/app.cpp`](src/app.cpp)
- [`src/app.hpp`](src/app.hpp)
- [`src/config.hpp`](src/config.hpp)
- [`src/hardware.cpp`](src/hardware.cpp)
- [`src/hardware.hpp`](src/hardware.hpp)
- [`src/main.cpp`](src/main.cpp)
- [`src/ui.cpp`](src/ui.cpp)
- [`src/ui.hpp`](src/ui.hpp)
- [TN36 engineering evidence](../../docs/evidence/TN36/README.md)
- [Image provenance](../../docs/TN35_TN36_IMAGE_PROVENANCE.tsv)
- [Baseline SHA-256 manifest](SOURCE_SHA256.txt)

## Shared visual evidence

[Shared gallery — exact run unknown](../../shared-evidence/cellular-gateway-hmi/README.md)

[![Simulated ONLINE](../../shared-evidence/cellular-gateway-hmi/images/05-online-47.jpg)](../../shared-evidence/cellular-gateway-hmi/README.md)

<!-- TN36-EVIDENCE-END -->
