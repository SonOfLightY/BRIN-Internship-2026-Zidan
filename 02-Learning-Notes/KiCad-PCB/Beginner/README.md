# Beginner — Schematic & PCB

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

## Tentang Studi Kasus

**Studi kasus:** LM393 Automatic Light Detector, yaitu rangkaian pendeteksi cahaya otomatis dengan indikator LED.

Dokumentasi tingkat Beginner memperkenalkan proses perancangan rangkaian elektronik, mulai dari schematic hingga PCB, menggunakan KiCad.

## Jalur Pembelajaran

1. **[Beginner 01 — Schematic Design](01-Schematic-Design/README.md)** — fungsi komponen, alur rangkaian, persamaan sederhana, dan pemeriksaan *Electrical Rules Check* (ERC).
2. **[Beginner 02 — PCB Design & Routing](02-PCB-Design/README.md)** — pemilihan footprint *through-hole*, tata letak PCB dua layer, routing, berkas Gerber/drill, dan pemeriksaan *Design Rules Check* (DRC).

## Berkas Sumber Proyek

Berkas desain asli tersedia di folder [`project-files/`](project-files/).

File `.kicad_prl` tidak disertakan karena berisi preferensi sesi lokal KiCad, bukan berkas utama desain yang diperlukan untuk mempelajari proyek.

Visualisasi pada kedua README materi dibuat berdasarkan koordinat simbol dan jalur dalam file sumber, **bukan screenshot resmi dari aplikasi KiCad**.

## Status Verifikasi

| Pemeriksaan | Status | Keterangan |
|:--|:--|:--|
| Electrical Rules Check (ERC) | **Lulus** | Dikonfirmasi oleh pemilik proyek. |
| Design Rules Check (DRC) | **Lulus** | Dikonfirmasi oleh pemilik proyek. |
| Pengujian hardware fisik | **Belum dikonfirmasi** | Kelulusan ERC/DRC tidak membuktikan fungsi rangkaian setelah dirakit. |
| Fabrikasi dan pengujian PCB hasil produksi | **Belum dikonfirmasi** | Tidak diklaim telah diproduksi atau diuji secara fisik. |

> **Catatan:** ERC dan DRC mengevaluasi aspek aturan desain pada kondisi berkas yang diperiksa. Keduanya tidak menggantikan pengujian fungsional, pengukuran listrik, maupun verifikasi hardware setelah fabrikasi.

## Catatan Kepemilikan dan Publikasi

Repository ini merupakan portofolio pembelajaran dan pengembangan pribadi selama menjalani program magang di BRIN, bukan repository resmi lembaga. Dokumentasi yang dipublikasikan dibatasi pada materi pribadi.

---

[Kembali ke KiCad Learning Hub](../README.md) · [Kembali ke Learning Notes](../../README.md)
