# Advanced KiCad — Original Project Files

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Project:** ESP32-S3 multisensor carrier board (a personal undergraduate thesis case study)  
**EDA software:** KiCad 10.0  
**Maintainer:** Zidan Fadil Yahya

[← Advanced Overview](../README.en.md) · [Advanced Schematic](../01-Schematic-Design/README.en.md) · [Advanced PCB](../02-PCB-Design/README.en.md)

## Source files

The [`source/`](source/) directory contains three native KiCad files with the **same original basename**:

- `.kicad_pro` — project settings
- `.kicad_sch` — editable schematic
- `.kicad_pcb` — editable PCB layout

**How to open:** Download the contents of `source/`, keep all three files together in one directory, and open the `.kicad_pro` file using KiCad 10.0.

## Manufacturing outputs

- [`manufacturing/gerber/`](manufacturing/gerber/) — F.Cu, B.Cu, solder mask, paste, silkscreen, Edge.Cuts, and Gerber job file
- [`manufacturing/drill/`](manufacturing/drill/) — PTH and NPTH drill files

These files document **fabrication preparation only**, not a manufactured PCB or a successful physical test. Before placing an order, review all generated files, hole sizes, design constraints, and board stackup with the intended PCB manufacturer.

## Custom library note

The source schematic embeds the custom symbols used in the design, while the PCB file embeds the placed footprint definitions. The original reusable `BRIN_Custom.kicad_sym` symbol library and `.pretty/*.kicad_mod` files were **not provided as independent files** in this package.

Those library files may be added if they are available and can be distributed. The `BRIN_Custom` library name **does not mean this is an official BRIN repository**.

## Validation status

Advanced verification evidence is available in the linked documentation:

| Check | Documented result | Note |
|:--|:--|:--|
| **ERC** | **Passed:** 0 reported violations; 4 ignored tests | Four tests were ignored in the configuration shown in the screenshot |
| **DRC** | **Passed:** 0 reported violations, 0 unconnected items, 0 schematic parity issues | Result based on previously supplied screenshots |

These results are based on screenshots provided earlier. **This package was not independently re-checked** using the KiCad ERC or DRC engines. The results also do not establish successful physical hardware operation.

## Ownership and Publication Notice

This repository is a personal learning and development portfolio created during my internship at BRIN, not an official institutional repository. Published documentation is limited to personal materials.

---

[← Back to Advanced](../README.en.md) · [Back to Learning Hub](../../README.en.md)
