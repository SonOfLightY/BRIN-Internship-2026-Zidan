# Fixed Station Gateway Backend

**🌐 Pilih Bahasa / Select Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Prototipe lokal untuk penerimaan, penyimpanan, dan pemantauan data telemetri IoT**  
**Checkpoint pengembangan:** 26 November 2026  
**Konteks:** Dokumentasi pengembangan pribadi selama magang di BRIN; bukan repository resmi BRIN.

## Gambaran Umum

Proyek ini mengembangkan backend lokal untuk telemetri Fixed Station yang disimulasikan. Sebuah *publisher* Python mengirimkan data sensor dummy melalui MQTT ke Eclipse Mosquitto. *Subscriber* Python memvalidasi pesan, menyimpannya ke PostgreSQL, lalu melakukan *acknowledgement* MQTT setelah operasi penyimpanan berhasil atau pesan memang sengaja ditolak. Grafana membaca data telemetri tersimpan melalui akun database terpisah dengan hak akses hanya-baca (*read-only*).

**Source code pada snapshot proyek ini** mendokumentasikan backend lokal dan publisher dummy Python; file source saja tidak membuktikan integrasi sensor, ESP32, atau modem fisik. Namun, **backend lokal yang sama** kemudian digunakan dalam pengujian terpisah pada **1 Desember 2026** untuk menerima dummy telemetry dari **SIM800L fisik milik rekan tim** melalui jaringan seluler dan Pinggy tunnel. Sistem Fixed Station lengkap dan deployment produksi belum dibuktikan.

## Arsitektur Saat Ini

```mermaid
flowchart LR
    A[Python Dummy Publisher] -->|MQTT QoS 1| B[Eclipse Mosquitto]
    B --> C[Python Ingestion Subscriber]
    C -->|Validated SQL transaction| D[(PostgreSQL)]
    D -->|Read-only queries| E[Grafana Dashboard]
```

Pada pengembangan lanjutan, publisher Python digantikan oleh ESP8266 untuk uji Wi-Fi dan, pada milestone terpisah, oleh modem SIM800L fisik milik rekan tim untuk uji seluler dengan data dummy. Diagram ini tetap menggambarkan **arsitektur backend lokal pada checkpoint 26 November**, bukan seluruh konfigurasi pengujian sesudahnya.

## Status Pengembangan

