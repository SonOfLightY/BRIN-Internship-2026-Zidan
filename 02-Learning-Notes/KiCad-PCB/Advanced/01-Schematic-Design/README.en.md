# Advanced 01 — Schematic Design

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Case study:** ESP32-S3, HX711, two HC-SR04 sensors, SSD1306 I²C OLED, and load-cell connections  
**Author:** Zidan Fadil Yahya  
**Source application:** KiCad 10.0 (`eeschema`; the schematic file identifies generator version 10.0)  
**Purpose:** Document the engineering design and concepts from the original schematic without claiming that the hardware has been tested.

[← Back to Advanced](../README.en.md) · [Continue to Advanced PCB →](../02-PCB-Design/README.md)

---

## 1. Learning Objectives

- Build a multi-component schematic integrating a microcontroller, ultrasonic sensors, weight measurement hardware, and an I²C display.
- Create and use **custom symbols** for the ESP32-S3 DevKit and HX711 breakout within the `BRIN_Custom` library.
- Use **net labels** and **buses** to reduce long or intersecting wires in the schematic.
- Design voltage dividers for two HC-SR04 ECHO signals that may reach approximately 5 V.
- Understand **PWR_FLAG**, *no-connect markers*, and the limitations of ERC results.

## 2. Original Schematic Overview

![ESP32-S3 schematic and supporting modules from KiCad](images/schematic-overview.png)

*Figure 1. A screenshot of the KiCad schematic provided by the project author. Labels indicate signal and power distribution within the design; they do not establish that the circuit has been physically tested.*

## 3. Components and Functional Blocks

| Ref | Schematic component | Function in the design |
|:--|:--|:--|
| **U1** | `BRIN_Custom:ESP32_S3_DevKit_Custom` | Main controller; provides GPIO connections for trigger, echo, HX711, and OLED signals |
| **U2** | `BRIN_Custom:HX711_Breakout` | Load-cell measurement interface using `DT/DOUT` and `SCK` |
| **J2, J3** | HC-SR04 1 & 2 (1×4 connectors) | Connections for two ultrasonic sensors: `+5V_MAIN`, `TRIG`, `ECHO_RAW`, `GND` |
| **J4–J7** | Four load-cell connection points (each 1×3) | Connect signals/wire pairs on the `BR_*` networks and `LC_E±`, `LC_A±` |
| **J8** | SSD1306 I²C OLED (1×4 connector) | `GND`, `+3V3`, `OLED.SCL`, `OLED.SDA` |
| **J1** | `EXT_5V_SENSOR` connector (1×2) | `+5V_MAIN` and `GND` connection; not a voltage regulator |
| **R1, R3** | 6.8 kΩ | Upper series resistors for ECHO1 / ECHO2 voltage dividers |
| **R2, R4** | 10 kΩ | Lower resistors connecting the ECHO1 / ECHO2 divider outputs to GND |

**Source note:** Component data and values were obtained from the `.kicad_sch` file, while connector arrangements were cross-checked against pads/nets in the `.kicad_pcb` file. Power symbols and PWR_FLAG are not physical PCB components.

## 4. Connection and GPIO Mapping

| Function | Net label | GPIO indicated on custom symbol U1 |
|:--|:--|:--|
| HC-SR04 1 trigger | `TRIG1` | `GPIO1` |
| HC-SR04 1 echo (after divider) | `ECHO1_3V3` | `GPIO2` |
| HC-SR04 2 trigger | `TRIG2` | `GPIO4` |
| HC-SR04 2 echo (after divider) | `ECHO2_3V3` | `GPIO5` |
| HX711 clock | `HX711_SCK` | `GPIO41` |
| HX711 data | `HX711_DOUT` | `GPIO42` |
| OLED clock | `OLED.SCL` | `GPIO40` |
| OLED data | `OLED.SDA` | `GPIO39` |

*This mapping follows net names and connections in the custom schematic symbol. Actual module pin numbers must still be checked against the specific datasheet and development board before assembly.*

