# Experiment 10 — Touch Mapping and Interactive HMI

[Indonesia](README.md) | [LVGL Learning Hub](../../README.en.md)

## Implementation

Mapping `m`, button `b`, clear `c`; 20 ms polling; X = Raw Y, Y = 239 − Raw X. Press ON, OFF, outside.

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

### Mapping mode — L-shaped trail

![Mapping mode — L-shaped trail](images/01-touch-mapping.jpg)

### ON button and simulated ON state

![ON button and simulated ON state](images/02-button-on.jpg)

### OFF button and simulated OFF state

![OFF button and simulated OFF state](images/03-button-off.jpg)

### Outside button area; state remains OFF

![Outside button area; state remains OFF](images/04-outside-button.jpg)

### Serial monitor: ON / OFF / outside

![Serial monitor: ON / OFF / outside](images/05-button-serial-log.png)

## Results and limitations

7 historical presses and 3 retest presses match mapping; two button events in retest. 4,994 successful reads, zero failed and invalid. Qualitative L trail; simulated modem power only.

[TN32 Engineering Evidence](../../docs/evidence/TN32/README.md) | [Image provenance](../../docs/TN32_IMAGE_PROVENANCE.tsv)
