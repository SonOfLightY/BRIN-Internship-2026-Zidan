# Beginner — Schematic & PCB

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

## Case Study Overview

**Case study:** LM393 Automatic Light Detector, an automatic light-detection circuit with an LED indicator.

The Beginner documentation introduces electronic circuit design with KiCad, covering the process from schematic design to PCB layout.

## Learning Path

1. **[Beginner 01 — Schematic Design](01-Schematic-Design/README.md)** — component functions, circuit operation, basic equations, and *Electrical Rules Check* (ERC).
2. **[Beginner 02 — PCB Design & Routing](02-PCB-Design/README.md)** — through-hole footprint selection, two-layer PCB layout, routing, Gerber/drill files, and *Design Rules Check* (DRC).

## Project Source Files

The original design files are available in the [`project-files/`](project-files/) directory.

The `.kicad_prl` file is excluded because it stores local KiCad session preferences rather than essential design files needed to study the project.

Visualizations in the two learning-material README files were derived from symbol and trace coordinates in the source files; they are **not official screenshots captured from KiCad**.

## Verification Status

| Check | Status | Notes |
|:--|:--|:--|
| Electrical Rules Check (ERC) | **Passed** | Confirmed by the project owner. |
| Design Rules Check (DRC) | **Passed** | Confirmed by the project owner. |
| Physical hardware testing | **Not confirmed** | Passing ERC/DRC does not establish successful operation of an assembled circuit. |
| Fabrication and testing of a manufactured PCB | **Not confirmed** | Physical production and validation are not claimed. |

> **Verification note:** ERC and DRC evaluate applicable design rules for the checked design state. They do not replace functional testing, electrical measurements, or hardware validation after fabrication.

## Ownership and Publication Notice

This repository is a personal learning and development portfolio created during my internship at BRIN, not an official institutional repository. Published documentation is limited to personal materials.

---

[Back to KiCad Learning Hub](../README.en.md) · [Back to Learning Notes](../../README.en.md)
