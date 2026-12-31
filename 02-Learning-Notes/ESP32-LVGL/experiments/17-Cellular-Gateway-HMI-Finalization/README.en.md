# Experiment 17 — Cellular Gateway HMI Finalization

[Indonesia](README.md) | [English](README.en.md) | [Project index](../../README.en.md)

Application model independent of Arduino/LVGL with model-owned 60-sample history; six cellular states; CSQ 0–31 and 99 unknown. Signal percentage and RSSI are simulated. Historical capture starts mid-run; build/upload not captured.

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
- [TN35 engineering evidence](../../docs/evidence/TN35/README.md)
- [Image provenance](../../docs/TN35_TN36_IMAGE_PROVENANCE.tsv)

## Shared visual evidence

[Shared gallery — exact run unknown](../../shared-evidence/cellular-gateway-hmi/README.md)

[![Simulated ONLINE](../../shared-evidence/cellular-gateway-hmi/images/05-online-47.jpg)](../../shared-evidence/cellular-gateway-hmi/README.md)
