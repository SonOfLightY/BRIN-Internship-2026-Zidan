# Beginner 01 — Schematic Design

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Case study:** LM393 Automatic Light Detector  
**Author:** Zidan Fadil Yahya  
**Source software:** KiCad 10.0 (`eeschema` generator, file version 20260306)  
**Type:** Electronics schematic exercise, personal portfolio  
**Status:** **ERC passed**, as confirmed by the project owner; **PCB DRC also passed**. Physical hardware testing has not been verified. The detailed ERC report is not included in this documentation.

[← Back to Beginner](../README.en.md) · [Continue to PCB Design →](../02-PCB-Design/README.md)

---

## 1. Learning objectives

- Build a light-detection circuit schematic using an LDR sensor and the LM393 comparator IC.
- Understand schematic symbols, reference designators, net connectivity, resistors, capacitors, and the power connector.
- Explain how changing light intensity affects the sensor voltage and LED response.
- Understand the Electrical Rules Checker (ERC) and its limitations.

## 2. Schematic visualization

![LM393 Automatic Light Detector schematic — visualization derived from KiCad source files](images/schematic-source-derived.png)

*This image was created from symbol coordinates, wires, and labels in the `.kicad_sch` file. It is a source-derived visualization, not a screenshot from the KiCad schematic editor.*

Original source: [`LM393_Automatic_Light_Detector.kicad_sch`](../project-files/LM393_Automatic_Light_Detector.kicad_sch)

## 3. Component list from the schematic

| Ref | Value / type | Quantity | Function |
|---|---|---:|---|
| U1 | LM393 (dual comparator, DIP-8) | 1 IC, 3 symbol units | Compares sensor and reference voltages; the third symbol unit contains the power pins |
| LDR1 | Photoresistor (value not specified) | 1 | Changes resistance with light intensity |
| R1 | 10 kΩ | 1 | Series resistor in the upper portion of the sensor circuit |
| R2 | 10 kΩ | 1 | Resistor from the `Sensor` node to GROUND |
| R3 | 20 kΩ | 1 | Upper resistor of the `VREF` voltage divider |
| R4 | 10 kΩ | 1 | Lower resistor of the `VREF` voltage divider |
| R5 | 10 kΩ | 1 | Pull-up resistor for the LM393 open-collector output |
| R6 | 1 kΩ | 1 | LED current-limiting resistor |
| C1 | 100 nF | 1 | Decoupling between +5V and GROUND |
| D1 | LED | 1 | Comparator output indicator |
| J1 | 1×2 connector | 1 | +5V / GROUND power input |
| `#FLG01`, `#FLG02` | `PWR_FLAG` | 2 symbols | Marks power sources for ERC; not physical components |

**Note:** the `.kicad_sch` file places symbol `U1` three times (units 1, 2, and 3), but all three units represent **one physical LM393 IC** on the PCB.

## 4. Nets and important connections

Based on the nets in the project's corresponding PCB file, the main connections are as follows:

| Net | Connected to |
|---|---|
| `+5V` | J1-2, R1-1, R3-1, R5-1, R6-1, C1-1, U1-8 |
| `GROUND` | J1-1, R2-2, R4-2, C1-2, U1-4, U1-5 |
| `Sensor` | LDR1-2, R2-1, U1-3 (+) |
| `VREF` | R3-2, R4-1, U1-2 (−), U1-6 (−) |
| `OUT` | U1-1, R5-2, D1-1 (cathode) |
| `Net-(LDR1-Pad1)` | R1-2, LDR1-1 |
| `Net-(D1-A)` | R6-2, D1-2 (anode) |

