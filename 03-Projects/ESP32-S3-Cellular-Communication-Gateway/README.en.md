# ESP32-S3 Cellular Communication Gateway

**Language:** [Bahasa Indonesia](README.md) | **English**

**Hardware revision:** V0.3  
**Status:** Pre-fabrication prototype; ready for design review, **not released for manufacturing**  
**Design environment:** KiCad 10  
**Repository:** published as part of a public personal internship portfolio; this is an experimental hardware prototype, not an official BRIN product.

![ESP32-S3 Cellular Communication Gateway V0.3 PCB front 3D preview](docs/images/pcb-3d-front.webp)

## Overview

This two-layer carrier PCB is an experimental gateway platform for studying ESP32-S3 control, SIM800L EVB V2.2 cellular communications, switched power, diagnostic access, and a small OLED interface. It is intended for design review, debugging, and subsequent laboratory development. The PCB design has not been fabricated or physically validated.

The versioned KiCad files in [`hardware/`](hardware/) are a **copy of the supplied design**. They have not been re-routed, re-annotated, or electrically modified. Library paths were made project-relative in the *copy* to support portability.

## Design objectives

- Host removable ESP32-S3 DevKitC-1, SIM800L EVB V2.2 and 0.96-inch SSD1306 I²C OLED modules.
- Provide a 5 V input path with fuse, reverse-polarity stage and master switch.
- Allow GPIO-controlled modem power switching and monitored modem supply voltage.
- Expose UART connections through removable jumpers, an auxiliary UART header and test points.
- Present power, network, data and error indicators, with an OLED page button.

## Hardware architecture

```mermaid
flowchart LR
  P[External 5 V supply candidate] --> F[Fuse and polarity protection]
  F --> SW[Main power switch]
  SW --> ESP[ESP32-S3 DevKitC-1 via JP1]
  SW --> MOS[Switched modem power Q2]
  MOS --> SIM[SIM800L EVB V2.2]
  ESP <-->|UART via JP2 / JP3| SIM
  ESP --> OLED[SSD1306 OLED via I²C]
  ESP --> LED[Network / data / error LEDs]
  ESP --> DIAG[External UART and test points]
```

The diagram represents the intended schematic connectivity, **not verified operating behavior**. The power-input LED is supplied separately from the GPIO-controlled indicators.

## Schematic overview and circuit blocks

The images below are screenshots of the **KiCad V0.3 schematic**, not photographs of assembled hardware or proof of electrical validation. Select an image to inspect it at full resolution.

### Complete schematic

![Complete ESP32-S3 Cellular Communication Gateway V0.3 schematic overview](docs/images/schematic-overview.png)

### Detailed schematic views

| Power input and protection | ESP32-S3 power supply |
|---|---|
| [![Power input and protection schematic](docs/images/schematic-power-input-protection.png)](docs/images/schematic-power-input-protection.png) | [![ESP32-S3 power supply schematic](docs/images/schematic-esp32-power-supply.png)](docs/images/schematic-esp32-power-supply.png) |

| ESP32-S3 controller and GPIO | SIM800L modem power management |
|---|---|
| [![ESP32-S3 controller schematic](docs/images/schematic-esp32-controller.png)](docs/images/schematic-esp32-controller.png) | [![SIM800L modem power management schematic](docs/images/schematic-modem-power-management.png)](docs/images/schematic-modem-power-management.png) |

| SIM800L cellular interface and UART | OLED interface and page button |
|---|---|
| [![SIM800L cellular UART schematic](docs/images/schematic-cellular-interface.png)](docs/images/schematic-cellular-interface.png) | [![OLED user interface schematic](docs/images/schematic-oled-user-interface.png)](docs/images/schematic-oled-user-interface.png) |

| Status LED indicators | External UART and diagnostic test points |
|---|---|
| [![Status LED schematic](docs/images/schematic-status-leds.png)](docs/images/schematic-status-leds.png) | [![Expansion and diagnostic schematic](docs/images/schematic-expansion-diagnostics.png)](docs/images/schematic-expansion-diagnostics.png) |

All nine source screenshots are also listed in the [image inventory](docs/image-inventory.md). The editable design is available in [`hardware/`](hardware/). **Final ERC/DRC and custom-library verification remain pending.**

## Main features and electrical specification