| Area | Status | Bukti / batasan |
|:--|:--|:--|
| MQTT publisher dan subscriber lokal | Diimplementasikan | Kode telah ditinjau; pengujian lokal sebelumnya telah dilaporkan |
| Validasi JSON dan pemeriksaan topik MQTT | Diimplementasikan | `subscriber/telemetry_validator.py` |
| Penyimpanan PostgreSQL dengan penanganan duplikasi/konflik | Diimplementasikan | `subscriber/database.py` |
| Retry dan manual acknowledgement MQTT QoS 1 | Diimplementasikan | `database_retry.py`, `mqtt_ingestion.py` |
| Dashboard pemantauan Grafana | Diimplementasikan | JSON berisi 12 panel; checksum telah diverifikasi |
| Pengujian pemulihan kegagalan database dan MQTT | Pernah dilaporkan | Lihat `docs/testing.md`; tidak dijalankan ulang saat peninjauan dokumentasi |
| Pengujian SIM800L fisik melalui jaringan seluler | Terlapor pada milestone terpisah | Modem rekan tim; dummy data ke backend yang sama, 1 Desember 2026; [rincian Tahap 04](../IoT-Communication-Gateway/README.md#sim800l-cellular-mqtt) |
| Sensor fisik / ESP32 final / deployment produksi | Belum divalidasi | Tidak termasuk dalam pengujian backend yang terdokumentasi |

**Penting:** *acknowledgement* yang diterima MQTT publisher menandakan penerimaan pesan oleh broker pada tingkat protokol MQTT, **bukan** keberhasilan penyimpanan di PostgreSQL. Keberhasilan alur menyeluruh perlu dikonfirmasi melalui log subscriber dan pemeriksaan database. Nomor urut pesan pada publisher juga dapat bertambah sebelum proses publikasi pesan berhasil.

## Teknologi yang Digunakan

- Windows, PowerShell, VS Code; Python 3.13.6 digunakan pada checkpoint pengembangan sebelumnya.
- Eclipse Mosquitto, MQTT 3.1.1, QoS 1 pada `127.0.0.1:1883`.
- PostgreSQL 18 dan `psycopg` 3.x, dengan database lokal `fixed_station`.
- Grafana OSS 13.3.2, menggunakan alamat `127.0.0.1:3000` berdasarkan `custom.ini` yang disertakan.
- `paho-mqtt`, `python-dotenv`, dan modul standar Python.

Versi dependensi dalam `requirements.txt` berasal dari informasi lingkungan lokal yang dilaporkan sebelumnya dan masih perlu diverifikasi ulang pada laptop sumber.

## Struktur File

```text
Fixed-Station-Gateway-Backend/
├── publisher/
│   └── dummy_publisher.py
├── subscriber/
│   ├── database.py
│   ├── database_retry.py
│   ├── logging_config.py
│   ├── mqtt_ingestion.py
│   └── telemetry_validator.py
├── tests/
│   ├── test_database_retry.py
│   └── test_db_connection.py
├── grafana/
│   ├── config/custom.ini
│   ├── dashboards/fixed_station_monitoring.json
│   ├── dashboards/fixed_station_monitoring.sha256
│   └── provisioning/datasources/postgresql.yaml.example
├── docs/
├── .env.example
├── .gitignore
├── requirements.txt
└── CHANGELOG.md
```

File runtime seperti `.env`, `.venv/`, status nomor urut publisher, log, dan cache sengaja tidak disertakan.

## Menjalankan Secara Lokal (Windows)

### Prasyarat

1. Python 3.13 (versi yang dilaporkan sebelumnya: 3.13.6).
2. Eclipse Mosquitto dapat diakses melalui port TCP lokal 1883.
3. PostgreSQL 18 dengan **skema yang sudah tersedia**, yaitu `public.telemetry_messages` dan `public.sensor_readings`, serta akun `fixed_station_ingest`.
4. Grafana 13 jika ingin menggunakan visualisasi dashboard.

**Penyiapan database belum dapat direproduksi sepenuhnya hanya dari arsip ini:** file SQL schema/migration yang telah ditinjau belum disediakan. Program ingestion **tidak membuat tabel secara otomatis** ketika dijalankan pada database kosong.

### Menyiapkan lingkungan Python

Jalankan di PowerShell VS Code dengan direktori aktif berada pada folder proyek:

```powershell
py -3.13 -m venv .venv
.\.venv\Scripts\Activate.ps1
python -m pip install -r requirements.txt
```

### Mengatur kredensial database secara privat

`subscriber/database.py` membaca kredensial dari lokasi:

```text
%LOCALAPPDATA%\Fixed-Station-Gateway-Backend\.env
```

File tersebut **tidak** dibaca dari `.env` pada root proyek. Jika diperlukan, buat direktori privat tersebut dan salin `.env.example` ke sana **hanya jika file tujuan belum ada**. Isi kredensial lokal secara privat. Jangan melakukan commit atau membagikan file kredensial tersebut.

### Menjalankan dan menguji sistem

Jalankan layanan Mosquitto dan PostgreSQL lokal terlebih dahulu. Gunakan terminal PowerShell terpisah dengan virtual environment aktif:

```powershell
# Terminal 1: periksa konektivitas dan izin database
python .\tests\test_db_connection.py

# Terminal 1 atau terminal lain: jalankan backend ingestion
python .\subscriber\mqtt_ingestion.py

# Terminal 2: pilih mode publisher secara interaktif
python .\publisher\dummy_publisher.py
```

Mode publisher yang tersedia: **Manual**, **Fast Test** setiap 10 detik, dan **Hourly** setiap 3.600 detik. Publisher menghasilkan **nilai acak hasil simulasi**, memberi label jendela pengukuran selama 30 detik pada setiap pesan, dan **tidak** melakukan pembacaan atau perataan nilai sensor fisik selama jendela tersebut.

Untuk menjalankan unit test khusus mekanisme retry (operasi database menggunakan *mock*):

```powershell
python .\tests\test_database_retry.py
```

Panduan penyiapan lengkap, kondisi keamanan, dan pemecahan masalah tersedia pada [Local setup](docs/setup.md) dan [Testing](docs/testing.md).

## Pemantauan Grafana

File [ekspor dashboard Grafana](grafana/dashboards/fixed_station_monitoring.json) mendefinisikan **12 panel** dan filter `station_id` yang dinamis. Query dashboard pada checkpoint ini memilih data dengan kondisi `data_type = 'dummy'`. Ekspor menggunakan format `dashboard.grafana.app/v2` dan disertai file SHA256 dengan nilai yang telah dicocokkan.

Lihat [Grafana dashboard and recovery](docs/grafana.md). Tersedia pula contoh konfigurasi *provisioning* data source, tetapi proses provisioning otomatis **belum divalidasi secara independen** dalam arsip ini.

## Milestone Pengujian SIM800L Fisik (1 Desember 2026)

Pada sesi lanjutan di luar checkpoint awal backend ini, data dummy dari **SIM800L fisik milik rekan tim** diterima melalui GPRS/Internet → Pinggy reverse TCP tunnel → Mosquitto → subscriber Python → PostgreSQL → Grafana. Backend dan skema database yang digunakan tetap sama. Hasil historis sesi fisik: **19 pesan dan 38 readings tersimpan**, dengan checkpoint kumulatif database **69 pesan / 138 readings / 5 station**. Terdapat **2 konflik Message ID** yang ditolak; tidak semua percobaan pengiriman berhasil.

Rincian hasil, pemisahan sesi PowerShell pagi (50/100/5) dan SIM800L fisik siang, serta batas validasi dicatat pada [Tahap 04 — SIM800L Cellular MQTT](../IoT-Communication-Gateway/README.md#sim800l-cellular-mqtt) dan [catatan pengujian backend](docs/testing.md). Tidak ada source code modem, firmware rekan tim, atau PCB carrier yang diuji dalam snapshot ini.

## Dokumentasi Teknis Lanjutan

- [Arsitektur dan siklus hidup pesan](docs/architecture.md)
- [Format payload telemetri dan validasi](docs/telemetry.md)
- [Penyiapan dan konfigurasi lokal](docs/setup.md)
- [Dashboard Grafana dan pemulihan](docs/grafana.md)
- [Pengujian, bukti, dan batasan](docs/testing.md)
- [Keamanan dan daftar periksa publikasi](docs/security.md)
- [Checkpoint pengembangan / changelog](CHANGELOG.md)

*Catatan: file dokumentasi pada folder `docs/` masih menggunakan bahasa Inggris. Tautan di atas mengarah ke file yang saat ini tersedia; terjemahan dapat dibuat secara bertahap.*

## Batasan yang Diketahui

- Koneksi MQTT dan database masih bersifat lokal; source code yang disertakan belum menggunakan autentikasi MQTT atau TLS.
- SQL schema database dan skrip provisioning belum disediakan.
- Nama `fixed_station` dan `fixed_station_ingest` saat ini diwajibkan oleh pemeriksaan awal pada subscriber.
- Desain sesi MQTT persisten dan pemulihan database pernah diuji secara lokal, tetapi cakupan pengujian kegagalan yang lebih luas, perilaku saat broker restart, dan ketahanan untuk produksi belum dibuktikan.
- Konektivitas SIM800L fisik melalui jaringan seluler **telah dilaporkan dalam milestone terpisah dengan modem rekan tim dan data dummy**. Pengujian sensor fisik, PCB carrier rancangan sendiri, firmware ESP32 final, dan deployment produksi masih belum terbukti.

## Penulis dan Ruang Lingkup

**Zidan Fadil Yahya** — Lulusan Teknik Komputer, Universitas Brawijaya; peserta magang PRE / OREI, BRIN 2026. Dokumen ini merupakan catatan pengembangan engineering pribadi.

### Catatan Kepemilikan dan Publikasi

Repository ini merupakan portofolio pembelajaran dan pengembangan pribadi selama menjalani program magang di BRIN, bukan repository resmi lembaga. Dokumentasi yang dipublikasikan dibatasi pada materi pribadi.

[← Kembali ke Engineering Projects](../README.md) · [Repository Utama](../../README.md)


## Fixed Station Gambut — Development Checkpoint Phase 10.9

Pengembangan terbaru mencakup MQTT Data Contract, PostgreSQL ingestion, Application ACK, SQLite Station Simulator dengan offline recovery, Grafana Dashboard 24 panel, serta Grafana Alerting dengan 7 alert rules.

Dokumentasi ini merupakan checkpoint **Development menggunakan data simulasi**, bukan implementasi Fixed Station produksi.

**Dokumentasi teknis:**
- [Bahasa Indonesia — Phase 10.9 Development Checkpoint](docs/phase-10-9-development-checkpoint.md)
- [English — Phase 10.9 Development Checkpoint](docs/phase-10-9-development-checkpoint.en.md)

## Grafana Dashboard Preview

Dokumentasi visual pengembangan tersedia dalam dua versi.

### Dashboard Development — Phase 10.9

Dashboard terbaru dengan **24 panel monitoring**, termasuk 4 Business Charts, serta **7 Grafana Alert Rules**.

[![Grafana Phase 10.9 — Overview](assets/grafana/phase-10-9/01-overview.webp)](docs/grafana-preview.md)

[**Lihat seluruh screenshot Dashboard Phase 10.9**](docs/grafana-preview.md)

### Dashboard Legacy — V1

Dashboard awal sebagai pembanding perkembangan visualisasi dan integrasi backend.

[![Grafana Legacy V1 — Overview](assets/grafana/legacy-v1/01-overview.webp)](docs/grafana-preview.md)

[**Bandingkan dengan dashboard versi awal**](docs/grafana-preview.md)

### Grafana Dashboard JSON

- [Development Dashboard JSON](grafana/fixed_station_gambut_dev.json)
- [Portable Dashboard JSON](grafana/fixed_station_gambut_portable.json)
- [Grafana Alert Rules JSON](grafana/fixed_station_gambut_alert_rules_dev.json)

Screenshot merupakan preview statis, bukan Grafana yang berjalan secara publik. Export JSON memerlukan Grafana dan datasource yang dikonfigurasi pada lingkungan masing-masing.

[**Dokumentasi Phase 10.9**](docs/phase-10-9-development-checkpoint.md)
