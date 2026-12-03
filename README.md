<div align="center">

<img src="assets/brin-logo.png" alt="Logo BRIN - Badan Riset dan Inovasi Nasional" width="380">

# 🔬 BRIN Internship — 2026

### Zidan Fadil Yahya

**PRE — Asisten Periset Pengolahan Data untuk IoT Dashboard Digital**

**Organisasi Riset Elektronika dan Informatika (OREI)**  
**Kawasan Sains dan Teknologi (KST) Serpong**

`Batch 3` · `Angkatan 2` · `2026`

**🌐 Pilih Bahasa / Choose Language**

[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

*Jurnal pembelajaran pribadi dan portofolio rekayasa selama menjalani program magang.*

[Catatan Pembelajaran](02-Learning-Notes/README.md) · [Proyek](03-Projects/README.md) · [Log Aktivitas](04-Activity-Logs/README.md)

</div>

---

## 👋 Tentang Repository

Halo! Saya **Zidan Fadil Yahya**. Repository ini merupakan dokumentasi **pembelajaran, eksperimen, dan latihan pribadi** selama mengikuti program pemagangan di lingkungan **Badan Riset dan Inovasi Nasional (BRIN)**, **KST Serpong**, dengan fokus pada pengolahan data untuk **IoT Dashboard Digital**.

Dokumentasi disusun secara bertahap agar proses belajar, pemahaman teknis, kendala, pengujian, dan perbaikan dapat ditelusuri serta dipelajari kembali. Kegiatannya mencakup pembelajaran KiCad, perancangan schematic dan PCB, serta pengembangan prototipe komunikasi dan monitoring data IoT.

> **Catatan publikasi:** Ini merupakan portofolio pribadi, **bukan repository resmi BRIN**. Materi internal, source code atau data milik lembaga yang tidak diizinkan untuk dibagikan, dokumen perjanjian, informasi rahasia, dan hasil pekerjaan yang belum mendapat izin **tidak boleh dipublikasikan**. Repository ini bersifat **public**; hanya materi yang layak dan diizinkan untuk publikasi yang seharusnya dimasukkan.

## 🪪 Profil Magang

| Informasi | Keterangan |
| :-- | :-- |
| **Nama** | Zidan Fadil Yahya |
| **Program** | PRE |
| **Peran** | Asisten Periset Pengolahan Data untuk IoT Dashboard Digital |
| **Institusi** | Badan Riset dan Inovasi Nasional (BRIN) |
| **Organisasi** | Organisasi Riset Elektronika dan Informatika (OREI) |
| **Lokasi** | KST Serpong |
| **Angkatan** | Batch 3, Angkatan 2 — 2026 |
| **GitHub** | [@SonOfLightY](https://github.com/SonOfLightY) |

## 🧭 Navigasi

| Bagian | Isi |
| :-- | :-- |
| 🏛️ [01 — About Internship](01-About-Internship/README.md) | Profil dan tujuan pembelajaran |
| 📚 [02 — Learning Notes](02-Learning-Notes/README.md) | Konsep, rangkuman, dan latihan teknis |
| 🛠️ [03 — Projects](03-Projects/README.md) | Proyek mandiri dan proyek yang boleh dipublikasikan |
| 🗓️ [04 — Activity Logs](04-Activity-Logs/README.md) | Rekap pembelajaran dan progres |
| 🔗 [05 — References](05-References/README.md) | Referensi teknis publik |
| 📝 [Templates](templates/README.md) | Format standar dokumentasi |
| 🔐 [Publication Checklist](docs/PUBLICATION-CHECKLIST.md) | Pemeriksaan izin dan keamanan informasi |

## 📖 Indeks Pembelajaran

### 01 · Perancangan Rangkaian & Elektronika

| Topik | Dokumentasi | Status |
| :-- | :-- | :-- |
| KiCad Beginner — LDR dan LM393, schematic dan PCB | [Buka catatan](02-Learning-Notes/KiCad-PCB/Beginner/README.md) | ERC dan DRC lulus; pengujian fisik belum dibuktikan |
| KiCad Advanced — ESP32-S3, HX711, HC-SR04, dan OLED | [Buka catatan](02-Learning-Notes/KiCad-PCB/Advanced/README.md) | ERC dan DRC lulus; pengujian fisik belum dibuktikan |
| SIM800L Gateway Carrier Board V0.2 | [Buka proyek](03-Projects/SIM800L-Gateway-Carrier-Board/README.md) | Desain digital dan DRC selesai; validasi hardware tertunda |

Indeks lengkap materi KiCad tersedia di [KiCad — Schematic & PCB](02-Learning-Notes/KiCad-PCB/README.md).

### 02 · IoT & Pengolahan Data

Pengembangan **IoT Communication Gateway** dilakukan bertahap. Tahap awal menggunakan publisher Python dan data dummy; tahap berikutnya menggunakan ESP8266 fisik dengan nilai sensor simulasi; tahap remote menguji MQTT melalui tunnel publik menuju broker lokal.

| Tahap | Dokumentasi | Fokus |
| :-- | :-- | :-- |
| 01 — IoT Backend Development (Dummy Data) | [Buka dokumentasi](03-Projects/IoT-Communication-Gateway/01-IoT-Backend-Development/README.md) | MQTT, Python subscriber, PostgreSQL, dan Grafana |
| 02 — ESP8266 MQTT Telemetry Integration | [Buka dokumentasi](03-Projects/IoT-Communication-Gateway/02-ESP8266-MQTT-Telemetry/README.md) | Wemos D1 Mini, Wi-Fi, MQTT QoS 1, dan penyimpanan sequence LittleFS |
| 03 — Remote MQTT Server Development (Dummy Data) | [Buka dokumentasi](03-Projects/IoT-Communication-Gateway/03-Remote-MQTT-Server/README.md) | Mosquitto, autentikasi/ACL, dan Pinggy reverse TCP tunnel |

Arsitektur serta hubungan antartahap dijelaskan di [IoT Communication Gateway](03-Projects/IoT-Communication-Gateway/README.md). Implementasi backend yang digunakan bersama tetap berada di [Fixed Station Gateway Backend](03-Projects/Fixed-Station-Gateway-Backend/README.md), tanpa duplikasi source code.

### 03 · Embedded Systems & Pemrograman

Implementasi firmware **Wemos D1 Mini (ESP8266) v0.6.0** tersedia pada [ESP8266 MQTT Telemetry Integration](03-Projects/IoT-Communication-Gateway/02-ESP8266-MQTT-Telemetry/README.md). Pengembangan mencakup koneksi Wi-Fi, sinkronisasi NTP, pengiriman JSON melalui MQTT, pemantauan PUBACK, serta penyimpanan sequence dengan LittleFS. Perangkat ESP8266 telah digunakan pada pengujian, sedangkan nilai sensornya masih berupa **dummy data**.

> Indeks pembelajaran diperbarui sesuai materi yang benar-benar telah dipelajari dan layak dipublikasikan.

## ⚙️ Indeks Proyek

Dokumentasi proyek berada di [03 — Projects](03-Projects/README.md).

| Proyek | Ringkasan | Status |
| :-- | :-- | :-- |
| [Fixed Station Gateway Backend](03-Projects/Fixed-Station-Gateway-Backend/README.md) | Prototipe backend IoT lokal menggunakan Python, MQTT, PostgreSQL, dan dashboard Grafana 12 panel dengan telemetri simulasi | Prototipe backend lokal; bukan implementasi Fixed Station penuh |
| [IoT Communication Gateway](03-Projects/IoT-Communication-Gateway/README.md) | Dokumentasi tiga tahap: backend dummy, integrasi ESP8266, dan remote MQTT server berbasis laptop | Prototipe tervalidasi pada skenario pengujian yang didokumentasikan; belum menggunakan SIM800L fisik |
| [SIM800L Gateway Carrier Board V0.2](03-Projects/SIM800L-Gateway-Carrier-Board/README.md) | Desain schematic dan PCB KiCad untuk modul SIM800L EVB dengan ESP eksternal, sakelar eksternal, dan test point | Prototype digital; DRC lulus, fabrikasi dan pengujian hardware belum dilakukan |

**Batas cakupan:** Integrasi sensor aktual, ESP32 dengan modem SIM800L fisik, koneksi seluler melalui SIM800L, serta penerapan penuh pada sistem Fixed Station belum dibuktikan secara *end-to-end*. Pengujian remote MQTT menggunakan publisher berbasis PowerShell dan tunnel publik; pengujian ESP8266 menggunakan data sensor simulasi. Desain PCB SIM800L belum difabrikasi atau diuji secara fisik.

*Pembaruan dokumentasi: 3 Desember 2026.*

## 📆 Log Aktivitas

Riwayat pembelajaran pribadi tersedia di [04 — Activity Logs](04-Activity-Logs/README.md). Dokumentasi publik tidak boleh memuat isi laporan internal, data penelitian yang dibatasi, atau identitas pihak lain tanpa izin.

## ⬇️ Mengunduh / Clone Repository

```bash
git clone https://github.com/SonOfLightY/BRIN-Internship-2026-Zidan.git
```

Repository ini bersifat **public**, sehingga dapat diakses dan di-*clone* tanpa harus menjadi kolaborator. Penggunaan ulang materi tetap perlu memperhatikan atribusi dan ketentuan yang berlaku; publikasi di GitHub tidak dengan sendirinya memberikan lisensi penggunaan ulang untuk seluruh konten.

## 🌐 Versi Bahasa

- [🇮🇩 Bahasa Indonesia — README.md](README.md)
- [🇬🇧 English — README.en.md](README.en.md)

Dokumentasi pada folder lain mungkin masih tersedia dalam satu bahasa dan akan diselaraskan secara bertahap.

---

<div align="center">

**Learning • Documenting • Building**

<sub>Dikelola oleh Zidan Fadil Yahya · Portofolio pribadi · 2026</sub>

</div>
