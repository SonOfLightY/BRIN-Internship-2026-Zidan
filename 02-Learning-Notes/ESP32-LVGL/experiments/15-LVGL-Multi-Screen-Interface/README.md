# Experiment 15 — LVGL Multi Screen Interface

[Indonesia](README.md) | [English](README.en.md) | [Project index](../../README.md)

Empat screen persisten (HOME, DATA, DIAG, SET); timer telemetri 1000 ms, rolling chart 60 titik, kontrol power simulasi, pause/resume dan reset. Retest 31 Desember mendokumentasikan seluruh fungsi; durasi idle DIAG teramati dari screenshot, bukan log lengkap.

Seluruh status jaringan dan sinyal merupakan simulasi, bukan hasil pengukuran modem fisik.

## Source / Evidence

- [`platformio.ini`](platformio.ini)
- [`scripts/lvgl_xtensa_fix.py`](scripts/lvgl_xtensa_fix.py)
- [`src/main.cpp`](src/main.cpp)
- [TN35 engineering evidence](../../docs/evidence/TN35/README.md)
- [Image provenance](../../docs/TN35_TN36_IMAGE_PROVENANCE.tsv)

## Gallery / Galeri

### Build incremental; RAM 104076 B; flash 618925 B; 40.14 s

![Build incremental; RAM 104076 B; flash 618925 B; 40.14 s](images/01-build.png)

### Upload 64.02 s; 625360 B; four hash verifications

![Upload 64.02 s; 625360 B; four hash verifications](images/02-upload.png)

### Four screens initialized; 1000 ms timers; heap 252984 B

![Four screens initialized; 1000 ms timers; heap 252984 B](images/03-initialization.png)

### HOME: sample 73; 30%; history 60/60

![HOME: sample 73; 30%; history 60/60](images/04-home-running.jpg)

### DATA: 25%; sample 93; populated chart

![DATA: 25%; sample 93; populated chart](images/05-data-telemetry.jpg)

### DIAG: uptime 135 s; zero touch errors

![DIAG: uptime 135 s; zero touch errors](images/06-diagnostics.jpg)

### SET: both switches active

![SET: both switches active](images/07-settings.jpg)

### HOME: modem OFF; sample 263; history retained

![HOME: modem OFF; sample 263; history retained](images/08-modem-off.jpg)

### DATA: paused at 272 samples and 85%

![DATA: paused at 272 samples and 85%](images/09-paused.jpg)

### DATA: paused; samples 0; empty chart; reset count 2

![DATA: paused; samples 0; empty chart; reset count 2](images/10-reset-history.jpg)

### DATA: 16 samples; 85%; chart restarted

![DATA: 16 samples; 85%; chart restarted](images/11-resumed.jpg)

### 61 cumulative navigation events; 4 sampling and 2 reset events

![61 cumulative navigation events; 4 sampling and 2 reset events](images/12-navigation.png)

### DIAG idle; last visible sample 904363 ms; nav count 61

![DIAG idle; last visible sample 904363 ms; nav count 61](images/13-idle-diagnostics.png)

### Additional checkpoint: uptime 687 s; nav 15; zero touch errors

![Additional checkpoint: uptime 687 s; nav 15; zero touch errors](images/14-diagnostics-before-stress.jpg)
