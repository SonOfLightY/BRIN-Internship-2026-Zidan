# SIM800L Gateway Carrier Board V0.2

**🌐 Pilih Bahasa / Choose Language**

[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Category:** IoT Hardware Design / Communication Gateway  
**Development date:** 24 November 2026  
**Software:** KiCad (source files use the KiCad 10.0 format)  
**Status:** Digital design prototype — ERC/DRC results documented; hardware validation pending.

## Project overview

This project is a **carrier board design for the SIM800L EVB module**, providing power input, an external-switch connector, a power LED, an external ESP microcontroller interface, and measurement test points. The microcontroller is not mounted on the PCB. The ESP8266 WeMos D1 Mini is a candidate for initial testing, while ESP32-S3 integration is planned for later development.

The board is intended for experiments and debugging. It is **not the final Fixed Station PCB**, and fabrication, assembly, power testing, AT commands, and physical GSM/GPRS or MQTT communication have not been demonstrated.

## Schematic

![SIM800L Gateway Carrier Board V0.2 schematic](Images/schematic.png)

*Figure 1. V0.2 prototype schematic.*

The design includes:

- **J1 (POWER_IN):** two-pin external supply terminal (`VIN`, `GND`).
- **J4 (EXT_SWITCH):** two-pin connector for an external SPST switch, connecting `VIN` to `V_MODEM_SW` when ON. The switch is not mounted on the board.
- **J3 (SIM800L_EVB):** seven-pin modem interface following the schematic net assignments.
- **J2 (EXTERNAL_ESP):** four-pin header carrying `ESP_TX`, `ESP_RX`, `GND`, and `ESP_3V3`.
- **R1 (1 kΩ) and D1:** supply-present LED driven from `V_MODEM_SW`, not a communication-status indicator.
- **C1 (100 nF):** capacitor between `V_MODEM_SW` and `GND`.
- **TP1–TP5:** test points for modem supply, ground, UART TX, UART RX, and modem reset.

### Connector mapping

| Connector | Pin | Schematic net |
|---|---:|---|
| J1 | 1 / 2 | `VIN` / `GND` |
| J4 | 1 / 2 | `V_MODEM_SW` / `VIN` |
| J2 | 1 / 2 / 3 / 4 | `ESP_TX` / `ESP_RX` / `GND` / `ESP_3V3` |
| J3 | 1 / 2 / 3 / 4 / 5 / 6 / 7 | `V_MODEM_SW` / `GND` / `ESP_3V3` / `ESP_TX` / `ESP_RX` / `GND` / `MODEM_RST` |

**Important:** These net names describe the prototype schematic; they are **not verification of the physical SIM800L EVB pinout**. The `VDD` function, connector orientation, modem supply voltage, UART logic levels, and signal directions must be checked against the actual module before powering the hardware. The ESP and modem may have separate power sources; possible *backfeeding* while modem power is OFF requires evaluation.

## PCB layout

![SIM800L Gateway Carrier Board PCB layout](Images/pcb-layout.webp)

*Figure 2. PCB routing and ground copper plane.*

The supplied `KiCad/SIM800L_Modem_Carrier_Board.kicad_pcb` file contains:

| Parameter | Design data |
|---|---|
| Footprints | 12 |
| Copper layers | 2 (`F.Cu`, `B.Cu`) |
| Track segments | 44 |
| Vias | 0 |
| Copper zone | 1 `GND` zone on `B.Cu` (`GND_PLANE`) |
| Board outline from `Edge.Cuts` | 59.5 × 43.5 mm |
| Main power track | 1.00 mm (documented configuration) |
| UART and test-point tracks | 0.25 mm (documented configuration) |

Dimensions describe the digital board outline, not a manufactured board. Power trace capacity for modem load peaks and mechanical fit have not been verified on physical hardware.

## 3D views

![SIM800L PCB 3D front view](Images/pcb-3d-front.webp)

*Figure 3. Front 3D preview.*

![SIM800L PCB 3D back view](Images/pcb-3d-back.webp)

*Figure 4. Back 3D preview.*

These are KiCad renderings, **not photographs of an assembled PCB**.

## Design checks

![SIM800L schematic ERC result](Images/erc-results.webp)

*Figure 5. Documented ERC result: 0 violations and 4 ignored tests.*

The separate Technical Notes V1.0 record the following **V0.2 DRC results: 0 errors, 0 warnings, 0 unconnected items, 0 schematic-parity issues, and 5 ignored tests**. A DRC screenshot was not included among the supplied images. ERC/DRC were **not rerun** while preparing this GitHub package. Ignored checks should be reviewed before fabrication. Passing ERC/DRC does not demonstrate pinout compatibility or hardware functionality.

## Project files

```text
SIM800L-Gateway-Carrier-Board/
├── README.md
├── README.en.md
├── .gitignore
├── KiCad/
│   ├── SIM800L_Modem_Carrier_Board.kicad_pro
│   ├── SIM800L_Modem_Carrier_Board.kicad_sch
│   └── SIM800L_Modem_Carrier_Board.kicad_pcb
└── Images/
    ├── schematic.png
    ├── erc-results.webp
    ├── pcb-layout.webp
    ├── pcb-3d-front.webp
    └── pcb-3d-back.webp
```

The three KiCad files are **copies of the supplied source files**, with consistent base filenames so they can be opened together as one project. Their contents were not edited. Use a KiCad release compatible with these file formats. Local preferences (`.kicad_prl`), caches, automatic backups, Gerbers, and drill files are intentionally excluded.

**Technical Notes V1.0** exist as a separate Google Doc, but are not included in the public-facing package pending a content and sharing-permission review.

## Next steps

Before fabrication or physical tests, verify the SIM800L EVB pinout and mechanical dimensions, supply voltage and peak current demands, VDD/UART logic levels, external switch rating, possible backfeeding, and ignored DRC checks. Then finalize the layout, generate Gerber/drill outputs, and perform staged electrical validation.

### Ownership and Publication Notice

This repository is a personal learning and development portfolio created during my internship at BRIN, not an official institutional repository. Published documentation is limited to personal materials.
