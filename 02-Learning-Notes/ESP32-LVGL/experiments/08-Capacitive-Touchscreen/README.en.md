# Experiment 08 — Capacitive Touchscreen

[Indonesia](README.md) | [LVGL Learning Hub](../../README.en.md)

## Implementation

I2C scanner SDA 33, SCL 32, 100 kHz, 5 s interval. No graphical UI.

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

### Hardware + I2C scans 5–7

![Hardware + I2C scans 5–7](images/01-hardware-i2c-scan.jpg)

### Initialization and scans 1–3

![Initialization and scans 1–3](images/02-i2c-initialization.png)

### Scans 4–7

![Scans 4–7](images/03-i2c-scans-4-7.png)

## Results and limitations

14 historical and 7 retest scans detected 0x15, one device, zero bus errors. CST8xx candidate, not silicon identification.

[TN32 Engineering Evidence](../../docs/evidence/TN32/README.md) | [Image provenance](../../docs/TN32_IMAGE_PROVENANCE.tsv)
