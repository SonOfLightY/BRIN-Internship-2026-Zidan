# Beginner 02 — PCB Design & Routing

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Case study:** LM393 Automatic Light Detector  
**Author:** Zidan Fadil Yahya  
**Source:** `LM393_Automatic_Light_Detector.kicad_pcb` (`pcbnew` generator, KiCad 10.0)  
**Status:** PCB geometry and manufacturing files have been inspected statically; **DRC passed according to the project owner's confirmation**. Fabrication and physical testing have not been confirmed.

[← Back to Beginner](../README.en.md) · [Read schematic documentation](../01-Schematic-Design/README.en.md)

---

## 1. Learning objectives

- Convert a footprint-assigned schematic into a two-layer PCB layout.
- Understand through-hole component placement, front/back copper, nets, solder mask, silkscreen, and the PCB outline.
- Perform manual routing, check design rules, and prepare Gerber and drill files.

## 2. PCB design preview

![LM393 PCB layout — visualization derived from the original project coordinates](images/pcb-layout-source-derived.png)

*The preview was generated from footprint and track coordinates in the `.kicad_pcb` file (front copper shown in orange, back copper in blue). It is not a KiCad render or a DRC result. The copper zone is illustrated schematically rather than reproduced precisely from all Gerber polygons.*

Design file: [`LM393_Automatic_Light_Detector.kicad_pcb`](../project-files/LM393_Automatic_Light_Detector.kicad_pcb)

## 3. PCB specifications from the source file

| Parameter | Identified value |
|---|---|
| Board outline dimensions | **58.5 × 46 mm** (`Edge.Cuts`: x 58.5–117; y 60–106) |
| Copper layers | **2 layers:** F.Cu and B.Cu |
| PCB thickness in the project | **1.6 mm** |
| Material recorded in the stackup | FR4, 1.51 mm core dielectric (design value) |
| Copper thickness per layer | 0.035 mm (35 µm, stackup value) |
| Number of physical footprints | **11** |
| Track segments | **41** (27 on F.Cu, 14 on B.Cu) |
| Track segment width | **0.20 mm** for every identified segment |
| Vias | **0** |
| Copper zone | **1 GROUND zone on F.Cu**, with filled-polygon data in the PCB file |
| Fabrication outputs | Top/bottom Gerber files, solder mask, silkscreen, paste, outline, and PTH/NPTH drill files available |
| Finish | `None` in the Gerber job file; the manufacturing surface finish has not been specified |

These values describe the project configuration and stored geometry; they are **not** a confirmation of manufacturability by a PCB fabrication service.

## 4. Footprints used

| Ref | KiCad footprint | Technology |
|---|---|---|
| U1 | `Package_DIP:DIP-8_W7.62mm` | THT |
| LDR1 | `OptoDevice:R_LDR_5.1x4.3mm_P3.4mm_Vertical` | THT |
| D1 | `LED_THT:LED_D5.0mm` | THT |
| R1–R6 | `Resistor_THT:R_Axial_DIN0207_L6.3mm_D2.5mm_P7.62mm_Horizontal` | THT |
| C1 | `Capacitor_THT:C_Disc_D5.0mm_W2.5mm_P5.00mm` | THT |
| J1 | `Connector_Molex:Molex_KK-254_AE-6410-02A_1x02_P2.54mm_Vertical` | THT |

All identified component pads use the `thru_hole` type, so F.Cu and B.Cu traces can connect through plated component pads. Therefore, **zero vias does not mean the back copper layer is unused**.

## 5. Placement and routing principles

### 5.1 Placement

The source file places LDR1 near the left edge, U1 near the center, the resistor network toward the top/right, C1 toward the bottom, and D1 at the lower right. Board connections follow the schematic nets, including `Sensor`, `VREF`, `OUT`, `+5V`, and `GROUND`.

### 5.2 Routing

The design uses F.Cu (27 segments) and B.Cu (14 segments), with 0.20 mm track widths on both layers. **DRC has been confirmed as passed by the project owner**, but the selected track width should still be assessed against the fabrication service's capabilities, current requirements, and any changes to the final design. A detailed numerical DRC report was not included in the supplied source documentation.

