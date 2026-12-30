# Experiment 03 — TFT and SPI Initialization

[Bahasa Indonesia](README.md) | [English](README.en.md)

## Tujuan

Inisialisasi ILI9341 dengan TFT_eSPI 2.5.43, konfigurasi SPI nominal 24 MHz dan orientasi landscape 320 x 240. Firmware mengisi layar secara berulang dengan lima warna dan mengukur waktu `fillScreen()` melalui `micros()`.

## Bukti foto perangkat fisik

Foto pengujian ulang disediakan pada 30 Desember 2026. Label adalah warna yang diperintahkan, bukan pengukuran akurasi warna.

| RED | GREEN | BLUE |
|:--:|:--:|:--:|
| [![RED](images/01-red.jpg)](images/01-red.jpg) | [![GREEN](images/02-green.jpg)](images/02-green.jpg) | [![BLUE](images/03-blue.jpg)](images/03-blue.jpg) |

| WHITE | BLACK (expected) |  |
|:--:|:--:|:--:|
| [![WHITE](images/04-white.jpg)](images/04-white.jpg) | [![BLACK (expected)](images/05-black.jpg)](images/05-black.jpg) |   |

**Catatan:** kondisi BLACK terlihat kebiruan. Penyebabnya belum terverifikasi; foto tidak membuktikan akurasi warna.

Hasil historis: 80 sampel full-screen fill, rata-rata 61,9825 ms. Foto pengujian ulang tidak digunakan untuk menghitung ulang angka benchmark historis tersebut.

## Reproduksi

Dari direktori experiment ini, verifikasi target board dan COM port terlebih dahulu. Upload akan mengganti firmware yang sedang berjalan; simpan baseline pemulihan sebelum upload.

```powershell
pio run
pio run -t upload
pio device monitor --port COM7 --baud 115200
```

- [platformio.ini](platformio.ini)
- [Source code](src/main.cpp)
- [LVGL Learning Hub](../../README.md)
- [Image provenance](../../docs/TN30_IMAGE_PROVENANCE.tsv)
