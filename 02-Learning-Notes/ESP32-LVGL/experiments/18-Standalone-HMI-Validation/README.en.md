# Experiment 18 — Standalone HMI Validation

[Indonesia](README.md) | [English](README.en.md) | [Project index](../../README.en.md)

Standalone validation of the unchanged 10-file Experiment 17 firmware/config baseline. Banner remains Experiment 17. Historical recording contains 430 missing IDs and HOME endurance below target; accepted with documented deviation.

All network and signal states are simulated, not measurements from a physical modem.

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
