# ESP32 LVGL Learning Notes

**Choose Language / Pilih Bahasa**

[Bahasa Indonesia](README.md) |
[English](README.en.md)

## Overview

A structured embedded graphics and LVGL learning project
using the ESP32-2432S024C display board.

The learning path consists of 18 independent experiments,
progressing from hardware characterization to modular
standalone Cellular Gateway HMI development and validation.

This is a personal engineering learning project conducted
during an internship at BRIN, not an official BRIN repository.

## Learning Objectives

- ESP32 and TFT hardware characterization.
- SPI display and I2C touchscreen communication.
- RGB565 graphics and rendering optimization.
- LVGL display and touchscreen integration.
- Widgets, styles, and event-driven applications.
- Telemetry visualization and multi-screen interfaces.
- Modular hardware, application, and UI architecture.
- Embedded firmware performance and stability testing.

## Hardware and Software

| Component | Specification |
|:--|:--|
| Display board | ESP32-2432S024C |
| Microcontroller | ESP32-D0WD-V3 |
| Display driver | ILI9341 |
| Resolution | 320 x 240 landscape |
| Color format | RGB565 |
| Touch interface | I2C, address 0x15 |
| Touch controller ID | 0xB7, consistent with CST820 |
| IDE | Visual Studio Code |
| Build system | PlatformIO |
| Framework | Arduino |
| Platform package | espressif32 9.0.0 |
| Graphics library | TFT_eSPI 2.5.43 |
| GUI framework | LVGL 9.3.0 |

## Learning Roadmap

| Phase | Topic | Experiments |
|:--|:--|:--|
| 00-01 | Hardware and display fundamentals | 01-07 |
| 02 | Capacitive touchscreen | 08-10 |
| 03 | LVGL porting and initialization | 11 |
| 04 | Widgets and styling | 12 |
| 05 | Events and user interaction | 13 |
| 06 | Data visualization | 14 |
| 07 | Multi-screen interface | 15 |
| 08 | Modular HMI and validation | 16-18 |

<!-- TN30-GALLERY-START -->
## Hardware Testing Gallery

Physical hardware evidence from Experiments 01–03. Select an image to open the corresponding experiment README and full gallery. Experiments 02–03 show reverification evidence supplied on 30 December 2026, not color accuracy measurements.

| Hardware / Diagnostics | RGB LED |
|:--:|:--:|
| [![ESP32 board](experiments/01-System-Diagnostics/images/board-front-back.jpg)](experiments/01-System-Diagnostics/README.en.md) | [![RGB red](experiments/02-RGB-LED-and-Backlight/images/02-red.jpg)](experiments/02-RGB-LED-and-Backlight/README.en.md) |

| Backlight PWM | TFT full-screen fill |
|:--:|:--:|
| [![PWM 50 percent](experiments/02-RGB-LED-and-Backlight/images/12-pwm-50-up.jpg)](experiments/02-RGB-LED-and-Backlight/README.en.md) | [![TFT green](experiments/03-TFT-and-SPI-Initialization/images/02-green.jpg)](experiments/03-TFT-and-SPI-Initialization/README.en.md) |

- [Experiment 01](experiments/01-System-Diagnostics/README.en.md)
- [Experiment 02](experiments/02-RGB-LED-and-Backlight/README.en.md)
- [Experiment 03](experiments/03-TFT-and-SPI-Initialization/README.en.md)

<!-- TN30-GALLERY-END -->

<!-- TN31-GALLERY-START -->
## Graphics Rendering and HMI Gallery

Experiment 04–07: physical TFT evidence; telemetry is simulated. Select an image to open the experiment gallery.

| RGB565 Color Fundamentals | Graphics Primitives and HMI |
|:--:|:--:|
| [![Color Palette](experiments/04-RGB565-Color-Fundamentals/images/01-color-palette.jpg)](experiments/04-RGB565-Color-Fundamentals/README.en.md) | [![ONLINE](experiments/05-Graphics-Primitives-and-HMI/images/01-online.jpg)](experiments/05-Graphics-Primitives-and-HMI/README.en.md) |

| Text Rendering and Typography | Rendering Optimization and Benchmark |
|:--:|:--:|
| [![ONLINE 100%](experiments/06-Text-Rendering-and-Typography/images/01-online-100.jpg)](experiments/06-Text-Rendering-and-Typography/README.en.md) | [![ONLINE — offset 37 s](experiments/07-Rendering-Optimization-and-Benchmark/images/01-dashboard-online.png)](experiments/07-Rendering-Optimization-and-Benchmark/README.en.md) |

[Benchmark data, historical extracts and numerical audit](docs/evidence/TN31/README.md)

