# Experiment 14 — LVGL Data Visualization

[Indonesia](README.md) | [English](README.en.md) | [Project index](../../README.en.md)

Arc, 60-point rolling chart, 1000 ms timer and PAUSE/RESUME/RESET. Retest photographs show full chart, paused state, reset while paused and refilled chart. Historical logs provide timing statistics; retest contains checkpoints only.

All signal values and modem states are simulated, not measured cellular telemetry. Historical captures and retest evidence are separate.

## Source and evidence

- [`platformio.ini`](platformio.ini)
- [`main.cpp`](src/main.cpp)
- [`lvgl_xtensa_fix.py`](scripts/lvgl_xtensa_fix.py)
- [TN34 engineering evidence](../../docs/evidence/TN34/README.md)
- [Image provenance](../../docs/TN34_IMAGE_PROVENANCE.tsv)

## Validation gallery

### Incremental build, size check

![Incremental build, size check](images/01-incremental-build.png)

### Upload and four hash verifications

![Upload and four hash verifications](images/02-upload.png)

### Running, 65 samples, history 60/60

![Running, 65 samples, history 60/60](images/03-running-history-60.jpg)

### Pause at sample 74

![Pause at sample 74](images/04-paused-74.jpg)

### Pause at sample 65 after earlier reset

![Pause at sample 65 after earlier reset](images/05-paused-after-earlier-reset.jpg)

### Reset event 2, paused, history empty

![Reset event 2, paused, history empty](images/06-reset-while-paused.jpg)

### Running, 15 samples, after repeated reset/resume

![Running, 15 samples, after repeated reset/resume](images/07-running-after-reset.jpg)
