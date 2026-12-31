# Experiment 17 — Cellular Gateway HMI Finalization

[Indonesia](README.md) | [English](README.en.md) | [Project index](../../README.md)

Application model mandiri dari Arduino/LVGL, riwayat 60 sampel dimiliki model; state BOOTING, SEARCHING, REGISTERED, GPRS READY, ONLINE, MQTT DOWN; CSQ 0–31, 99 unknown. Nilai persentase dan RSSI berasal dari simulasi. Capture historis dimulai di tengah runtime; build/upload tidak terekam.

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
- [TN35 engineering evidence](../../docs/evidence/TN35/README.md)
- [Image provenance](../../docs/TN35_TN36_IMAGE_PROVENANCE.tsv)

## Shared visual evidence

[Shared gallery — exact run unknown](../../shared-evidence/cellular-gateway-hmi/README.md)

[![Simulated ONLINE](../../shared-evidence/cellular-gateway-hmi/images/05-online-47.jpg)](../../shared-evidence/cellular-gateway-hmi/README.md)