| Item | Design baseline |
|---|---|
| Controller | ESP32-S3 DevKitC-1 carrier, removable |
| Cellular module | SIM800L EVB V2.2 carrier, removable |
| Input | External **5 V / 4 A candidate**; not qualified hardware |
| Input protection | F1 fuse, Q1 MOSFET polarity-protection stage, SW1 main switch |
| Modem switching | Q2 MOSFET with Q3 (2N3904) gate-drive stage |
| Modem capacitance | C3 3300 µF / 10 V plus 100 nF decoupling |
| ESP supply decoupling | C1 47 µF / 16 V and C2 100 nF |
| Voltage sensing | R5 20 kΩ / R6 10 kΩ divider; GPIO5 ADC input |
| Display and UI | SSD1306 0.96-inch I²C OLED, page pushbutton, four LEDs |
| Expansion | External UART (J4), modem UART isolation jumpers (JP2/JP3) |
| Diagnostic access | TP1–TP9 |
| Board outline | 120 mm × 90 mm |
| PCB | 2-layer FR4; 1.6 mm nominal core/board thickness, 35 µm Cu per layer in KiCad stackup |
| Mechanical features | Four main M3 mounting holes; component-specific mounting holes |

Values and descriptions above are **as-designed**, not procurement or power-on approvals. See [hardware specifications](docs/hardware-specifications.md) and [design-review issues](docs/design-review.md).

## GPIO mapping

| ESP32-S3 GPIO | Signal / intended role |
|---|---|
| 4 | `MODEM_PWR_EN` — modem supply control |
| 5 | `MODEM_VSENSE` — modem supply voltage divider |
| 8 | `OLED_SDA` |
| 9 | `OLED_SCL` |
| 10 | `OLED_BTN` |
| 11 | `LED_NET` |
| 12 | `LED_DATA` |
| 13 | `LED_ERR` |
| 15 | `EXT_UART_TX` |
| 16 | `EXT_UART_RX` |
| 17 | `MODEM_UART_TX` (JP2) |
| 18 | `MODEM_UART_RX` (JP3) |

**UART direction and electrical-level compatibility require verification against the actual SIM800L EVB V2.2 module.** These net labels are not proof of the EVB connector pinout.

## PCB layout and previews

![PCB layout with traces, zones and silkscreen](docs/images/pcb-layout.webp)

| PCB front | PCB back |
|---|---|
| ![Front preview](docs/images/pcb-3d-front.webp) | ![Back preview](docs/images/pcb-3d-back.webp) |

The layout file currently contains 46 footprints, 187 routing segments, 15 vias, four power MOSFET copper zones, two ground zones and an antenna keepout zone. These are source-file structural counts; **final ERC/DRC was not re-run for this archive**. The 3D renders are KiCad representations, not assembly photographs, and do not establish mechanical fit.

For the schematic overview and individual circuit blocks, see [image inventory](docs/image-inventory.md).

## Repository structure

```text
ESP32-S3-Cellular-Communication-Gateway/
├── hardware/
│   ├── ESP32-S3-Cellular-Communication-Gateway.kicad_pro
│   ├── ESP32-S3-Cellular-Communication-Gateway.kicad_sch
│   ├── ESP32-S3-Cellular-Communication-Gateway.kicad_pcb
│   ├── fp-lib-table
│   ├── sym-lib-table
│   └── libraries/
│       ├── BRIN_Custom.kicad_sym
│       └── BRIN_Custom.pretty/       # four project-specific footprints
├── docs/
│   ├── images/
│   ├── image-inventory.md
│   ├── hardware-specifications.md
│   ├── design-review.md
│   ├── validation-checklist.md
│   └── source-integrity.md
├── CHANGELOG.md
├── README.md
├── README.en.md
└── .gitignore
```

## Opening the KiCad project

1. Extract the repository without moving individual project files out of the `hardware/` directory.
2. In **KiCad 10**, open `hardware/ESP32-S3-Cellular-Communication-Gateway.kicad_pro`.
3. Confirm that the **Footprint Libraries** and **Symbol Libraries** show `BRIN_Custom`, with their paths resolved relative to `${KIPRJMOD}`.
4. Open the schematic and PCB. Check custom symbol and footprint resolution, associated models, and the ERC/DRC messages. Do **not** automatically update from libraries or refill zones until the copy has been reviewed.
5. Compare design details with the supplied screenshots and verify actual pin orientation and mechanical dimensions against the physical modules.

KiCad standard libraries and 3D assets must be installed locally. The custom symbol library was **reconstructed from embedded schematic symbols**, not recovered from an original library file. KiCad GUI/CLI open, ERC and DRC have not been run on this packaged copy; a local verification step remains essential.

## Current development status

Completed **as design work**: schematic capture; custom carriers; component placement; power and signal routing; ground pours and stitching; antenna keepout; functional silkscreen and revision identification.

**Outstanding:** final symbol/footprint portability check, full ERC/DRC after the latest changes, component and power budget review, mechanical fit, modem UART pinout/voltage review, power-on testing and any fabrication release. Prior DRC results cannot be treated as final signoff following later layout edits.

Read the [design-review questions](docs/design-review.md) and [pre-fabrication validation checklist](docs/validation-checklist.md) before ordering boards.

## Designer

Designed by **Zidan Fadil Yahya**, 2026. Personal internship learning and engineering documentation; not an official BRIN release. No additional license or fabrication permission is implied by repository access.
