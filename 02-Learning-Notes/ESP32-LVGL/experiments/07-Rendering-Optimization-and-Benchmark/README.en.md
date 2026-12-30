# Experiment 07 — Rendering Optimization and Benchmark

[Bahasa Indonesia](README.md) | [LVGL Learning Hub](../../README.en.md)

## Objective and implementation

100 samples per method, four excluded warm-ups, identical synthetic workload.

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

### ONLINE — offset 37 s

![ONLINE — offset 37 s](images/01-dashboard-online.png)

### OFFLINE — offset 29 s

![OFFLINE — offset 29 s](images/02-dashboard-offline.png)

### Benchmark & stability start — 30 s

![Benchmark & stability start — 30 s](images/03-benchmark-comparison.png)

### Board & terminal — 30 s

![Board & terminal — 30 s](images/04-dashboard-context.png)

## Results and limitations

Historical: FULL 141.503 ms; PARTIAL 25.794 ms; DIRTY 7.405 ms (19.11×). 14 stability reports through 140 s; video shows stability start only.

No LVGL, touchscreen or real modem/UART integration in this experiment.

[Image provenance](../../docs/TN31_IMAGE_PROVENANCE.tsv)
