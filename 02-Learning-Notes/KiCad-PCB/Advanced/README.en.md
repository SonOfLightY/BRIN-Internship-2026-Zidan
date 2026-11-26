# Advanced — Schematic & PCB Design

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Case study:** An ESP32-S3 carrier board featuring an HX711 module, two HC-SR04 sensors, an SSD1306 I²C OLED, and four load-cell connectors.

**Author:** Zidan Fadil Yahya  
**Source:** Project files named `Advance Schematic Skripsi Zidan Fadil Yahya` (KiCad 10.0)  
**Context:** A case study originating from a personal undergraduate thesis project, documented as part of a learning portfolio; not official BRIN work.

## Choose Documentation

1. **[Advanced 01 — Schematic Design](01-Schematic-Design/README.md)** — Components, labels and buses, I/O pins, voltage levels, custom symbols, and ERC evidence.
2. **[Advanced 02 — PCB Design & Routing](02-PCB-Design/README.md)** — Custom footprints, two-layer layout, GND zones, Gerber files, DRC results, and a 3D preview.

## Evidence and Verification Summary

| Area | Observed results | Limitations |
|:--|:--|:--|
| **ERC** | **Passed — 0 violations, 4 ignored tests** | Four tests were ignored; this does not mean every possible error was checked. |
| **DRC** | **Passed — 0 violations, 0 unconnected items, 0 schematic parity issues, 0 ignored tests** | Results reflect the design state when the screenshot was captured; they are not evidence of physical electrical testing. |
| **PCB** | **14 footprints, 2 copper layers, 155 track segments, 0 vias, 1 zone** | Read from the PCB file; through-hole pads can provide connections between copper sides. |
| **Gerber** | F/B Cu, mask, paste, silkscreen, outline, and PTH/NPTH file sets | The presence of manufacturing outputs does not establish that the board was ordered, fabricated, or tested. |
| **3D** | A KiCad PCB preview is available | Not all component or module 3D models are represented in the preview. |

**Design status:** ERC and DRC are reported as passed based on the documented results above. These checks do not demonstrate successful fabrication or physical hardware operation.

## Project Source Files

The original Advanced KiCad project files are provided for learning and reviewing the schematic and PCB design:

- [Advanced KiCad Project Files](project-files/README.md)
- [KiCad Source Files](project-files/source/)
- [Gerber Manufacturing Files](project-files/manufacturing/gerber/)
- [PCB Drill Files](project-files/manufacturing/drill/)

**Software:** KiCad 10.0

**Note:** The project files are provided for technical documentation and learning purposes. Physical hardware functionality and fabrication results have not been verified.

## Ownership and Publication Notice

This repository is a personal learning and development portfolio created during my internship at BRIN, not an official institutional repository. Published documentation is limited to personal materials.

---

[← Back to KiCad Learning Hub](../README.en.md) · [Back to Learning Notes](../../README.en.md)