### Sensor and Power Connections

- **HC-SR04 1 (J2):** pin 1 `+5V_MAIN`, pin 2 `TRIG1`, pin 3 `ECHO1_RAW`, pin 4 `GND`.
- **HC-SR04 2 (J3):** pin 1 `+5V_MAIN`, pin 2 `TRIG2`, pin 3 `ECHO2_RAW`, pin 4 `GND`.
- **OLED (J8):** pin 1 `GND`, pin 2 `+3V3`, pin 3 `OLED.SCL`, pin 4 `OLED.SDA`.
- **HX711 (U2):** `E+` → `LC_E_P`, `E−` → `LC_E_N`, `A+` → `LC_A_P`, `A−` → `LC_A_N`, `VCC` → `+3V3`, `GND` → `GND`, `DT/DOUT` → `HX711_DOUT`, `SCK` → `HX711_SCK`. `B+` and `B−` are unused in this design.

`+5V_MAIN` appears connected to the ESP32-S3 development board's `5V` pin, connector J1, and the HC-SR04 supply lines. **The direction of power supply, possible backfeeding into the USB/development board, and compatibility with module voltage levels and ratings must be verified before powering the hardware.** `PWR_FLAG` only helps ERC recognize a net as powered.

## 5. ECHO Voltage Dividers

![Voltage-divider location in the schematic](images/schematic-overview.png)

Two equivalent divider networks are present: `R1 (6.8 kΩ) + R2 (10 kΩ)` for ECHO1 and `R3 (6.8 kΩ) + R4 (10 kΩ)` for ECHO2. For an ideal ECHO high level of **5 V**, the estimated midpoint voltage is:

$$
V_{out}=V_{in}\frac{R_{lower}}{R_{upper}+R_{lower}}=5\,\mathrm{V}\times\frac{10}{6.8+10}\approx 2.98\,\mathrm{V}
$$

This is a **nominal calculation**, not a measured result. Suitability for ESP32-S3 inputs must account for resistor tolerances, actual sensor output levels, noise, input current, and the electrical characteristics of the GPIOs being used.

## 6. Net Labels and Buses

- `TRIG1` and `TRIG2` connect GPIO signals to their connectors without requiring long wires.
- The `TRIG[1..2]` bus groups the two trigger signals using *bus entries*.
- The OLED bus labeled `OLED{SDA SCL}` groups the `OLED.SDA` and `OLED.SCL` I²C signals.
- `BR_LEFT`, `BR_RIGHT`, `BR_TOP`, and `BR_BOTTOM` are used in the four groups of load-cell connections; **the physical sensor-combination behavior and Wheatstone-bridge arrangement have not been verified through testing**.

## 7. Custom Symbol & Footprint Development

The Advanced design uses **custom symbols** and **custom footprints** for the ESP32-S3 DevKit and HX711 breakout. **All four images are displayed directly** in this section, without a separate menu. Symbols represent logical pin functions in the schematic, while footprints represent physical shapes, pad locations, and pad numbers on the PCB.

### 7.1 ESP32-S3 DevKit — Custom Symbol

<p align="center">
  <img src="images/symbol-esp32.png" alt="Custom ESP32-S3 DevKit symbol in the KiCad Symbol Editor" width="560">
</p>

*Figure 2. Custom ESP32-S3 symbol showing GPIO names, power connections, and pin numbers on both sides.*

**Symbol design points:**
- Includes GPIO names, `3V3`, `5V`, `GND`, `EN/RST`, `TX`, and `RX`.
- Defines pin numbers and electrical pin types according to their modeled functions.
- Provides a logical mapping for sensor, HX711, and OLED connections in the schematic.

### 7.2 ESP32-S3 DevKit — Custom Footprint

<p align="center">
  <img src="../02-PCB-Design/images/footprint-esp32.png" alt="Custom ESP32-S3 DevKit carrier footprint in the KiCad Footprint Editor" width="390">
