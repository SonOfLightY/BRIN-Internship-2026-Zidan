# Hardware specifications — V0.3

This document describes the **schematic and PCB design baseline**, not a validated assembled device. Component naming and net descriptions are based on the supplied KiCad design and screenshots.

## Functional blocks

| Block | Elements and intended role |
|---|---|
| 01 — Power input & protection | J1 supply input, F1 `T4A` fuse, Q1 `IRF7410` protection stage, R1 10 kΩ, SW1 main power switch |
| 02 — ESP32-S3 supply | JP1 removable 5 V power link, C1 47 µF/16 V, C2 100 nF |
| 03 — Main controller | U1 `ESP32_S3_DevKit_Custom` design symbol; DevKitC-1 carrier footprint |
| 04 — Modem power management | Q2 `IRF7410`, Q3 `2N3904`, R2–R4, switched modem net `V_MODEM_SW`, C3 3300 µF/10 V, C4/C5 decoupling, R5/R6 ADC divider |
| 05 — Cellular communications | J2 SIM800L EVB V2.2 carrier, JP2 TX link, JP3 RX link, TP1 modem reset |
| 06 — OLED & user interface | J3 SSD1306 I²C, SW2 OLED page switch |
| 07 — Status LEDs | D1 power; D2 network; D3 data; D4 error; R7–R10 |
| 08 — Expansion & diagnostics | J4 external UART header, TP2–TP9 supply, ground, and control monitors |

## Architecture and pin allocation

| ESP32-S3 GPIO | Signal |
|---|---|
| GPIO4 | MODEM_PWR_EN |
| GPIO5 | MODEM_VSENSE |
| GPIO8 | OLED_SDA |
| GPIO9 | OLED_SCL |
| GPIO10 | OLED_BTN |
| GPIO11 | LED_NET |
| GPIO12 | LED_DATA |
| GPIO13 | LED_ERR |
| GPIO15 | EXT_UART_TX |
| GPIO16 | EXT_UART_RX |
| GPIO17 | MODEM_UART_TX |
| GPIO18 | MODEM_UART_RX |

All directions/pin IDs are as labeled on the schematic. Confirm EVB V2.2 TXD/RXD mapping and voltage levels before connecting a modem.

## Diagnostic test points

| Ref. | Design net / function |
|---|---|
| TP1 | MODEM_RST |
| TP2 | GND |
| TP3 | VIN_5V |
| TP4 | V_SYS_5V |
| TP5 | V_ESP_5V |
| TP6 | ESP_3V3 |
| TP7 | V_MODEM_SW |
| TP8 | MODEM_GATE |
| TP9 | MODEM_VSENSE |

## Board data from the submitted PCB source

- Outline: 120 mm × 90 mm, rectangular `Edge.Cuts`.
- 2 copper layers, `F.Cu` / `B.Cu`, with FR4 core and 1.6 mm board thickness in the KiCad stackup.
- Configured copper thickness: 0.035 mm per copper layer.
- 46 footprint instances; 187 track segments; 15 vias.
- 7 zone definitions: `GND_TOP`, `GND_BOTTOM`, `Q1_SOURCE_POWER`, `Q1_DRAIN_POWER`, `Q2_SOURCE_POWER`, `Q2_DRAIN_POWER`, `ESP32_ANTENNA_KEEPOUT`.
- Four main mounting holes; SIM800L and OLED carriers also incorporate module-related mechanical holes.
- Four custom KiCad footprints; two reconstructed custom symbols.

Values are obtained from the design files and are not independently validated by the KiCad rule checker. Do not infer physical part suitability, antenna clearance or fabricability from the count alone.

## Custom library dependencies

- `BRIN_Custom.pretty`: `ESP32_S3_DevKitC_1_Carrier`, `SIM800L_EVB_V2_2_Carrier`, `OLED_SSD1306_096_Carrier`, `SW_Toggle_SPDT_THT`.
- `BRIN_Custom.kicad_sym`: `ESP32_S3_DevKit_Custom`, `IRF7410`. These entries were extracted from the schematic embedded `lib_symbols` section; library reopening in KiCad is still pending.
- `fp-lib-table` and `sym-lib-table`: project-local `${KIPRJMOD}/libraries/...` references.
- 3D models shown in the PCB file currently use `${KICAD10_3DMODEL_DIR}` (KiCad built-in paths). There is no verified complete assembled 3D model for the removable ESP32-S3 and SIM800L boards.

See [design review](design-review.md) for checks that must precede fabrication.