<!-- TN31-GALLERY-END -->

<!-- TN32-GALLERY-START -->
## Capacitive Touchscreen Gallery

Experiment 08–10: I2C discovery, raw coordinates, mapping and simulated buttons.

| I2C Discovery | Raw Touch | Interactive HMI |
|:--:|:--:|:--:|
| [![I2C scan](experiments/08-Capacitive-Touchscreen/images/01-hardware-i2c-scan.jpg)](experiments/08-Capacitive-Touchscreen/README.en.md) | [![Raw touch](experiments/09-Touch-Controller-and-Raw-Coordinates/images/03-center.jpg)](experiments/09-Touch-Controller-and-Raw-Coordinates/README.en.md) | [![Button ON](experiments/10-Touch-Mapping-and-Interactive-HMI/images/02-button-on.jpg)](experiments/10-Touch-Mapping-and-Interactive-HMI/README.en.md) |

[TN32 Engineering Evidence](docs/evidence/TN32/README.md)

<!-- TN32-GALLERY-END -->

<!-- TN33-GALLERY-START -->

## LVGL porting validation — Experiment 11

[Experiment 11 gallery](experiments/11-LVGL-Porting-and-Initialization/README.en.md) | [TN33 Engineering Evidence](docs/evidence/TN33/README.md)

[![LVGL click counter](experiments/11-LVGL-Porting-and-Initialization/images/03-clicks-10.jpg)](experiments/11-LVGL-Porting-and-Initialization/README.en.md)

Ten click events and nominal 125 s idle observation; no failed reads or invalid coordinates in the retest.

<!-- TN33-GALLERY-END -->

<!-- TN34-GALLERY-START -->

## LVGL widgets, events and data visualization — Experiments 12–14

[Engineering evidence TN34](docs/evidence/TN34/README.md) | [Image provenance](docs/TN34_IMAGE_PROVENANCE.tsv)

[Experiment 12](experiments/12-LVGL-Widgets-and-Styling/README.en.md)

[![Physical click counter 11](experiments/12-LVGL-Widgets-and-Styling/images/08-clicks-11.jpg)](experiments/12-LVGL-Widgets-and-Styling/README.en.md)

[Experiment 13](experiments/13-LVGL-Events-and-User-Interaction/README.en.md)

[![ON, 100%, SIGNAL AVAILABLE](experiments/13-LVGL-Events-and-User-Interaction/images/05-power-on-full.jpg)](experiments/13-LVGL-Events-and-User-Interaction/README.en.md)

[Experiment 14](experiments/14-LVGL-Data-Visualization/README.en.md)

[![Running, 65 samples, history 60/60](experiments/14-LVGL-Data-Visualization/images/03-running-history-60.jpg)](experiments/14-LVGL-Data-Visualization/README.en.md)

<!-- TN34-GALLERY-END -->

<!-- TN35-TN36-GALLERY-START -->
## Multi-Screen and Standalone HMI Gallery

Experiment 15 retest dated 31 December 2026; final HMI photos are shared Experiment 17/18 appearance evidence, exact run unknown. All network states are simulated.

| Multi-screen HMI | Cellular Gateway HMI (SIM) |
|:--:|:--:|
| [![HOME](experiments/15-LVGL-Multi-Screen-Interface/images/04-home-running.jpg)](experiments/15-LVGL-Multi-Screen-Interface/README.en.md) | [![ONLINE](shared-evidence/cellular-gateway-hmi/images/05-online-47.jpg)](shared-evidence/cellular-gateway-hmi/README.md) |

- [Experiment 15](experiments/15-LVGL-Multi-Screen-Interface/README.en.md)
- [Experiment 16](experiments/16-LVGL-Modular-HMI-Architecture/README.en.md)
- [Experiment 17](experiments/17-Cellular-Gateway-HMI-Finalization/README.en.md)
- [Experiment 18](experiments/18-Standalone-HMI-Validation/README.en.md)
- [TN35 evidence](docs/evidence/TN35/README.md)
- [TN36 evidence](docs/evidence/TN36/README.md)

<!-- TN35-TN36-GALLERY-END -->

## Experiment Index

