# Experiment 11 — LVGL Porting and Initialization

[English](README.en.md) | [LVGL Learning Hub](../../README.md)

## Implementasi

LVGL 9.3.0, TFT_eSPI 2.5.43, partial draw buffer RGB565 (320 x 20 x 2 = 12800 byte), memory pool LVGL 65536 byte. Callback display flush dan input sentuh kapasitif, I2C 100 kHz. Middleware PlatformIO lokal mengecualikan ARM Helium dan Neon assembly untuk Xtensa tanpa downgrade library.

## Reproduksi

Tutup serial monitor, periksa board dan port, kemudian jalankan:

```powershell
pio run
pio run -t upload
pio device monitor -p COM7 -b 115200
```

[platformio.ini](platformio.ini) | [main.cpp](src/main.cpp) | [lvgl_xtensa_fix.py](scripts/lvgl_xtensa_fix.py)

## Bukti fisik

Foto dan screenshot aktual; salinan publikasi, bukan rekonstruksi layar.

### Clicks: 0 — initial interface + successful upload

![Clicks: 0 — initial interface + successful upload](images/01-clicks-0.jpg)

### Clicks: 1 — first event

![Clicks: 1 — first event](images/02-clicks-1.jpg)

### Clicks: 10 — ten events

![Clicks: 10 — ten events](images/03-clicks-10.jpg)

### Firmware write, hash verification and success

![Firmware write, hash verification and success](images/04-upload-success.png)

### LVGL initialization and events 1–10

![LVGL initialization and events 1–10](images/05-initialization-and-events.png)

### Idle status reports after click 10

![Idle status reports after click 10](images/06-idle-stability.png)

## Hasil dan keterbatasan

Build historis: RAM 103924 B, Flash 609925 B; runtime historis 11 klik, 8761 pembacaan berhasil, tanpa failed/invalid. Retest: 10 klik, 7812 pembacaan berhasil, tanpa failed/invalid, heap terlapor stabil 253136 B. Setelah klik terakhir, 26 laporan mencakup 25 interval nominal lima detik (125 s), dengan penghitung flush dan piksel tetap. Pengamatan terbatas, bukan bukti bebas memory leak. Chip ID 0xB7 konsisten dengan kandidat CST820. Baris RAM/Flash build retest tidak terekam.

[TN33 Engineering Evidence](../../docs/evidence/TN33/README.md) | [Image provenance](../../docs/TN33_IMAGE_PROVENANCE.tsv)
