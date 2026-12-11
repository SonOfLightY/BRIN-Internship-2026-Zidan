# Proyek Rekayasa (Engineering Projects)

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

Direktori ini berisi proyek rekayasa dan dokumentasi pengembangan pribadi yang dikerjakan selama menjalani program magang di Badan Riset dan Inovasi Nasional (BRIN), Pusat Riset Elektronika (PRE), KST Serpong.

Proyek-proyek yang didokumentasikan mencakup perancangan rangkaian elektronika, *embedded systems*, komunikasi IoT, pengembangan backend, pengolahan data, dan sistem pemantauan.

## Indeks Proyek

| No. | Proyek | Kategori | Status Pengembangan |
|:---:|:---|:---|:---|
| 01 | [Fixed Station Gateway Backend](Fixed-Station-Gateway-Backend/README.md) | Backend IoT & Pengolahan Data | Prototipe Lokal |
| 02 | [SIM800L Gateway Carrier Board](SIM800L-Gateway-Carrier-Board/README.md) | Desain PCB & Komunikasi IoT | Prototipe PCB V0.2 |
| 03 | [IoT Communication Gateway](IoT-Communication-Gateway/README.md) | Embedded IoT, MQTT & Telemetri Dummy | Prototipe teruji bertahap |
| 04 | [ESP32-S3 Cellular Communication Gateway V0.3](ESP32-S3-Cellular-Communication-Gateway/README.md) | Embedded Systems & Desain PCB | Prototipe Pra-Fabrikasi - Design Review |

---

## 01. Fixed Station Gateway Backend

**Kategori:** Backend IoT, Akuisisi Data & Pemantauan  
**Status:** Prototipe Lokal — Dalam Pengembangan  
**Checkpoint Pengembangan:** 26 November 2026

### Gambaran Umum

Fixed Station Gateway Backend merupakan prototipe backend IoT lokal yang dikembangkan untuk menerima, memvalidasi, menyimpan, dan memvisualisasikan data telemetri.

Pada tahap pengembangan saat ini, *dummy publisher* berbasis Python digunakan untuk mensimulasikan pengiriman telemetri dari Fixed Station tanpa memerlukan perangkat sensor fisik.

Sistem mengintegrasikan:

- Python Dummy Telemetry Publisher
- Eclipse Mosquitto MQTT Broker
- Python Backend Ingestion
- PostgreSQL Database
- Grafana Monitoring Dashboard

### Fitur yang Telah Diimplementasikan

- Pengiriman telemetri melalui MQTT dengan QoS 1
- Validasi telemetri berformat JSON
- Penyimpanan telemetri ke PostgreSQL
- Penanganan pesan duplikat dan konflik identitas pesan (*Message ID*)
- Mekanisme percobaan ulang dan pemulihan koneksi database
- Sesi MQTT persisten dan *manual acknowledgement*
- Dashboard pemantauan Grafana dengan 12 panel
- Penyaringan data berdasarkan Station ID secara dinamis
- Pemantauan kesegaran data (*data freshness*) dan keterlambatan pengiriman (*delivery delay*)
- Ekspor JSON dashboard serta pengujian pemulihan pada lingkungan lokal

### Batasan Saat Ini

Backend telah diuji dalam lingkungan pengembangan lokal.