U1-7 (the second comparator's output) is marked *no-connect*. The second comparator's inputs remain connected (pin 5 to GROUND and pin 6 to VREF). Do not assume that both comparators are actively used for two separate functions.

## 5. Circuit operation

### 5.1 LDR sensor path

The path identified in the schematic/PCB is:

`+5V → R1 (10 kΩ) → LDR1 → Sensor → R2 (10 kΩ) → GROUND`

Thus, **the LDR is in series with R1 above the Sensor node**, while R2 is below that node. Under an ideal model that neglects the comparator's input loading, the sensor voltage is:

$$
V_{Sensor}=V_{CC}\frac{R_2}{R_1+R_{LDR}+R_2}
$$

In brighter conditions, LDR resistance generally decreases, causing `V_Sensor` to increase. In darker conditions, LDR resistance increases, causing `V_Sensor` to decrease.

### 5.2 VREF reference voltage

`+5V → R3 (20 kΩ) → VREF → R4 (10 kΩ) → GROUND`

$$
V_{REF}=5\,\mathrm V\times\frac{10}{20+10}\approx 1.67\,\mathrm V
$$

For the ideal component values in this design, the `V_Sensor ≈ V_REF` switching threshold occurs at an LDR resistance of approximately **10 kΩ**. The light-intensity threshold in lux cannot be determined without the actual LDR's characteristics and calibration.

| Example LDR resistance | `V_Sensor` (ideal 5 V supply) | Compared with VREF |
|---:|---:|---|
| 1 kΩ (brighter) | ~2.38 V | Higher |
| 10 kΩ (near threshold) | ~1.67 V | Approximately equal |
| 100 kΩ (darker) | ~0.42 V | Lower |

### 5.3 LM393, pull-up resistor, and LED

The LM393 is a **dual-comparator IC**, not a light-sensor module. The LDR is the light-sensitive element. The first comparator uses `U1-3` as the non-inverting (+) input, `U1-2` as the inverting (−) input, and `U1-1` as its output.

The LM393 output is **open-collector**: it can pull the output node low but cannot actively drive it high. Therefore, `R5 (10 kΩ)` pulls `OUT` to `+5V` when the comparator's output transistor is off.

The identified indicator path is `+5V → R6 (1 kΩ) → LED D1 (anode → cathode) → OUT`.

- **Dark:** `V_Sensor < V_REF` → the LM393 pulls `OUT` low → current can flow through R6 and the LED into the LM393 output → **LED on** (as designed).
- **Bright:** `V_Sensor > V_REF` → the output transistor stops pulling low; R5 pulls `OUT` high → the LED's voltage difference decreases → **LED off** (as designed).

This describes the **expected behavior based on the circuit connections**, not a physical test result. Without a feedback resistor to create *hysteresis*, the LED may flicker as the light level fluctuates near the switching threshold.

### 5.4 Capacitor and power supply

`C1 = 100 nF` is connected between `+5V` and `GROUND` to help suppress high-frequency power-supply noise and ripple. The schematic uses the `+5V` label as the **chosen design supply**, not as proof that the LM393 can only operate at 5 V. Using another supply voltage requires reviewing the IC operating range, resistors, LED, and overall circuit.

## 6. Schematic design steps (reconstructed from the final design)

1. Create a new project in KiCad.
2. Place the LM393, photoresistor, resistors R1–R6, LED, capacitor, and two-pin connector.
3. Assign component values and reference designators.
4. Connect the circuit using wires, junctions, and net labels (`+5V`, `GROUND`, `Sensor`, `VREF`, `OUT`).
5. Place `PWR_FLAG` symbols on the supply nets as required by ERC.
6. Assign suitable through-hole footprints and transfer the schematic to the PCB Editor.
7. Run **Inspect → Electrical Rules Checker**. **ERC was reported as passed by the project owner**, but the detailed report was not included in the source documentation used for this page.

*These steps reconstruct a typical workflow consistent with the final project files. They are not a verified chronological record of the original actions.*

## 7. Checks and documentation still needed

- [x] Confirm ERC status: **passed**, according to the project owner's report.
- [ ] Attach an ERC report or screenshot with error/warning counts, if available.
- [ ] Check LED orientation and LM393 pinout against the datasheets of the physical components used.
- [ ] Specify the LDR model/part number and its resistance characteristics.
- [ ] Measure `Sensor`, `VREF`, and `OUT` under bright and dark conditions during physical testing (if performed).
- [ ] Consider hysteresis if repetitive switching occurs near the threshold.

## 8. Learning summary

The schematic uses a **voltage comparator** rather than relying on the LDR's resistance change to drive the LED directly. The sensor divider (R1–LDR–R2), reference divider (R3–R4), open-collector output (R5), and LED current limiter (R6) work together to determine circuit behavior.

**Final status:** the schematic file is available and has been statically analyzed; **ERC was confirmed as passed** by the project owner. This document does not invent a numerical ERC result that has not been supported by an attached report. The PCB design's DRC pass has also been confirmed, but successful physical hardware testing has not been claimed.

## Ownership and Publication Notice

This repository is a personal learning and development portfolio created during my internship at BRIN, not an official institutional repository. Published documentation is limited to personal materials.

---

[← Beginner Index](../README.en.md) · [Next: PCB Design & Routing →](../02-PCB-Design/README.md) · [↑ KiCad Index](../../README.en.md)