### 5.3 Copper zone

One `GROUND` copper zone exists on F.Cu, and the PCB file contains filled-polygon data. The zone provides copper connected to the GROUND net where the clearances and connections are valid.

### 5.4 Mechanical outline

The rectangular `Edge.Cuts` outline measures 58.5 × 46 mm. The Gerber job reports 58.55 × 46.05 mm because it accounts for the 0.05 mm outline line width; **these figures do not indicate conflicting design dimensions**.

## 6. PCB design workflow (reconstructed from the final design)

1. Assign footprints to the schematic and update the PCB from the schematic.
2. Check the board outline and define the perimeter on `Edge.Cuts`.
3. Place the 11 footprints to support logical routing and assembly.
4. Route traces on F.Cu and B.Cu, using the stored 0.20 mm track width.
5. Add and fill the GROUND copper zone on F.Cu.
6. Review solder mask, silkscreen, pads, and mechanical constraints.
7. Run **Inspect → Design Rules Checker**. **The project owner has confirmed that DRC passed**, although a detailed DRC report was not included in the supplied source documentation.
8. Export Gerber/Excellon drill files and inspect the layers in Gerber Viewer.

*This is a technically consistent reconstruction of the workflow from the final files, not an independently verified chronological record of interface actions.*

## 7. Included Gerber and drill files

The files in [Gerber-and-Drill](../project-files/Gerber-and-Drill/) originate from the user's project source materials.

| Layer / output | File |
|---|---|
| Front copper | `*-F_Cu.gbr` |
| Back copper | `*-B_Cu.gbr` |
| Front / back mask | `*-F_Mask.gbr`, `*-B_Mask.gbr` |
| Front / back silkscreen | `*-F_Silkscreen.gbr`, `*-B_Silkscreen.gbr` |
| Front / back paste | `*-F_Paste.gbr`, `*-B_Paste.gbr` |
| Board outline | `*-Edge_Cuts.gbr` |
| Excellon plated drill | `*-PTH.drl` |
| Excellon non-plated drill | `*-NPTH.drl` |
| Gerber job metadata | `*-job.gbrjob` |

**Note:** The front/back paste files contain only headers or metadata, with no plotted aperture geometry or objects. The NPTH drill file contains no hole coordinates; all 28 recorded hole coordinates appear in the PTH file. Recheck these outputs in Gerber Viewer before sending the files to a fabrication service.

## 8. Final checks and open items

- [x] **Run DRC: passed according to the project owner's confirmation.** A detailed report or screenshot may be added later as supporting documentation.
- [ ] Compare pad counts, nets, and layers against the schematic when using **Update PCB from Schematic**.
- [ ] Verify the GROUND zone fill and clearances on the revision intended for manufacturing.
- [ ] Check footprint dimensions against the actual components, particularly the LDR and connector.
- [ ] Confirm D1 anode/cathode orientation and LM393 pin 1 against the physical components.
- [ ] Inspect Gerber and drill files in Gerber Viewer, including the outline and hole diameters.
- [ ] Re-run DRC after any design changes before fabrication.
- [ ] Record physical PCB test results, if a board is fabricated, including voltages at `Sensor`, `VREF`, and `OUT`.

## 9. Conclusion

The source design describes a **two-layer PCB with 11 through-hole footprints** implementing the LM393 light-detection circuit. Traces are present on both copper layers, and Gerber/drill outputs are available. **DRC passed according to the project owner's confirmation**, but the supplied source documentation does not include a detailed DRC report. This **does not establish that the PCB has been fabricated or successfully tested in hardware**.

## Ownership and Publication Notice

This repository is a personal learning and development portfolio created during my internship at BRIN, not an official institutional repository. Published documentation is limited to personal materials.

---

[← Beginner Index](../README.en.md) · [Back to Schematic Design](../01-Schematic-Design/README.en.md) · [KiCad-PCB Index](../../README.en.md)