Integrasi ESP32 dan sensor fisik belum diselesaikan. **Pengujian SIM800L fisik milik rekan tim** kemudian berhasil mengirim data dummy melalui jaringan seluler ke backend lokal yang sama pada 1 Desember 2026; pengujian tersebut terpisah dari implementasi source backend awal dan belum merupakan deployment produksi. Lihat [milestone SIM800L](IoT-Communication-Gateway/README.md#sim800l-cellular-mqtt).

**Dokumentasi:**  
[Lihat Dokumentasi Fixed Station Gateway Backend](Fixed-Station-Gateway-Backend/README.md)

---

## 02. SIM800L Gateway Carrier Board

**Kategori:** Desain PCB & Komunikasi IoT  
**Versi:** V0.2  
**Status:** Dalam Pengembangan — Prototipe PCB

### Gambaran Umum

SIM800L Gateway Carrier Board merupakan prototipe PCB dua lapis (*double-layer*) yang dirancang untuk mendukung eksperimen dengan modem SIM800L EVB dan mikrokontroler ESP eksternal.

PCB ini menyediakan koneksi daya, antarmuka komunikasi UART, koneksi sakelar daya eksternal, indikator daya LED, serta titik pengujian (*test points*) untuk mempermudah proses *debugging*.

### Fitur Perancangan

- Antarmuka SIM800L EVB V2.2
- Antarmuka ESP eksternal
- Jalur komunikasi UART TX/RX
- Desain PCB dua lapis
- Antarmuka sakelar daya eksternal
- LED indikator daya
- Kapasitor *decoupling* daya
- Lima titik pengujian untuk *debugging*
- Bidang tembaga ground (*ground copper plane*)

### Batasan Saat Ini

PCB masih dalam tahap pengembangan. Verifikasi *pinout* modem, validasi kelistrikan, fabrikasi, perakitan, serta pengujian komunikasi perangkat keras masih belum diselesaikan.

PCB ini bukan rancangan akhir PCB Fixed Station.

**Dokumentasi:**  
[Lihat SIM800L Gateway Carrier Board V0.2](SIM800L-Gateway-Carrier-Board/README.md)

---

## 03. IoT Communication Gateway

**Kategori:** Embedded Systems, MQTT & Pengolahan Telemetri  
**Status:** Prototipe dengan Data Dummy — Pengujian Bertahap  
**Checkpoint:** 1 Desember 2026

### Gambaran Umum

Dokumentasi ini menghubungkan empat tahap pekerjaan yang saling berkaitan, tanpa menduplikasi source backend:

1. **IoT Backend Development (Dummy Data):** Python dummy publisher → Mosquitto → Python subscriber → PostgreSQL → Grafana.
2. **ESP8266 MQTT Telemetry Integration:** Wemos D1 Mini menggunakan Wi-Fi, NTP, MQTT QoS 1, dan LittleFS untuk mengirim nilai sensor simulasi ke backend yang sama.
3. **Remote MQTT Server Development (Dummy Data):** Mosquitto pada laptop diakses melalui Pinggy Reverse TCP Tunnel; pengujian publisher remote menggunakan PowerShell pada pagi 1 Desember.
4. **SIM800L Cellular MQTT Integration (Dummy Data):** Modem SIM800L fisik milik rekan tim mengirim telemetri dummy melalui jaringan seluler ke backend yang sama pada siang 1 Desember. [Hasil Tahap 04](IoT-Communication-Gateway/README.md#sim800l-cellular-mqtt).

Checkpoint **remote PowerShell pagi** adalah **50 pesan telemetri / 100 readings / 5 station**. Setelah pengujian **modem SIM800L fisik siang**, checkpoint historis menjadi **69 pesan / 138 readings / 5 station**: terdapat tambahan 19 pesan dan 38 readings yang tersimpan. Ini merupakan hasil pengujian terdokumentasi, bukan pengujian ulang paket GitHub. Backup/restore setelah sesi fisik belum terkonfirmasi.

### Batasan

Sensor fisik, integrasi ESP32, TLS untuk endpoint MQTT publik, pemulihan tunnel otomatis, dan deployment server BRIN belum diverifikasi. Pengujian SIM800L fisik dilakukan dengan **modem rekan tim**, bukan menggunakan PCB carrier V0.2 hasil fabrikasi sendiri. Konfigurasi contoh Remote MQTT Server juga belum diuji ulang.

**Dokumentasi:**  
[Lihat IoT Communication Gateway](IoT-Communication-Gateway/README.md)

---

## 04. ESP32-S3 Cellular Communication Gateway V0.3

**Kategori:** Embedded Systems, Desain PCB & Komunikasi IoT
**Versi:** V0.3
**Status:** Prototipe pra-fabrikasi - siap untuk evaluasi desain

### Gambaran Umum

Platform hardware eksperimen berbasis ESP32-S3 DevKitC-1 dan SIM800L EVB V2.2. Rancangan KiCad 10 mencakup PCB dua lapis berukuran 120 x 90 mm, proteksi input daya, pengendalian daya modem menggunakan MOSFET, antarmuka UART, OLED I2C, indikator LED, dan titik pengujian diagnostik.

File schematic, PCB, custom library, screenshot, spesifikasi hardware, dan checklist evaluasi telah disiapkan sebagai baseline V0.3.

### Batasan Validasi

PCB belum difabrikasi, dirakit, ataupun diuji secara fisik. Pemeriksaan library dalam KiCad dan ERC/DRC final masih tertunda. Pemetaan UART modem, kompatibilitas kelistrikan, dan aspek mekanis masih memerlukan evaluasi sebelum fabrikasi.

**Dokumentasi:**
[Lihat ESP32-S3 Cellular Communication Gateway V0.3](ESP32-S3-Cellular-Communication-Gateway/README.md)

---

## Hubungan Antarproyek

Proyek-proyek tersebut mendukung pengembangan sistem IoT Fixed Station yang direncanakan.

SIM800L Gateway Carrier Board berfokus pada rancangan antarmuka perangkat keras komunikasi seluler. Fixed Station Gateway Backend menangani penerimaan telemetri, penyimpanan data, dan pemantauan. IoT Communication Gateway mendokumentasikan pengujian bertahap dengan data dummy, ESP8266 fisik, dan akses broker jarak jauh melalui tunnel sementara.

Arsitektur sistem yang direncanakan adalah:

```text
Sensor Fisik
     |
     v
Kontroler ESP32
     |
     v
Modem SIM800L
     |
     v
Jaringan GSM/GPRS
     |
     v
MQTT Broker
     |
     v
Python Backend Ingestion
     |
     v
Database PostgreSQL
     |
     v
Dashboard Grafana
```

Pengujian modem SIM800L fisik ke backend dan Grafana pernah berhasil pada sesi 1 Desember 2026 dengan **data dummy**. Integrasi menyeluruh mulai dari **sensor fisik, ESP32, dan PCB carrier rancangan sendiri** tetap belum divalidasi end-to-end.

---

## Pedoman Dokumentasi

Setiap proyek didokumentasikan berdasarkan berkas sumber yang benar-benar tersedia, keputusan perancangan, progres implementasi, dan bukti pengujian yang ada.

Dokumentasi proyek membedakan antara:

- Fitur yang telah diimplementasikan dan diverifikasi
- Fitur yang masih dikembangkan
- Rencana pengembangan berikutnya
- Batasan yang telah diketahui

Untuk membuat dokumentasi proyek baru, gunakan [Template Dokumentasi Proyek](../templates/project-template.md).

## Catatan Kepemilikan dan Publikasi

Repository ini merupakan portofolio pembelajaran dan pengembangan pribadi selama menjalani program magang di BRIN, bukan repository resmi lembaga. Dokumentasi yang dipublikasikan dibatasi pada materi pribadi.

---

[Kembali ke Repository Utama](../README.md)
