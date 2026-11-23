# Weekly Internship Log — Week 01

**Periode laporan:** 16–22 November 2026  
**Hari kegiatan teknis yang didokumentasikan:** 18–20 November 2026  
**Penulis:** Zidan Fadil Yahya  
**Bidang:** PRE — Asisten Periset Pengolahan Data untuk IoT Dashboard Digital  
**Lingkungan pembelajaran:** BRIN, OREI, KST Serpong

> Dokumen ini adalah ringkasan portofolio pembelajaran pribadi, bukan laporan resmi atau publikasi BRIN. Isi dan berkas pendukung harus diperiksa hak publikasinya sebelum repository dijadikan public.

## Ringkasan minggu ini

Pada minggu pertama, saya mempelajari alur perancangan elektronik menggunakan KiCad 10.0, mulai dari schematic sederhana sampai desain PCB dua lapisan. Latihan awal menggunakan **LM393 dan LDR** sebagai studi kasus pendeteksi cahaya otomatis. Tahap lanjutan mengadaptasi bagian rancangan skripsi pribadi yang melibatkan **ESP32-S3, HX711, HC-SR04, OLED SSD1306 I²C, dan konektor load cell**.

Pembelajaran meliputi pembuatan symbol dan footprint kustom, penggunaan label dan bus, penempatan footprint, routing, copper zone, peninjauan 3D, pemeriksaan ERC/DRC, serta persiapan Gerber.

## Kronologi kegiatan

| Tanggal | Kegiatan | Hasil dokumentasi |
| :-- | :-- | :-- |
| **Rabu, 18 Nov 2026** | Instalasi KiCad 10.0; mempelajari tutorial; membuat schematic, PCB, dan pratinjau 3D LM393–LDR | Desain Beginner sebagai latihan schematic dan PCB |
| **Kamis, 19 Nov 2026** | Membuat symbol dan footprint kustom ESP32-S3 serta HX711; menyusun schematic Advanced dan memindahkan desain ke PCB | Custom library, schematic Advanced, PCB awal |
| **Jumat, 20 Nov 2026** | Menyempurnakan penempatan komponen dan routing PCB Advanced; mengisi copper zone; memeriksa desain; menyiapkan Gerber dan dokumentasi | Layout Advanced dan berkas Gerber untuk peninjauan manufaktur |

## Dokumentasi teknis

- [Beginner — Schematic & PCB](../../../02-Learning-Notes/KiCad-PCB/Beginner/README.md)
- [Advanced — Schematic & PCB](../../../02-Learning-Notes/KiCad-PCB/Advanced/README.md)
- [Indeks pembelajaran KiCad](../../../02-Learning-Notes/KiCad-PCB/README.md)

## Bukti dan status verifikasi

- **Desain Beginner:** schematic dan PCB LM393–LDR telah dibuat; hasil fabrikasi dan uji fisik belum didokumentasikan.
- **Desain Advanced:** screenshot ERC menunjukkan **0 violations** dengan **4 ignored tests**; screenshot DRC menunjukkan **0 violations**, **0 unconnected items**, **0 schematic parity issues**, dan **0 ignored tests**.
- **Persiapan manufaktur:** file Gerber telah diekspor; kedua desain ditinjau melalui pratinjau JLCPCB. Hal tersebut **bukan** bukti PCB sudah dipesan, diproduksi, atau diuji.

## Kendala dan pembelajaran

Representasi modul HX711 yang ditemukan melalui SnapEDA tidak sama dengan modul yang digunakan dalam rancangan skripsi. Karena itu, saya membuat symbol dan footprint carrier sendiri untuk HX711 dan ESP32-S3. Proses tersebut memperjelas hubungan antara **pin simbol**, **nomor pad footprint**, dan **koneksi PCB**.

## Rencana tindak lanjut

- [ ] Meninjau empat kategori pengujian ERC yang diabaikan dan alasan pengabaiannya.
- [ ] Memverifikasi nomor pin, dimensi, dan orientasi footprint terhadap modul fisik.
- [ ] Memeriksa kelengkapan berkas manufaktur termasuk NC drill dan BOM bila akan diproduksi.
- [ ] Melakukan pengujian rangkaian fisik dan mencatat hasil pengukuran, jika perangkat tersedia.

---

**Catatan:** Laporan mingguan lengkap untuk kebutuhan mentor disimpan terpisah. README ini hanya memuat ringkasan yang telah dipilih untuk portofolio; dokumen mentor tidak harus dibuka untuk publik.