</p>

*Figure 3. Custom ESP32-S3 carrier footprint with two rows of through-hole pads and the `PIN 1` and `USB SIDE` orientation markings.*

**Footprint design points:**
- Two rows of through-hole pads follow the development board's carrier pin arrangement.
- `PIN 1` and `USB SIDE` markings help establish mounting orientation.
- Pad numbering and physical positions must be verified against the exact ESP32-S3 DevKit model before fabrication.

### 7.3 HX711 Breakout — Custom Symbol

<p align="center">
  <img src="images/symbol-hx711.png" alt="Custom HX711 breakout symbol in the KiCad Symbol Editor" width="560">
</p>

*Figure 4. Custom HX711 symbol showing `E+`, `E−`, `A+`, `A−`, `B+`, `B−`, `VCC`, `GND`, `DT/DOUT`, and `SCK`.*

**Symbol design points:**
- Separates load-cell wiring, power supply, and digital communication.
- Models `DT/DOUT` as a data signal and `SCK` as a clock signal.
- Helps verify the connectivity to the ESP32-S3 in the schematic.

### 7.4 HX711 Breakout — Custom Footprint

<p align="center">
  <img src="../02-PCB-Design/images/footprint-hx711.png" alt="Custom HX711 breakout carrier footprint in the KiCad Footprint Editor" width="420">
</p>

*Figure 5. Custom HX711 carrier footprint with ten through-hole pads and module terminal labels.*

**Footprint design points:**
- Pad positions follow the HX711 breakout terminals used in the design.
- Pad numbers and terminal names must agree with the custom symbol pin mapping.
- Physical module dimensions, pitch, and orientation must be verified before assembly.

### 7.5 Relationship Between Symbols and Footprints

| Module | Custom symbol | Custom footprint |
|:--|:--|:--|
| **ESP32-S3 DevKit** | Functional representation, GPIOs, pin types, and pin numbers | Two rows of pads, spacing, and mounting orientation |
| **HX711 breakout** | Load-cell terminals, power pins, and digital signals | Locations and numbers of pads on the carrier PCB |

**Important:** The screenshots document the custom symbol and footprint designs used in this project. The process would be documented more fully by adding the corresponding source libraries `.kicad_sym` and `.pretty/*.kicad_mod` (if available for publication). Dimensional compatibility with the physical modules has not been demonstrated through assembly testing.

**See also:** [Advanced 02 — PCB Design & Routing](../02-PCB-Design/README.md) for placement, routing, and DRC analysis.

## 8. Electrical Rules Checker (ERC)

![Electrical Rules Checker results](images/erc-results.png)

**Results visible in the screenshot:**

| Indicator | Value |
|:--|--:|
| `Violations` | **0** |
| Displayed errors | **0** |
| Displayed warnings | **0** |
| `Ignored Tests` | **4** |

**ERC status: Passed for the rules that were evaluated (0 violations).** Four *ignored tests* mean that some rules were not evaluated; they should be documented and reviewed in the ERC settings before claiming fully comprehensive checks. ERC does not measure actual voltages, test physical sensors, validate firmware compatibility, or establish hardware robustness.

## 9. Follow-up Work

- [ ] Confirm the ESP32-S3 board variant and the physical pin mapping of the custom symbol and footprint.
- [ ] Review the four ignored ERC rules and record the reason for each.
- [ ] Verify that the `+5V_MAIN` power design does not cause *backfeeding*.
- [ ] Verify load-cell wiring polarity and bridge connections.
- [ ] Test ECHO voltage levels and I²C, HX711, and HC-SR04 operation on physical hardware (if available).

## Ownership and Publication Notice

This repository is a personal learning and development portfolio created during my internship at BRIN, not an official institutional repository. Published documentation is limited to personal materials.

---

[← Back to Advanced](../README.en.md) · [Continue to Advanced PCB →](../02-PCB-Design/README.md)
