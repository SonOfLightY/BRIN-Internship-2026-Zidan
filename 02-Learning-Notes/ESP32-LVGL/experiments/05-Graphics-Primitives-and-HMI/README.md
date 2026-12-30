# Experiment 05 — Graphics Primitives and HMI

[English](README.en.md) | [LVGL Learning Hub](../../README.md)

## Tujuan dan implementasi

Dashboard SIM800L dengan tiga skenario dummy. Status berubah setiap 8 s, data setiap 1 s.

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

### ONLINE

![ONLINE](images/01-online.jpg)

### CONNECTING

![CONNECTING](images/02-connecting.jpg)

### OFFLINE

![OFFLINE](images/03-offline.jpg)

## Hasil dan keterbatasan

79 update historis; mean 25,917 ms; full initial render 141,63 ms. ONLINE hanya model simulasi.

Belum mencakup LVGL, touchscreen, maupun integrasi modem/UART aktual.

[Image provenance](../../docs/TN31_IMAGE_PROVENANCE.tsv)
