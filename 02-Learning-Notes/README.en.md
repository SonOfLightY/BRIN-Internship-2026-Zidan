# Engineering Learning Hub

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

Engineering learning documentation by **Zidan Fadil Yahya**. This section contains personal learning exercises completed during an internship in the BRIN environment at KST Serpong, OREI; it is **not** an official BRIN repository or documentation. The Advanced case study originates from a personal undergraduate thesis project, as indicated by the original source file names.

## ESP32 Firmware Debugging

| Level | Material | Status |
|:--|:--|:--|
| **Fundamental** | [ESP32-S3 Hardware Debugging](ESP32-GDB-Debugging/ESP32-S3-Fundamental/README.en.md) | Tested on physical hardware |

Topics include ESP-IDF, Native USB JTAG, GDB,
OpenOCD, breakpoints, watchpoints, memory inspection,
and debugging through Visual Studio Code.

- [ESP32 GDB Debugging Hub](ESP32-GDB-Debugging/README.en.md)

## ESP32 LVGL Development

| Topic | Status |
|:--|:--|
| [ESP32 LVGL Learning Notes](ESP32-LVGL/README.en.md) | 18 experiments completed |
| [Standalone HMI Validation](ESP32-LVGL/docs/VALIDATION.md) | Accepted with documented deviation |

Topics include TFT, SPI, RGB565, capacitive touchscreen,
LVGL, modular HMI, and standalone Cellular Gateway HMI validation.

## KiCad Learning Path

| Level | Material | Case study | Documented topics |
|:--|:--|:--|:--|
| **Beginner** | [01 — Schematic Design](KiCad-PCB/Beginner/01-Schematic-Design/README.md) | LM393 Automatic Light Detector | Components, nets, comparator concepts |
| **Beginner** | [02 — PCB Design & Routing](KiCad-PCB/Beginner/02-PCB-Design/README.md) | LM393 Automatic Light Detector | Footprints, layout, Gerber files |
| **Advanced** | [01 — Schematic Design](KiCad-PCB/Advanced/01-Schematic-Design/README.md) | ESP32-S3, HX711, HC-SR04, OLED, load cell | Custom symbols, buses, labels, ERC |
| **Advanced** | [02 — PCB Design & Routing](KiCad-PCB/Advanced/02-PCB-Design/README.md) | ESP32-S3 multi-peripheral carrier | Custom footprints, two-layer PCB, DRC, 3D |

## Navigation

- [KiCad-PCB — learning path overview](KiCad-PCB/README.md)
- [Beginner — index page](KiCad-PCB/Beginner/README.md)
- [Advanced — index page](KiCad-PCB/Advanced/README.md)
- [Back to main repository](../README.en.md)

## Verification Status

| Project | ERC | DRC | Physical hardware testing |
|:--|:--|:--|:--|
| **Beginner — LM393 Automatic Light Detector** | **Passed** | **Passed** | Not yet claimed as verified |
| **Advanced — ESP32-S3 Multi-Sensor Interface Board** | **Passed** | **Passed** | Not yet claimed as verified |

- **Beginner:** both **ERC and DRC have passed**, as confirmed by the project owner. Detailed numerical results are not included on this index page.
- **Advanced:** the ERC screenshot shows **0 violations** and **4 ignored tests**; the DRC screenshot shows **0 violations, 0 unconnected items, 0 schematic parity issues, and 0 ignored tests**. These results apply to the design state captured in the screenshots.

> **Verification note:** Passing ERC and DRC indicates that the design met the applicable electrical and PCB design-rule checks at the time of verification. It does not, by itself, demonstrate successful physical hardware operation after fabrication and assembly.

## Ownership and Publication Notice

This repository is a personal learning and development portfolio created during my internship at BRIN, not an official institutional repository. Published documentation is limited to personal materials.
