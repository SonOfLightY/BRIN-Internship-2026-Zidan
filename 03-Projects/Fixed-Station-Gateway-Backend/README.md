# Fixed Station Gateway Backend

**🌐 Pilih Bahasa / Select Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Prototipe lokal untuk penerimaan, penyimpanan, dan pemantauan data telemetri IoT**  
**Checkpoint pengembangan:** 26 November 2026  
**Konteks:** Dokumentasi pengembangan pribadi selama magang di BRIN; bukan repository resmi BRIN.

## Gambaran Umum

Proyek ini mengembangkan backend lokal untuk telemetri Fixed Station yang disimulasikan. Sebuah *publisher* Python mengirimkan data sensor dummy melalui MQTT ke Eclipse Mosquitto. *Subscriber* Python memvalidasi pesan, menyimpannya ke PostgreSQL, lalu melakukan *acknowledgement* MQTT setelah operasi penyimpanan berhasil atau pesan memang sengaja ditolak. Grafana membaca data telemetri tersimpan melalui akun database terpisah dengan hak akses hanya-baca (*read-only*).

Integrasi saat ini **masih berbasis perangkat lunak dan berjalan secara lokal**. Penggunaan sensor fisik, ESP32, SIM800L, koneksi seluler, dan deployment produksi **belum dibuktikan** oleh source code dalam repository ini.

## Arsitektur Saat Ini

```mermaid
flowchart LR
    A[Python Dummy Publisher] -->|MQTT QoS 1| B[Eclipse Mosquitto]
    B --> C[Python Ingestion Subscriber]
    C -->|Validated SQL transaction| D[(PostgreSQL)]
    D -->|Read-only queries| E[Grafana Dashboard]
```

Pada pengembangan berikutnya, dummy publisher direncanakan diganti dengan sensor fisik, pengendali ESP, serta konektivitas seluler melalui SIM800L. Jalur tersebut **belum menjadi fitur yang teruji** pada versi ini.

## Status Pengembangan

| Area | Status | Bukti / batasan |
|:--|:--|:--|
| MQTT publisher dan subscriber lokal | Diimplementasikan | Kode telah ditinjau; pengujian lokal sebelumnya telah dilaporkan |
| Validasi JSON dan pemeriksaan topik MQTT | Diimplementasikan | `subscriber/telemetry_validator.py` |
| Penyimpanan PostgreSQL dengan penanganan duplikasi/konflik | Diimplementasikan | `subscriber/database.py` |
| Retry dan manual acknowledgement MQTT QoS 1 | Diimplementasikan | `database_retry.py`, `mqtt_ingestion.py` |
| Dashboard pemantauan Grafana | Diimplementasikan | JSON berisi 12 panel; checksum telah diverifikasi |
| Pengujian pemulihan kegagalan database dan MQTT | Pernah dilaporkan | Lihat `docs/testing.md`; tidak dijalankan ulang saat peninjauan dokumentasi |
| Gateway fisik / SIM800L / deployment produksi | Direncanakan | Belum termasuk dalam implementasi saat ini |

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
- Konektivitas hardware, jaringan seluler, pembacaan sensor fisik, dan deployment masih direncanakan.

## Penulis dan Ruang Lingkup

**Zidan Fadil Yahya** — Lulusan Teknik Komputer, Universitas Brawijaya; peserta magang PRE / OREI, BRIN 2026. Dokumen ini merupakan catatan pengembangan engineering pribadi.

### Catatan Kepemilikan dan Publikasi

Repository ini merupakan portofolio pembelajaran dan pengembangan pribadi selama menjalani program magang di BRIN, bukan repository resmi lembaga. Dokumentasi yang dipublikasikan dibatasi pada materi pribadi.

[← Kembali ke Engineering Projects](../README.md) · [Repository Utama](../../README.md)
