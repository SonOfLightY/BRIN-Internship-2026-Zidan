# Experiment 11 — LVGL Porting and Initialization

[Bahasa Indonesia](README.md) | [LVGL Learning Hub](../../README.en.md)

## Implementation

LVGL 9.3.0, TFT_eSPI 2.5.43, RGB565 partial draw buffer (320 x 20 x 2 = 12800 bytes), 65536-byte LVGL memory pool. Display flush and capacitive touch callbacks, I2C at 100 kHz. Local PlatformIO middleware excludes ARM Helium and Neon assembly for Xtensa; no library downgrade.

## Reproduction

Close the serial monitor, confirm board and port, then run:

```powershell
pio run
pio run -t upload
pio device monitor -p COM7 -b 115200
```

[platformio.ini](platformio.ini) | [main.cpp](src/main.cpp) | [lvgl_xtensa_fix.py](scripts/lvgl_xtensa_fix.py)

## Physical evidence

User-supplied photographs and screenshots; publication copies, not reconstructed screens.

### Clicks: 0 — initial interface + successful upload

![Clicks: 0 — initial interface + successful upload](images/01-clicks-0.jpg)

### Clicks: 1 — first event

![Clicks: 1 — first event](images/02-clicks-1.jpg)

### Clicks: 10 — ten events

![Clicks: 10 — ten events](images/03-clicks-10.jpg)

### Firmware write, hash verification and success

![Firmware write, hash verification and success](images/04-upload-success.png)

### LVGL initialization and events 1–10

![LVGL initialization and events 1–10](images/05-initialization-and-events.png)

### Idle status reports after click 10

![Idle status reports after click 10](images/06-idle-stability.png)

## Results and limitations

Historical build: RAM 103924 B, Flash 609925 B; historical runtime 11 clicks, 8761 successful reads, zero failures/invalid coordinates. Retest: 10 clicks, 7812 successful reads, zero failures/invalid coordinates, stable reported heap 253136 B. After the last click, 26 reports span 25 nominal five-second intervals (125 s), with unchanged flush and pixel counters. This is limited observation, not proof of absence of a memory leak. Chip ID 0xB7 is consistent with the CST820 candidate. Retest build RAM/Flash lines were not captured.

[TN33 Engineering Evidence](../../docs/evidence/TN33/README.md) | [Image provenance](../../docs/TN33_IMAGE_PROVENANCE.tsv)
