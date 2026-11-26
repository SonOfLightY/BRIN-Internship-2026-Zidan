# Advanced — Schematic & PCB Design

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Studi kasus:** Carrier board ESP32-S3 dengan modul HX711, dua sensor HC-SR04, OLED SSD1306 I²C, dan empat konektor load cell.

**Penulis:** Zidan Fadil Yahya  
**Sumber:** Berkas proyek `Advance Schematic Skripsi Zidan Fadil Yahya` (KiCad 10.0)  
**Konteks:** Studi kasus dari proyek skripsi pribadi untuk portofolio pembelajaran; bukan hasil resmi BRIN.

## Pilih Dokumentasi

1. **[Advanced 01 — Schematic Design](01-Schematic-Design/README.md)** — Komponen, label dan bus, pin I/O, level tegangan, custom symbol, serta bukti ERC.
2. **[Advanced 02 — PCB Design & Routing](02-PCB-Design/README.md)** — Custom footprint, tata letak dua lapis, zona GND, Gerber, hasil DRC, dan pratinjau 3D.

## Ringkasan Bukti dan Verifikasi

| Area | Hasil yang diamati | Batasan |
|:--|:--|:--|
| **ERC** | **Lulus — 0 violations, 4 ignored tests** | Empat pengujian diabaikan; hasil ini tidak berarti semua kemungkinan kesalahan telah diperiksa. |
| **DRC** | **Lulus — 0 violations, 0 unconnected items, 0 schematic parity issues, 0 ignored tests** | Berlaku pada kondisi desain ketika screenshot diambil; bukan bukti pengujian elektronik secara fisik. |
| **PCB** | **14 footprint, 2 copper layer, 155 segmen jalur, 0 via, 1 zone** | Dibaca dari berkas PCB; pad through-hole dapat memungkinkan koneksi antara kedua sisi tembaga. |
| **Gerber** | Set F/B Cu, mask, paste, silkscreen, outline, dan PTH/NPTH | Keberadaan berkas manufaktur tidak membuktikan bahwa PCB telah dipesan, dibuat, atau diuji. |
| **3D** | Pratinjau PCB dari KiCad tersedia | Tidak semua model 3D komponen atau modul tersedia pada tampilan. |

**Status desain:** Pemeriksaan ERC dan DRC dinyatakan lulus berdasarkan hasil yang didokumentasikan di atas. Pemeriksaan tersebut tidak membuktikan keberhasilan fabrikasi maupun pengoperasian hardware fisik.

## File Sumber Proyek

File asli proyek Advanced KiCad tersedia untuk pembelajaran serta peninjauan desain schematic dan PCB:

- [Advanced KiCad Project Files](project-files/README.md)
- [KiCad Source Files](project-files/source/)
- [Gerber Manufacturing Files](project-files/manufacturing/gerber/)
- [PCB Drill Files](project-files/manufacturing/drill/)

**Perangkat lunak:** KiCad 10.0

**Catatan:** Berkas proyek disertakan untuk dokumentasi teknis dan pembelajaran. Fungsi hardware fisik dan hasil fabrikasi belum diverifikasi.

## Catatan Kepemilikan dan Publikasi

Repository ini merupakan portofolio pembelajaran dan pengembangan pribadi selama menjalani program magang di BRIN, bukan repository resmi lembaga. Dokumentasi yang dipublikasikan dibatasi pada materi pribadi.

---

[← Kembali ke KiCad Learning Hub](../README.md) · [Kembali ke Learning Notes](../../README.md)
