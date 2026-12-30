# Experiment 10 — Touch Mapping and Interactive HMI

[English](README.en.md) | [LVGL Learning Hub](../../README.md)

## Implementasi

Mode mapping `m`, tombol `b`, clear `c`; polling 20 ms; X = Raw Y, Y = 239 − Raw X. Tekan ON, OFF, area luar.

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

### Mapping mode — L-shaped trail

![Mapping mode — L-shaped trail](images/01-touch-mapping.jpg)

### ON button and simulated ON state

![ON button and simulated ON state](images/02-button-on.jpg)

### OFF button and simulated OFF state

![OFF button and simulated OFF state](images/03-button-off.jpg)

### Outside button area; state remains OFF

![Outside button area; state remains OFF](images/04-outside-button.jpg)

### Serial monitor: ON / OFF / outside

![Serial monitor: ON / OFF / outside](images/05-button-serial-log.png)

## Hasil dan keterbatasan

7 event press historis dan 3 press retest cocok transformasi; dua button events pada retest. 4.994 read OK, 0 failed, 0 invalid. Pola L kualitatif; modem simulasi, bukan hardware SIM800L.

[TN32 Engineering Evidence](../../docs/evidence/TN32/README.md) | [Image provenance](../../docs/TN32_IMAGE_PROVENANCE.tsv)
