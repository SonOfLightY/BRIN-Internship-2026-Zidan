# Design review — ESP32-S3 Cellular Communication Gateway V0.3

**Review state:** open. **Baseline:** supplied KiCad 10 design, prior to manufacturing. This document lists issues for mentor review; it is not a record of completed hardware validation or a request to alter the layout automatically.

## Confirmed documentation state

The schematic, layout, copper pours, antenna keepout, silkscreen, and test-point footprints exist in the supplied digital design. This repository copy retains the supplied `.kicad_pro`, `.kicad_sch` and `.kicad_pcb` contents. Four custom footprint sources are included. Two custom symbol sources are **reconstructed from embedded schematic definitions**, and must be tested by opening the copy in KiCad.

The prior inspection reported zero errors/warnings/unconnected/parity violations; however, later silkscreen edits and via repositioning were made. **The final ERC and DRC results have not been re-established here**.

## Outstanding technical questions

1. **SIM800L EVB V2.2 physical interface.** Confirm VCC, GND, reset and serial pin functions using the *actual* module revision. Do not rely on symbol labels alone.
2. **UART orientation.** Confirm schematic labels `MODEM_UART_TX`/`MODEM_UART_RX` and jumpers JP2/JP3 agree with physical TXD/RXD pins; test logic levels and avoid back-powering the modem through GPIO while unpowered.
3. **Modem power.** Verify this EVB's permitted 5 V input path, regulator presence, startup current and transient demand before connecting the 5 V/4 A candidate supply.
4. **MOSFET stages.** Check IRF7410 part identity, actual gate/source/drain pin mapping, reverse-polarity topology, switching threshold and gate drive over expected current and supply conditions.
5. **Capacitor inrush.** Review the 3300 µF modem bulk capacitor charging current, fuse I²t and switch/MOSFET ratings, including repeated power cycling.
6. **Input and mechanical ratings.** Confirm fuse holder, T4A fuse type, terminal block, power switch and jumpers are appropriate for operating current and solder footprint dimensions.
7. **Dual power via USB.** Review ESP32-S3 DevKitC-1 USB supply interaction with external 5 V via JP1; check risk of reverse current into USB or board regulators.
8. **Custom carrier fit.** Compare every connector pitch, board-to-board spacing, mounting hole position, screw head and keepout against physical modules. The SIM800L footprint uses both front/back courtyard elements; review layer allocation.
9. **RF clearance.** Verify antenna location/clearance and actual `ESP32_ANTENNA_KEEPOUT` applicability to the DevKitC-1 antenna orientation and chosen enclosure.
10. **Copper and ground return.** Review currents and track/zone widths, Q1/Q2 power fills, GND_TOP/GND_BOTTOM continuity, 15 vias and return paths near RF and switching devices.
11. **ERC and DRC signoff.** Re-run checks using KiCad 10 against this archived copy after identifying any footprint/library errors; document any intentionally ignored tests.
12. **System-level testing plan.** Only after design review, define staged bench power-up, current limiting, modem startup and UART checks; dummy telemetry success in another setup does not validate this PCB.

## Decision log

| Decision | Current status |
|---|---|
| Electrical design approved | Not yet demonstrated |
| Footprint and mechanical fit approved | Not yet demonstrated |
| Final ERC/DRC signed off | Pending re-run after latest edits |
| Gerber and drill release | Deferred |
| PCB fabricated or assembled | Not done / not documented |
| Hardware functional test | Not done / not documented |

Designer and reviewers should record approval and dated evidence separately. No electrical or PCB geometry edits were introduced to create this documentation baseline.
