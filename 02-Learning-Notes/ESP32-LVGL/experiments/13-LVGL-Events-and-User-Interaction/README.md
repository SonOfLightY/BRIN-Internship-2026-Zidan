# Experiment 13 — LVGL Events and User Interaction

[Indonesia](README.md) | [English](README.en.md) | [Project index](../../README.md)

Application data model menghubungkan slider dan switch ke tampilan. Retest: 67 slider events (38 ON, 29 OFF), 2 switch events, 5 klik; 8.702 pembacaan touch, 0 failed/invalid. Idle nominal 35 detik, di bawah target 120 detik.

Seluruh nilai signal dan status modem adalah simulasi, bukan telemetry seluler aktual. Log historis dan evidence retest dipisahkan.

## Source dan evidence

- [`platformio.ini`](platformio.ini)
- [`main.cpp`](src/main.cpp)
- [`lvgl_xtensa_fix.py`](scripts/lvgl_xtensa_fix.py)
- [TN34 engineering evidence](../../docs/evidence/TN34/README.md)
- [Image provenance](../../docs/TN34_IMAGE_PROVENANCE.tsv)

## Galeri validasi

### Build summary and upload preparation

![Build summary and upload preparation](images/01-build.png)

### Upload and four hash verifications

![Upload and four hash verifications](images/02-upload.png)

### Initial OFF, preset 50%, N/A

![Initial OFF, preset 50%, N/A](images/03-initial-power-off.jpg)

### ON, 0%, NO SIGNAL

![ON, 0%, NO SIGNAL](images/04-power-on-zero.jpg)

### ON, 100%, SIGNAL AVAILABLE

![ON, 100%, SIGNAL AVAILABLE](images/05-power-on-full.jpg)

### OFF, preset 75%, N/A

![OFF, preset 75%, N/A](images/06-power-off-preset-75.jpg)

### Click counter 5

![Click counter 5](images/07-clicks-5.jpg)

### Data model and event registration

![Data model and event registration](images/08-initialization.png)

### Slider events and status

![Slider events and status](images/09-slider-events.png)

### OFF preset, clicks and final status

![OFF preset, clicks and final status](images/10-switch-click-status.png)
