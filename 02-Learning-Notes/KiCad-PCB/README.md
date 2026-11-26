# KiCad — Desain Skematik & PCB

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Pusat Pembelajaran (Learning Hub)** KiCad dari tingkat **Beginner** hingga **Advanced**. Dokumentasi ini berisi catatan teknis, latihan, dan studi kasus pribadi selama masa pemagangan. Materi di sini terpisah dari hasil kerja resmi lembaga.

## Jalur Pembelajaran

| Tingkat | Skematik | PCB | Studi kasus |
|:--|:--|:--|:--|
| **Beginner** | [01 — Beginner Schematic Design](Beginner/01-Schematic-Design/README.md) | [02 — Beginner PCB Design](Beginner/02-PCB-Design/README.md) | LM393 Automatic Light Detector |
| **Advanced** | [01 — Advanced Schematic Design](Advanced/01-Schematic-Design/README.md) | [02 — Advanced PCB Design & Routing](Advanced/02-PCB-Design/README.md) | ESP32-S3, HX711, dual HC-SR04, OLED, load cell |

**Halaman indeks:** [Beginner](Beginner/README.md) · [Advanced](Advanced/README.md).

## Kompetensi yang Didokumentasikan

- Memahami simbol, footprint, hubungan antar-net, dan konvensi label.
- Membuat *custom symbol* dan *custom footprint* untuk modul atau carrier board.
- Mengelola jalur sinyal, bus, konektor, dan pembagian catu daya.
- Mendesain PCB dua layer, melakukan routing, membuat copper zone, dan mengekspor berkas manufaktur.
- Mendokumentasikan hasil ERC/DRC tanpa menganggapnya sebagai bukti pengujian fungsional perangkat keras.

## Status Pemeriksaan Desain

| Studi kasus | ERC | DRC | Pengujian perangkat keras fisik |
|:--|:--|:--|:--|
| **Beginner — LM393 Automatic Light Detector** | **Lulus** | **Lulus** | Belum dinyatakan terverifikasi |
| **Advanced — ESP32-S3 Multi-Sensor Interface Board** | **Lulus** | **Lulus** | Belum dinyatakan terverifikasi |

Status kelulusan ERC dan DRC pada kedua tingkat mengikuti konfirmasi pemilik proyek. Untuk desain Advanced, dokumentasi pemeriksaan mencatat **0 pelanggaran ERC dengan 4 pengujian yang diabaikan** serta **0 pelanggaran DRC, 0 sambungan belum terhubung, dan 0 masalah kesesuaian skematik** pada kondisi desain yang diperiksa.

> **Batas verifikasi:** Kelulusan ERC dan DRC berkaitan dengan pemeriksaan desain skematik dan PCB. Hasil tersebut tidak dengan sendirinya membuktikan keberhasilan fabrikasi, perakitan, atau pengoperasian perangkat keras secara fisik.

## Catatan Kepemilikan dan Publikasi

Repository ini merupakan portofolio pembelajaran dan pengembangan pribadi selama menjalani program magang di BRIN, bukan repository resmi lembaga. Dokumentasi yang dipublikasikan dibatasi pada materi pribadi.

---

[Lihat seluruh indeks pembelajaran](../README.md) · [Kembali ke repository utama](../../README.md)
