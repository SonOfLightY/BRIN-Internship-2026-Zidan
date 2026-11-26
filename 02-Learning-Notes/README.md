<div align="center">

**🌐 Pilih Bahasa / Choose Language**

**🇮🇩 [Bahasa Indonesia](README.md)** · 🇬🇧 [English](README.en.md)

</div>

# KiCad — Schematic & PCB Learning Hub

Dokumentasi pembelajaran KiCad oleh **Zidan Fadil Yahya**. Berisi latihan pribadi selama periode pemagangan di lingkungan BRIN, KST Serpong, OREI; **bukan** repositori/dokumentasi resmi BRIN. Studi kasus Advanced berasal dari proyek skripsi pribadi sebagaimana nama berkas sumber.

## Learning Path

| Tingkat | Materi | Studi kasus | Bukti dokumentasi |
|:--|:--|:--|:--|
| **Beginner** | [01 — Schematic Design](KiCad-PCB/Beginner/01-Schematic-Design/README.md) | LM393 Automatic Light Detector | Komponen, net, konsep comparator |
| **Beginner** | [02 — PCB Design & Routing](KiCad-PCB/Beginner/02-PCB-Design/README.md) | LM393 Automatic Light Detector | Footprint, layout, Gerber |
| **Advanced** | [01 — Schematic Design](KiCad-PCB/Advanced/01-Schematic-Design/README.md) | ESP32-S3, HX711, HC-SR04, OLED, load cell | Custom symbol, bus, label, ERC |
| **Advanced** | [02 — PCB Design & Routing](KiCad-PCB/Advanced/02-PCB-Design/README.md) | ESP32-S3 multi-peripheral carrier | Custom footprint, 2-layer PCB, DRC, 3D |

## Navigasi

- [KiCad-PCB — ringkasan jalur belajar](KiCad-PCB/README.md)
- [Beginner — halaman indeks](KiCad-PCB/Beginner/README.md)
- [Advanced — halaman indeks](KiCad-PCB/Advanced/README.md)

## Status pengujian

- **Beginner:** hasil ERC/DRC dan uji hardware belum diverifikasi di paket sebelumnya.
- **Advanced:** screenshot ERC memperlihatkan **0 violations** dan **4 ignored tests**; screenshot DRC memperlihatkan **0 violations, 0 unconnected items, 0 schematic parity issues, 0 ignored tests**. Keduanya merupakan hasil pemeriksaan pada kondisi desain ketika screenshot diambil; belum membuktikan kinerja pada hardware fisik.

> **Kepemilikan dan publikasi:** pastikan izin atas sumber proyek, nama/library `BRIN_Custom`, hasil skripsi, serta penggunaan logo atau identitas lembaga sebelum menjadikan repositori publik. Repositori private juga merupakan penyimpanan pada pihak ketiga.

---

[← Kembali ke Repository Utama](../README.md)
