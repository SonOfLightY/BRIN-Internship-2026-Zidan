# Experiment 09 — Touch Controller and Raw Coordinates

[Indonesia](README.md) | [LVGL Learning Hub](../../README.en.md)

## Implementation

Identification registers A7/A9/AA and five-byte register 02 read, 50 ms polling. Touch five targets (TL, TR, CENTER, BL, BR).

## Reproduction

Verify target and serial port; close monitor before uploading. Back up firmware if needed.

```powershell
pio run
pio run -t upload
pio device monitor -p COM7 -b 115200
```

[platformio.ini](platformio.ini) | [main.cpp](src/main.cpp)

## Physical evidence

User-supplied photos/screenshots; publication copies, not reconstructed screens.

### Top-left target

![Top-left target](images/01-top-left.jpg)

### Top-right target

![Top-right target](images/02-top-right.jpg)

### Center target

![Center target](images/03-center.jpg)

### Bottom-left target

![Bottom-left target](images/04-bottom-left.jpg)

### Bottom-right target

![Bottom-right target](images/05-bottom-right.jpg)

## Results and limitations

18 historical samples; 28 retest samples (5 preliminary), final status 2,363 successful reads and 0 failed. B7 suggests CST820; no precision calibration.

[TN32 Engineering Evidence](../../docs/evidence/TN32/README.md) | [Image provenance](../../docs/TN32_IMAGE_PROVENANCE.tsv)
