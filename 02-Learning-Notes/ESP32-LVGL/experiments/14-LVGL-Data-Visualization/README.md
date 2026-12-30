# Experiment 14 — LVGL Data Visualization

[Indonesia](README.md) | [English](README.en.md) | [Project index](../../README.md)

Arc, rolling chart 60 titik, timer 1000 ms dan PAUSE/RESUME/RESET. Foto retest menunjukkan chart penuh, paused, reset saat paused dan chart kembali terisi. Log historis digunakan untuk statistik timing; retest hanya checkpoint.

Seluruh nilai signal dan status modem adalah simulasi, bukan telemetry seluler aktual. Log historis dan evidence retest dipisahkan.

## Source dan evidence

- [`platformio.ini`](platformio.ini)
- [`main.cpp`](src/main.cpp)
- [`lvgl_xtensa_fix.py`](scripts/lvgl_xtensa_fix.py)
- [TN34 engineering evidence](../../docs/evidence/TN34/README.md)
- [Image provenance](../../docs/TN34_IMAGE_PROVENANCE.tsv)

## Galeri validasi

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
