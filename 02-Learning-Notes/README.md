# Engineering Learning Hub

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

Dokumentasi pembelajaran engineering oleh **Zidan Fadil Yahya**. Berisi latihan pribadi selama periode pemagangan di lingkungan BRIN, KST Serpong, OREI; **bukan** repositori atau dokumentasi resmi BRIN. Studi kasus Advanced berasal dari proyek skripsi pribadi sebagaimana nama berkas sumber.

## ESP32 Firmware Debugging

| Tingkat | Materi | Status |
|:--|:--|:--|
| **Fundamental** | [ESP32-S3 Hardware Debugging](ESP32-GDB-Debugging/ESP32-S3-Fundamental/README.md) | Teruji pada hardware fisik |

Materi mencakup ESP-IDF, Native USB JTAG, GDB,
OpenOCD, breakpoint, watchpoint, inspeksi memori,
dan debugging melalui Visual Studio Code.

- [ESP32 GDB Debugging Hub](ESP32-GDB-Debugging/README.md)

## ESP32 LVGL Development

| Materi | Status |
|:--|:--|
| [ESP32 LVGL Learning Notes](ESP32-LVGL/README.md) | 18 experiment selesai |
| [Standalone HMI Validation](ESP32-LVGL/docs/VALIDATION.md) | Diterima dengan catatan pengujian |

Materi mencakup TFT, SPI, RGB565, capacitive touchscreen,
LVGL, modular HMI, dan validasi standalone Cellular Gateway HMI.

## KiCad Learning Path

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
- [Kembali ke repository utama](../README.md)

## Status Pengujian

| Proyek | ERC | DRC | Pengujian hardware fisik |
|:--|:--|:--|:--|
| **Beginner — LM393 Automatic Light Detector** | **Lulus** | **Lulus** | Belum dinyatakan terverifikasi |
| **Advanced — ESP32-S3 Multi-Sensor Interface Board** | **Lulus** | **Lulus** | Belum dinyatakan terverifikasi |

- **Beginner:** pemeriksaan **ERC dan DRC telah lulus** sesuai konfirmasi pemilik proyek. Rincian angka hasil pemeriksaan tidak dicantumkan di halaman indeks ini.
- **Advanced:** screenshot ERC memperlihatkan **0 violations** dan **4 ignored tests**; screenshot DRC memperlihatkan **0 violations, 0 unconnected items, 0 schematic parity issues, dan 0 ignored tests**. Hasil tersebut berlaku untuk kondisi desain ketika screenshot diambil.

> **Catatan verifikasi:** Kelulusan ERC dan DRC menunjukkan bahwa desain telah melewati pemeriksaan aturan elektrik dan PCB pada kondisi yang diperiksa. Hal tersebut tidak dengan sendirinya membuktikan kinerja perangkat keras setelah fabrikasi dan perakitan.

## Catatan Kepemilikan dan Publikasi

Repository ini merupakan portofolio pembelajaran dan pengembangan pribadi selama menjalani program magang di BRIN, bukan repository resmi lembaga. Dokumentasi yang dipublikasikan dibatasi pada materi pribadi.
