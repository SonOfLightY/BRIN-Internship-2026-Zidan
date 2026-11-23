# Advanced KiCad — Original Project Files

**Project:** ESP32-S3 multisensor carrier board (studi kasus dari skripsi pribadi)  
**EDA:** KiCad 10.0  
**Maintainer:** Zidan Fadil Yahya

[← Advanced Overview](../README.md) · [Advanced Schematic](../01-Schematic-Design/README.md) · [Advanced PCB](../02-PCB-Design/README.md)

## Source files

The `source/` directory contains three native KiCad files with the **same original basename**:

- `.kicad_pro` — project settings
- `.kicad_sch` — editable schematic
- `.kicad_pcb` — editable PCB layout

To open: download the `source/` directory, keep the three files together, then open the `.kicad_pro` file with KiCad 10.0.

## Manufacturing outputs

- `manufacturing/gerber/` — F.Cu, B.Cu, solder mask, paste, silkscreen, Edge.Cuts and Gerber job file
- `manufacturing/drill/` — PTH and NPTH drill files

These files document **fabrication preparation only**, not a manufactured PCB or a passing physical test. Review all generated files, hole sizes, design constraints, and board stackup with the intended PCB manufacturer before ordering.

## Custom library note

The source schematic embeds the custom symbols used in the design; the PCB file embeds the placed footprint definitions. The original, reusable `BRIN_Custom.kicad_sym` symbol library and `.pretty/*.kicad_mod` files were **not provided as independent files** in this package. They should be added only if available and authorized for distribution. The `BRIN_Custom` library name does not mean this is an official BRIN repository.

## Validation status

Evidence of Advanced ERC (0 reported violations; 4 ignored tests) and DRC (0 reported violations, 0 unconnected, 0 schematic parity) is in the linked documentation. These are results from previously supplied screenshots; this package was **not independently re-checked** with the KiCad ERC or DRC engines.

## Publication reminder

This project is documented as personal academic learning. Check copyright, any institutional rules, embedded metadata, and design ownership before publishing source and fabrication files in a **public** repository. A previous public version or clone cannot be reliably recalled by switching back to private.
