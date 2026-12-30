# Experiment 04 — RGB565 Color Fundamentals

[English](README.en.md) | [LVGL Learning Hub](../../README.md)

## Tujuan dan implementasi

Konversi RGB888 ke RGB565; enam swatch, empat gradien, pergantian halaman 6 s.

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

### Color Palette

![Color Palette](images/01-color-palette.jpg)

### Gradient Test

![Gradient Test](images/02-gradient-test.jpg)

## Hasil dan keterbatasan

Foto memperlihatkan palet dan gradien; raw log konversi lengkap belum tersedia. Tidak mengukur akurasi warna.

Belum mencakup LVGL, touchscreen, maupun integrasi modem/UART aktual.

[Image provenance](../../docs/TN31_IMAGE_PROVENANCE.tsv)
