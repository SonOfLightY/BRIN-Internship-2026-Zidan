# Experiment 06 — Text Rendering and Typography

[Bahasa Indonesia](README.md) | [LVGL Learning Hub](../../README.en.md)

## Objective and implementation

Font 1/2, alignment, auto-fit and 96 px padding; four test combinations every 2 s.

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

### ONLINE 100%

![ONLINE 100%](images/01-online-100.jpg)

### CONNECTING 9%

![CONNECTING 9%](images/02-connecting-9.jpg)

### DISCONNECTED 0%

![DISCONNECTED 0%](images/03-disconnected-0.jpg)

### ONLINE 75%

![ONLINE 75%](images/04-online-75.jpg)

## Results and limitations

35 samples, 70/70 Fit: PASS, mean 19.357 ms. Negative fallback not tested.

No LVGL, touchscreen or real modem/UART integration in this experiment.

[Image provenance](../../docs/TN31_IMAGE_PROVENANCE.tsv)
