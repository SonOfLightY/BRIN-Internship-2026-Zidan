# Experiment 01 — System Diagnostics

[Bahasa Indonesia](README.md) | [English](README.en.md)

## Objective

Identify the ESP32-D0WD-V3 on the ESP32-2432S024C, clock, flash, heap, PSRAM status and heartbeat output. The firmware uses 115200 baud and a nominal 2-second reporting interval.

## Hardware evidence

![ESP32-2432S024C front and back](images/board-front-back.jpg)

![CH340 COM7](images/ch340-com7.png)

Board photographs and COM7 identification are historical hardware setup evidence, not heartbeat screenshots. The complete diagnostics transcript is not included; inspect runtime values through the serial monitor.

## Reproduction

From this experiment directory, verify the board and serial port first. Upload replaces the running firmware; preserve a recovery baseline before uploading.

```powershell
pio run
pio run -t upload
pio device monitor --port COM7 --baud 115200
```

- [platformio.ini](platformio.ini)
- [Source code](src/main.cpp)
- [LVGL Learning Hub](../../README.en.md)
- [Image provenance](../../docs/TN30_IMAGE_PROVENANCE.tsv)
