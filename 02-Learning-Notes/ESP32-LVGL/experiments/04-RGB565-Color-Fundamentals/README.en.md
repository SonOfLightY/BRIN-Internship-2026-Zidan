# Experiment 04 — RGB565 Color Fundamentals

[Bahasa Indonesia](README.md) | [LVGL Learning Hub](../../README.en.md)

## Objective and implementation

RGB888 to RGB565 conversion; six swatches, four gradients, 6 s page interval.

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

### Color Palette

![Color Palette](images/01-color-palette.jpg)

### Gradient Test

![Gradient Test](images/02-gradient-test.jpg)

## Results and limitations

Photos show palette and gradients; complete historical conversion log unavailable. No color accuracy measurement.

No LVGL, touchscreen or real modem/UART integration in this experiment.

[Image provenance](../../docs/TN31_IMAGE_PROVENANCE.tsv)
