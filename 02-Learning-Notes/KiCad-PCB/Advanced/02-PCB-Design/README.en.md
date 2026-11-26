# Advanced 02 — PCB Design & Routing

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Case study:** ESP32-S3 carrier board with HX711, two HC-SR04 ultrasonic sensors, an SSD1306 I²C OLED, and load-cell connectors  
**Author:** Zidan Fadil Yahya  
**Source application:** KiCad 10.0 (`pcbnew`); Gerber outputs generated using KiCad `10.0.8`  
**Status:** Design and fabrication files are available; photographs of a fabricated PCB and physical electronic test results are not yet available.

[← Back to Advanced](../README.en.md) · [View Advanced Schematic](../01-Schematic-Design/README.en.md)

---

## 1. Learning objectives

- Design **custom carrier footprints** for ESP32-S3 and HX711 modules.
- Position sensor, display, and load-cell connectors for convenient access.
- Transfer schematic nets to the PCB and route them using **two copper layers**.
- Implement a **GND copper zone**, review clearances, and run DRC.
- Prepare **Gerber** and **drill** files for fabrication.

## 2. KiCad PCB view

![KiCad PCB — top view](images/pcb-layout.png)

*Figure 1. Screenshot of the PCB Editor showing the board layout, copper traces, GND area, and footprints. The colors and lines reflect the editor display; this is not a photograph of a manufactured board.*

## 3. Design data from `.kicad_pcb`

| Parameter | Recorded data |
|:--|:--|
| Board shape and nominal outline | Rectangle measuring `63 × 70 mm`, based on `Edge.Cuts` (`start 33.5, 31.5` — `end 96.5, 101.5`) |
| Signal copper layers | **F.Cu + B.Cu** (2 copper layers) |
| Configured board thickness | **1.6 mm** |
| Total footprints | **14** |
| Routed track segments | **155** (96 on F.Cu and 59 on B.Cu) |
| Vias | **0** |
| Copper zones | **1**, GND on F.Cu |
| Physical connectors | **8** (J1–J8) |
| Through-hole resistors | **4** (R1–R4: 6.8 kΩ and 10 kΩ) |

Having zero vias does not mean only one copper layer is active: **through-hole** pads can connect copper on both sides. The `gbrjob` metadata reports dimensions close to **63.05 × 70.05 mm**, because it includes the board-outline stroke width.

## 4. Custom footprints

### ESP32-S3 carrier (U1)

![ESP32-S3 custom footprint](images/footprint-esp32.png)

The footprint has two long rows of through-hole pads for the development board. The screenshot shows `PIN 1` and `USB SIDE` labels to indicate orientation. Pad positions and silkscreen markings must be checked against the actual development board dimensions and *pinout*.

### HX711 breakout carrier (U2)

![HX711 custom footprint](images/footprint-hx711.png)

The footprint includes 10 through-hole pads (E+, E−, A+, A−, B+, B−, VCC, GND, DOUT, SCK). The B channel is not used in the current schematic.

**Audit note:** The footprint editor screenshot shows the `REF**` / `${REFERENCE}` placeholders, which are part of the footprint editing view. Check that the exported reference markings and silkscreen match the intended design. Retain the original custom library if the footprint needs to be edited consistently on another computer; its geometry is already embedded in the existing PCB file.

## 5. Placement and routing strategy

- U1 (ESP32-S3) is located on the left side of the board; U2 (HX711) is at the upper right.
- Four load-cell connectors are placed near the HX711 routes and grouped as `UPPER/LOWER` and `LEFT/RIGHT`.
- R1/R2 and R3/R4 form two ECHO voltage-divider pairs for the ultrasonic sensors.
- J2/J3 (HC-SR04), J8 (OLED), and J1 (sensor power) are grouped in the lower-right area.
- Routing uses 96 segments on F.Cu and 59 on B.Cu, together with one GND zone on F.Cu.

This placement description reflects the **geometry stored in the design**, not evidence of optimized EMC, *signal integrity*, or analog performance. Ground-return paths and trace spacing should be reviewed carefully for sensitive HX711 measurements.

## 6. Design Rules Checker (DRC)

![DRC verification results](images/drc-results.png)

| Screenshot indicator | Result |
|:--|--:|
| `Violations` | **0** |
| `Unconnected Items` | **0** |
| `Schematic Parity` | **0** |
| `Ignored Tests` | **0** |

The screenshot shows the *Refill zones before performing DRC* option selected. **Interpretation:** DRC completed for the design state shown, with no reported violations or unconnected items. This does not establish physical component compatibility, fabrication quality, electrical performance, or successful assembly.

## 7. 3D preview

![KiCad 3D Viewer](images/pcb-3d-preview.png)

*Figure 5. KiCad PCB 3D preview. Models of resistors and connectors are visible, but the ESP32-S3 and HX711 modules are not shown as complete 3D component bodies. This is not a photograph of assembled hardware.*

## 8. Prepared manufacturing files

The provided source materials include:

- **Copper:** `F_Cu.gbr`, `B_Cu.gbr`.
- **Solder mask:** `F_Mask.gbr`, `B_Mask.gbr`.
- **Solder paste:** `F_Paste.gbr`, `B_Paste.gbr`.
- **Silkscreen:** `F_Silkscreen.gbr`, `B_Silkscreen.gbr`.
- **Board outline:** `Edge_Cuts.gbr`.
- **Drill:** `PTH.drl`, `NPTH.drl`.
- **Gerber job metadata:** `job.gbrjob` (KiCad 10.0.8, generated on November 21, 2026, according to the metadata).

The original documentation states that these manufacturing files were **not included in the public documentation package**. If they are subsequently approved for sharing, production files can be placed separately under `project-files/manufacturing/`. Always inspect the Gerber and drill outputs in Gerber Viewer before submitting them to a fabricator.

## 9. Pre-fabrication and testing checklist

- [x] The DRC screenshot shows 0 violations / 0 unconnected / 0 parity issues (for the captured design state).
- [x] Gerber and drill files are available in the user-provided source materials.
- [ ] Confirm PCB manufacturing specifications (thickness, solder mask, surface finish, drill sizes) with the fabricator.
- [ ] Verify *mechanical fit*, USB position, *keepouts*, component height, and custom-footprint tolerances.
- [ ] Verify the `+5V_MAIN` supply, GND routing, backfeed protection, and logic-level compatibility.
- [ ] Record fabrication, soldering, continuity testing, and functional test results when a physical board becomes available.

## Ownership and Publication Notice

This repository is a personal learning and development portfolio created during my internship at BRIN, not an official institutional repository. Published documentation is limited to personal materials.

---

[← Back to Advanced](../README.en.md) · [View Advanced Schematic](../01-Schematic-Design/README.en.md) · [Back to KiCad Learning Hub](../../README.en.md)
