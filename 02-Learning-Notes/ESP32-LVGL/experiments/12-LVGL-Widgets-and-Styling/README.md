# Experiment 12 — LVGL Widgets and Styling

[Indonesia](README.md) | [English](README.en.md) | [Project index](../../README.md)

Widget dasar LVGL, reusable styles, slider, switch dan tombol. Signal -75 dBm dan status GPRS tetap merupakan demo statis. Retest: 11 klik, 31.166 pembacaan touch, 0 failed/invalid, idle nominal 120 detik.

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

### LVGL and widget initialization

![LVGL and widget initialization](images/03-initialization.png)

### Serial status after widget changes

![Serial status after widget changes](images/04-slider-switch-status.png)

### Initial slider and switch

![Initial slider and switch](images/05-initial.jpg)

### Slider at right endpoint, switch ON

![Slider at right endpoint, switch ON](images/06-slider-max-switch-on.jpg)

### Slider at left endpoint, switch OFF

![Slider at left endpoint, switch OFF](images/07-slider-min-switch-off.jpg)

### Physical click counter 11

![Physical click counter 11](images/08-clicks-11.jpg)

### Click events 1 through 11

![Click events 1 through 11](images/09-click-events.png)

### Final idle monitoring

![Final idle monitoring](images/10-idle-stability.png)
