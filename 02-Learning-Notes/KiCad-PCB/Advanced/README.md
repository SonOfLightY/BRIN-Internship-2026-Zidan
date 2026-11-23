# Advanced — Schematic & PCB Design

**Studi kasus:** Carrier board ESP32-S3 dengan modul HX711, dua HC-SR04, OLED SSD1306 I²C dan empat konektor load cell.

**Penulis:** Zidan Fadil Yahya  
**Sumber:** berkas proyek `Advance Schematic Skripsi Zidan Fadil Yahya` (KiCad 10.0)  
**Konteks:** studi kasus dari proyek skripsi pribadi untuk portofolio pembelajaran; bukan hasil resmi BRIN.

## Pilih dokumentasi

1. **[Advanced 01 — Schematic Design](01-Schematic-Design/README.md)** — komponen, label dan bus, pin I/O, level tegangan, custom symbol, serta bukti ERC.
2. **[Advanced 02 — PCB Design & Routing](02-PCB-Design/README.md)** — custom footprint, tata letak dua lapis, zona GND, Gerber, hasil DRC, dan pratinjau 3D.

## Ringkasan bukti

| Area | Hasil teramati | Batasan |
|:--|:--|:--|
| ERC | 0 violations, 4 ignored tests | 4 kelompok aturan tidak diuji; tidak identik dengan pemeriksaan semua kemungkinan kesalahan |
| DRC | 0 violations, 0 unconnected, 0 schematic parity, 0 ignored tests | Hasil saat screenshot diambil; bukan pengujian elektronik |
| PCB | 14 footprint, 2 copper layer, 155 segmen jalur, 0 via, 1 zone | Dibaca dari berkas PCB; koneksi melalui pad through-hole memungkinkan perpindahan sisi |
| Gerber | Set F/B Cu, mask, paste, silkscreen, outline dan PTH/NPTH | Keberadaan output tidak berarti papan telah dipesan atau diuji |
| 3D | Pratinjau PCB KiCad tersedia | Model 3D komponen/modul tidak semuanya tersedia pada tampilan |


## Project Source Files

File asli proyek Advanced KiCad tersedia untuk mempelajari
dan meninjau desain schematic serta PCB.

- [Advanced KiCad Project Files](project-files/README.md)
- [KiCad Source Files](project-files/source/)
- [Gerber Manufacturing Files](project-files/manufacturing/gerber/)
- [PCB Drill Files](project-files/manufacturing/drill/)

**Software:** KiCad 10.0

**Note:** The project files are provided for technical
documentation and learning purposes. Physical hardware
functionality and fabrication results have not been verified.

[← Kembali ke KiCad Learning Hub](../README.md)
