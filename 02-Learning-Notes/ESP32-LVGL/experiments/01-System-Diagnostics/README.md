# Experiment 01 — System Diagnostics

[Bahasa Indonesia](README.md) | [English](README.en.md)

## Tujuan

Mengidentifikasi ESP32-D0WD-V3 pada ESP32-2432S024C, konfigurasi clock, flash, heap, status PSRAM dan keluaran heartbeat. Firmware menggunakan serial 115200 baud dan interval laporan nominal 2 detik.

## Bukti perangkat

![ESP32-2432S024C front and back](images/board-front-back.jpg)

![CH340 COM7](images/ch340-com7.png)

Foto board dan identifikasi COM7 merupakan bukti persiapan hardware historis, bukan screenshot heartbeat. Transkrip diagnostik lengkap belum disertakan; nilai runtime harus diperiksa melalui Serial Monitor.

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
