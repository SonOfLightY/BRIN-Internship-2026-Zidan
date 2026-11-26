# KiCad — Schematic & PCB Design

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

A KiCad **Learning Hub** covering **Beginner** through **Advanced** levels. This section contains personal technical notes, exercises, and case studies documented during the internship. These materials are separate from official institutional work.

## Learning Path

| Level | Schematic | PCB | Case study |
|:--|:--|:--|:--|
| **Beginner** | [01 — Beginner Schematic Design](Beginner/01-Schematic-Design/README.md) | [02 — Beginner PCB Design](Beginner/02-PCB-Design/README.md) | LM393 Automatic Light Detector |
| **Advanced** | [01 — Advanced Schematic Design](Advanced/01-Schematic-Design/README.md) | [02 — Advanced PCB Design & Routing](Advanced/02-PCB-Design/README.md) | ESP32-S3, HX711, dual HC-SR04, OLED, load cell |

**Index pages:** [Beginner](Beginner/README.md) · [Advanced](Advanced/README.md).

## Documented Competencies

- Understanding schematic symbols, footprints, net connections, and labeling conventions.
- Creating custom symbols and footprints for modules or carrier boards.
- Organizing signal paths, buses, connectors, and power distribution.
- Designing two-layer PCBs, performing routing, defining copper zones, and exporting manufacturing files.
- Documenting ERC/DRC results without treating them as evidence of functional hardware testing.

## Design Verification Status

| Case study | ERC | DRC | Physical hardware testing |
|:--|:--|:--|:--|
| **Beginner — LM393 Automatic Light Detector** | **Passed** | **Passed** | Not yet claimed as verified |
| **Advanced — ESP32-S3 Multi-Sensor Interface Board** | **Passed** | **Passed** | Not yet claimed as verified |

The ERC and DRC pass status for both levels is based on the project owner's confirmation. For the Advanced design, the recorded checks show **0 ERC violations with 4 ignored tests**, along with **0 DRC violations, 0 unconnected items, and 0 schematic parity issues** for the reviewed design state.

> **Verification scope:** Passing ERC and DRC concerns schematic and PCB design-rule checks. These results alone do not demonstrate successful physical fabrication, assembly, or hardware operation.

## Ownership and Publication Notice

This repository is a personal learning and development portfolio created during my internship at BRIN, not an official institutional repository. Published documentation is limited to personal materials.

---

[View the complete learning index](../README.en.md) · [Back to the main repository](../../README.en.md)
