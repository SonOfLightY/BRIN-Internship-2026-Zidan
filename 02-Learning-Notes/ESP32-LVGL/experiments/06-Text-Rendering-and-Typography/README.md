# Experiment 06 — Text Rendering and Typography

[English](README.en.md) | [LVGL Learning Hub](../../README.md)

## Tujuan dan implementasi

Font 1/2, alignment, auto-fit dan padding 96 px; empat kombinasi uji setiap 2 s.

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

### ONLINE 100%

![ONLINE 100%](images/01-online-100.jpg)

### CONNECTING 9%

![CONNECTING 9%](images/02-connecting-9.jpg)

### DISCONNECTED 0%

![DISCONNECTED 0%](images/03-disconnected-0.jpg)

### ONLINE 75%

![ONLINE 75%](images/04-online-75.jpg)

## Hasil dan keterbatasan

35 sampel, 70/70 Fit: PASS, mean 19,357 ms. Fallback negatif belum diuji.

Belum mencakup LVGL, touchscreen, maupun integrasi modem/UART aktual.

[Image provenance](../../docs/TN31_IMAGE_PROVENANCE.tsv)
