# Experiment 07 — Rendering Optimization and Benchmark

[English](README.en.md) | [LVGL Learning Hub](../../README.md)

## Tujuan dan implementasi

100 sampel per metode, empat warm-up dikecualikan, workload sintetis sama.

## Reproduksi

Dari direktori experiment ini, periksa identitas board dan serial port. Amankan firmware aktif sebelum upload; tutup monitor sebelum upload.

```powershell
pio run
# Upload only after backup and target verification
pio run -t upload
pio device monitor --port COM7 --baud 115200
```

[platformio.ini](platformio.ini) | [main.cpp](src/main.cpp)

## Bukti perangkat fisik

Foto disediakan 30 Desember 2026; gambar asli dipertahankan terpisah. Crop bukan pengukuran kuantitatif baru.

### ONLINE — offset 37 s

![ONLINE — offset 37 s](images/01-dashboard-online.png)

### OFFLINE — offset 29 s

![OFFLINE — offset 29 s](images/02-dashboard-offline.png)

### Benchmark & stability start — 30 s

![Benchmark & stability start — 30 s](images/03-benchmark-comparison.png)

### Board & terminal — 30 s

![Board & terminal — 30 s](images/04-dashboard-context.png)

## Hasil dan keterbatasan

Historis: FULL 141,503 ms; PARTIAL 25,794 ms; DIRTY 7,405 ms (19,11×). 14 laporan stabilitas hingga 140 s; video hanya menunjukkan stability start.

Belum mencakup LVGL, touchscreen, maupun integrasi modem/UART aktual.

[Image provenance](../../docs/TN31_IMAGE_PROVENANCE.tsv)
