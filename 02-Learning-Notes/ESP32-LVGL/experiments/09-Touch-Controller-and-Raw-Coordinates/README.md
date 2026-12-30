# Experiment 09 — Touch Controller and Raw Coordinates

[English](README.en.md) | [LVGL Learning Hub](../../README.md)

## Implementasi

Pembacaan register identifikasi A7/A9/AA dan lima byte dari register 02, polling 50 ms. Tekan lima target (TL, TR, CENTER, BL, BR).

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

### Top-left target

![Top-left target](images/01-top-left.jpg)

### Top-right target

![Top-right target](images/02-top-right.jpg)

### Center target

![Center target](images/03-center.jpg)

### Bottom-left target

![Bottom-left target](images/04-bottom-left.jpg)

### Bottom-right target

![Bottom-right target](images/05-bottom-right.jpg)

## Hasil dan keterbatasan

Historis 18 sampel; retest 28 sampel (5 pendahuluan), 2.363 read OK dan 0 gagal pada status terakhir. Chip ID B7 kandidat CST820; tanpa kalibrasi presisi.

[TN32 Engineering Evidence](../../docs/evidence/TN32/README.md) | [Image provenance](../../docs/TN32_IMAGE_PROVENANCE.tsv)
