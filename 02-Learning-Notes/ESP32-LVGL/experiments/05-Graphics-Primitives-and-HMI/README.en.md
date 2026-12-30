# Experiment 05 — Graphics Primitives and HMI

[Bahasa Indonesia](README.md) | [LVGL Learning Hub](../../README.en.md)

## Objective and implementation

SIM800L dashboard using three simulated scenarios. State every 8 s, data every 1 s.

## Reproduction

From this experiment directory, verify target board and serial port before any upload. Preserve active firmware and close monitor before upload.

```powershell
pio run
# Upload only after backup and target verification
pio run -t upload
pio device monitor --port COM7 --baud 115200
```

[platformio.ini](platformio.ini) | [main.cpp](src/main.cpp)

## Physical evidence

Photos supplied 30 December 2026; original photos preserved separately. Crops do not constitute a new quantitative measurement.

### ONLINE

![ONLINE](images/01-online.jpg)

### CONNECTING

![CONNECTING](images/02-connecting.jpg)

### OFFLINE

![OFFLINE](images/03-offline.jpg)

## Results and limitations

79 historical updates; mean 25.917 ms; initial full render 141.63 ms. ONLINE is a simulated state.

No LVGL, touchscreen or real modem/UART integration in this experiment.

[Image provenance](../../docs/TN31_IMAGE_PROVENANCE.tsv)
