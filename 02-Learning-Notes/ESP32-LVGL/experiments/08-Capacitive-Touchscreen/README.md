# Experiment 08 — Capacitive Touchscreen

[English](README.en.md) | [LVGL Learning Hub](../../README.md)

## Implementasi

I2C scanner SDA 33, SCL 32, 100 kHz, interval 5 s. Layar tidak menampilkan antarmuka.

## Reproduksi

Periksa board dan port; tutup monitor sebelum upload. Cadangkan firmware bila diperlukan.

```powershell
pio run
pio run -t upload
pio device monitor -p COM7 -b 115200
```

[platformio.ini](platformio.ini) | [main.cpp](src/main.cpp)

## Bukti fisik

Foto/screenshot dari pengguna; salinan publikasi, bukan rekonstruksi layar.

### Hardware + I2C scans 5–7

![Hardware + I2C scans 5–7](images/01-hardware-i2c-scan.jpg)

### Initialization and scans 1–3

![Initialization and scans 1–3](images/02-i2c-initialization.png)

### Scans 4–7

![Scans 4–7](images/03-i2c-scans-4-7.png)

## Hasil dan keterbatasan

14 scan historis dan 7 scan ulang mendeteksi 0x15, satu perangkat, tanpa bus error. Kandidat CST8xx, bukan identifikasi silikon.

[TN32 Engineering Evidence](../../docs/evidence/TN32/README.md) | [Image provenance](../../docs/TN32_IMAGE_PROVENANCE.tsv)
