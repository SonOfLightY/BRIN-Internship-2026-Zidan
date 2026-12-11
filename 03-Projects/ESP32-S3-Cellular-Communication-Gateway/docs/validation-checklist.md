# Pre-fabrication validation checklist — V0.3

These are **open review items**, not completed tests. Tick and attach evidence only after performing each check on the repository copy or intended physical hardware.

## Source portability and documentation

- [ ] Open `hardware/ESP32-S3-Cellular-Communication-Gateway.kicad_pro` using KiCad 10.
- [ ] Confirm all four `BRIN_Custom` footprint sources resolve via `fp-lib-table`.
- [ ] Confirm both reconstructed custom symbols resolve via `sym-lib-table`.
- [ ] Compare schematic, PCB and screenshot versions; confirm no unexpected symbol/footprint updates.
- [ ] Inspect built-in 3D model references and module placement envelopes.

## Schematic and electrical checks

- [ ] Run and archive final ERC; account for all exceptions/ignored tests.
- [ ] Confirm ESP32-S3 DevKitC-1 physical header pin mapping, boot/strap pin use and supply paths.
- [ ] Verify SIM800L EVB V2.2 connector numbering, VDD/VCC, UART TX/RX, and reset pin.
- [ ] Verify level-shifting/isolation needs, particularly with modem power off.
- [ ] Review 5 V input protection, MOSFET symbols/footprints, gate drive, fuse and rated current.
- [ ] Validate 3300 µF capacitor inrush, ripple and transient load sizing.
- [ ] Check USB versus external 5 V interaction with JP1.
- [ ] Validate voltage divider and ESP ADC input range/calibration plan.

## PCB, mechanical and fabrication checks

- [ ] Re-run DRC after latest via and silkscreen changes; archive exact outputs and ignored items.
- [ ] Re-check 120 × 90 mm outline, drills, tolerances and four main M3 mounting holes.
- [ ] Verify custom SIM800L/OLED/ESP32-S3 physical footprint dimensions against components.
- [ ] Inspect front/back courtyard placement, silkscreen clearance and actual connector orientation.
- [ ] Verify antenna orientation and keepout on both copper layers.
- [ ] Inspect high-current routing and MOSFET copper fills, return paths and ground stitching.
- [ ] Verify component polarity/orientation, solder mask, pad sizes and solderability.
- [ ] Obtain mentor design review before producing or ordering manufacturing files.

## After board fabrication (not performed in this baseline)

- [ ] Perform visual inspection and unpowered continuity/short tests.
- [ ] Apply a current-limited supply and validate 5 V rails and reverse-polarity protection.
- [ ] Test JP1 enable/disconnect, MOSFET-controlled modem power cycle and capacitor startup.
- [ ] Verify UART, GPIO outputs, OLED, indicators and test points.
- [ ] Validate cellular telemetry only after hardware electrical checks pass.

**Interpretation:** no checklist item should be marked complete based solely on PCB screenshots or a previous modem test using different hardware.