| No. | Experiment | Topic |
|:--|:--|:--|
| 01 | [System Diagnostics](experiments/01-System-Diagnostics/) | ESP32 system diagnostics and characterization |
| 02 | [RGB LED and Backlight](experiments/02-RGB-LED-and-Backlight/) | RGB LED and backlight PWM testing |
| 03 | [TFT and SPI Initialization](experiments/03-TFT-and-SPI-Initialization/) | TFT initialization and SPI communication |
| 04 | [RGB565 Color Fundamentals](experiments/04-RGB565-Color-Fundamentals/) | RGB565 color representation |
| 05 | [Graphics Primitives and HMI](experiments/05-Graphics-Primitives-and-HMI/) | Graphics primitives and HMI prototyping |
| 06 | [Text Rendering and Typography](experiments/06-Text-Rendering-and-Typography/) | Text rendering and typography |
| 07 | [Rendering Optimization and Benchmark](experiments/07-Rendering-Optimization-and-Benchmark/) | Rendering optimization and benchmarking |
| 08 | [Capacitive Touchscreen](experiments/08-Capacitive-Touchscreen/) | Touchscreen I2C device scanning |
| 09 | [Touch Controller and Raw Coordinates](experiments/09-Touch-Controller-and-Raw-Coordinates/) | Touch controller identification and raw coordinates |
| 10 | [Touch Mapping and Interactive HMI](experiments/10-Touch-Mapping-and-Interactive-HMI/) | Touch coordinate mapping and interactive HMI |
| 11 | [LVGL Porting and Initialization](experiments/11-LVGL-Porting-and-Initialization/) | LVGL porting and driver integration |
| 12 | [LVGL Widgets and Styling](experiments/12-LVGL-Widgets-and-Styling/) | Widgets and reusable styles |
| 13 | [LVGL Events and User Interaction](experiments/13-LVGL-Events-and-User-Interaction/) | Event handling and user interaction |
| 14 | [LVGL Data Visualization](experiments/14-LVGL-Data-Visualization/) | Gauge, chart, and telemetry visualization |
| 15 | [LVGL Multi Screen Interface](experiments/15-LVGL-Multi-Screen-Interface/) | Multi-screen user interface |
| 16 | [LVGL Modular HMI Architecture](experiments/16-LVGL-Modular-HMI-Architecture/) | Hardware, application, and UI modularization |
| 17 | [Cellular Gateway HMI Finalization](experiments/17-Cellular-Gateway-HMI-Finalization/) | Cellular Gateway application model finalization |
| 18 | [Standalone HMI Validation](experiments/18-Standalone-HMI-Validation/) | Standalone HMI validation |

## Final HMI Architecture

```mermaid
flowchart TD
    A[Simulated Gateway Telemetry] --> B[Application Model]
    B --> C[LVGL UI Module]
    C --> D[Display Driver]
    D --> E[TFT Display]
    F[Capacitive Touchscreen] --> G[Touch Driver]
    G --> C
    C --> B
```

| Screen | Function |
|:--|:--|
| HOME | Modem and connectivity monitoring |
| DATA | CSQ, RSSI, and signal history visualization |
| DIAG | System diagnostics |
| SET | Simulated power, sampling, and history controls |

## Validation Results

See [Engineering Validation Summary](docs/VALIDATION.md)
for measured results and test limitations.

Standalone HMI baseline: **v1.0.0**.

All modem and connectivity states remain simulated.
UART communication with the ESP32-S3 Cellular Gateway
has not yet been implemented.

## Reproducing the Experiments

Each experiment is an independent PlatformIO project.

Example build from the ESP32-LVGL directory:

```powershell
pio run -d "experiments/18-Standalone-HMI-Validation"
```

Firmware upload:

```powershell
pio run -d "experiments/18-Standalone-HMI-Validation" -t upload
```

Serial monitor:

```powershell
pio device monitor --port COM7 --baud 115200
```

Adjust the serial port and verify hardware compatibility
before uploading.

## Technical Notes

Five LVGL Technical Notes are planned as TN 30-34.
These documents have not yet been published.

## Next Development

UART integration, actual telemetry exchange, command
acknowledgment, communication timeout, and recovery.

## Navigation

- [Engineering Learning Hub](../README.en.md)
- [Main repository](../../README.md)

<!-- TN37-ESP-NOW-START -->

## ESP-NOW standalone communication — Experiment 19–21

The next communication phase uses ESP-NOW between the gateway and HMI boards; cellular telemetry remains simulated. No LVGL integration or application ACK in these experiments.

- [Experiment 19 — ESP NOW Fundamentals](experiments/19-ESP-NOW-Fundamentals/README.en.md)
- [Experiment 20 — ESP NOW Structured Telemetry](experiments/20-ESP-NOW-Structured-Telemetry/README.en.md)
- [Experiment 21 — ESP NOW Payload Validation](experiments/21-ESP-NOW-Payload-Validation/README.en.md)
- [TN37 engineering evidence](docs/evidence/TN37/README.md)

![Experiment 21 validation](experiments/21-ESP-NOW-Payload-Validation/images/04-rejection-and-final.png)

<!-- TN37-ESP-NOW-END -->
