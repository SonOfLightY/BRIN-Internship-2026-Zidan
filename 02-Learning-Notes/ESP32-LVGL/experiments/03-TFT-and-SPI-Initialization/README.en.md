# Experiment 03 — TFT and SPI Initialization

[Bahasa Indonesia](README.md) | [English](README.en.md)

## Objective

Initialize ILI9341 using TFT_eSPI 2.5.43, nominal 24 MHz SPI and 320 x 240 landscape orientation. The firmware repeatedly fills the screen with five colors and measures `fillScreen()` using `micros()`.

## Physical hardware evidence

Reverification photographs supplied on 30 December 2026. Labels indicate commanded colors, not measured color accuracy.

| RED | GREEN | BLUE |
|:--:|:--:|:--:|
| [![RED](images/01-red.jpg)](images/01-red.jpg) | [![GREEN](images/02-green.jpg)](images/02-green.jpg) | [![BLUE](images/03-blue.jpg)](images/03-blue.jpg) |

| WHITE | BLACK (expected) |  |
|:--:|:--:|:--:|
| [![WHITE](images/04-white.jpg)](images/04-white.jpg) | [![BLACK (expected)](images/05-black.jpg)](images/05-black.jpg) |   |

**Note:** the commanded BLACK state appears bluish. The cause is unverified; the photograph does not establish color accuracy.

Historical result: 80 full-screen fill samples, mean 61.9825 ms. Reverification photographs are not used to recompute that historical benchmark.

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
