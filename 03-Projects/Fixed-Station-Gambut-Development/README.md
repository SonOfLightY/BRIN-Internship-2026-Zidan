<div align="center">

# Fixed Station Gambut
### IoT Communication Gateway, Backend & Grafana Monitoring

**Development Portfolio — Phase 10.9**

**Python · MQTT · PostgreSQL · SQLite · Grafana**

[English](README.en.md) | **Bahasa Indonesia**

</div>

---

## Tentang Proyek

Proyek ini mendokumentasikan pengembangan pribadi sistem komunikasi dan pengolahan data IoT selama kegiatan magang di BRIN, dengan studi kasus **Fixed Station Gambut**.

Fokus utama pengembangan adalah membangun pipeline telemetri yang dapat menerima, memvalidasi, menyimpan, dan memvisualisasikan data sensor, termasuk menangani kondisi komunikasi terputus melalui mekanisme offline queue dan Application ACK.

**Status:** Development checkpoint Phase 10.9 dengan data dummy/simulasi. Belum dinyatakan siap produksi atau terintegrasi end-to-end dengan Fixed Station fisik.

## Project Highlights

| Komponen | Hasil Pengembangan |
| :--- | :--- |
| MQTT Backend | Data Contract, validasi, ingestion, reconnect dan retry |
| PostgreSQL | Penyimpanan `samples` dan `device_events` |
| Application ACK | ACK keberhasilan setelah database COMMIT |
| Station Simulator | SQLite persistent queue dan offline recovery |
| Grafana Dashboard | **24 panel**, termasuk 4 Business Charts |
| Grafana Alerting | **7 alert rules** |
| Unit Testing | **164 PASS** pada checkpoint Development sebelumnya |

## Grafana Dashboard Preview

### Phase 10.9 — Development Dashboard

Dashboard Development terbaru digunakan untuk menampilkan kondisi station, soil moisture, angin, power, kesehatan sistem, dan informasi alert.

[![Grafana Dashboard Phase 10.9](assets/grafana/phase-10-9/01-overview.webp)](docs/grafana-preview.md)

**[Lihat galeri lengkap Phase 10.9 dan Legacy V1](docs/grafana-preview.md)**

| Wind & Power | System Health |
| :---: | :---: |
| [![Wind & Power](assets/grafana/phase-10-9/02-wind-and-power.webp)](docs/grafana-preview.md) | [![System Health](assets/grafana/phase-10-9/03-system-health.webp)](docs/grafana-preview.md) |

[![Grafana Alert Rules](assets/grafana/phase-10-9/04-alert-rules.webp)](docs/grafana-preview.md)

### Legacy V1 — Dashboard Awal

Dashboard awal disertakan sebagai dokumentasi perkembangan implementasi.

[![Grafana Legacy V1](assets/grafana/legacy-v1/01-overview.webp)](docs/grafana-preview.md)

**[Bandingkan dashboard versi awal dan terbaru](docs/grafana-preview.md)**

> Semua preview berupa screenshot statis. Repository ini tidak menyediakan akses publik langsung ke Grafana Development maupun database lokal.

### Grafana Exports

- [Development Dashboard JSON](grafana/fixed_station_gambut_dev.json)
- [Portable Dashboard JSON](grafana/fixed_station_gambut_portable.json)
- [Grafana Alert Rules JSON](grafana/fixed_station_gambut_alert_rules_dev.json)

## Arsitektur Sistem

```mermaid
flowchart TD
    A["Python Station Simulator"] --> B["SQLite Persistent Queue"]
    B --> C["MQTT Broker - Development"]
    C --> D["Python MQTT Subscriber"]
    D --> E["Validation & Processing"]
    E --> F[("PostgreSQL - Development")]
    F --> G["Application ACK after COMMIT"]
    G --> C
    C --> B
    F --> H["Grafana Dashboard"]
    F --> I["Grafana Alert Rules"]
```

Data yang belum menerima Application ACK dipertahankan oleh simulator untuk diproses ulang. MQTT PUBACK tidak dianggap sebagai bukti bahwa transaksi database berhasil.

**Catatan:** Diagram menunjukkan arsitektur pengujian Development, bukan instalasi produksi.

## Perkembangan Pengembangan

| Phase | Fokus | Status Checkpoint |
| :--- | :--- | :--- |
| 10.0 | Isolasi Stable dan Development | Selesai |
| 10.1 | MQTT Data Contract | Diuji, kontrak masih Draft |
| 10.2–10.4 | PostgreSQL, validasi dan ingestion | Selesai pada Development |
| 10.5 | Application ACK setelah COMMIT | Selesai pada Development |
| 10.6–10.7 | Station Simulator dan offline recovery | Selesai pada Development |
| 10.8 | Grafana Dashboard, 24 panel | Selesai pada Development |
| 10.9 | Grafana Alerting, 7 rules | Selesai pada Development |

Pekerjaan ESP32-S3 dan Cloudflare pada Phase 10.10 merupakan pengembangan terpisah dan tidak diklaim selesai pada checkpoint ini.

## Struktur Repository

```text
Fixed-Station-Gambut-Development/
├── publisher/          # Dummy publisher dan station simulator
├── subscriber/         # MQTT ingestion, validation, ACK, storage
├── sql/migrations/     # PostgreSQL migration
├── tests/              # Automated tests
├── grafana/            # Dashboard dan alert rule exports
├── assets/grafana/     # Screenshot V1 dan Phase 10.9
├── docs/               # Technical notes dan preview
├── requirements.txt
├── README.md
└── README.en.md
```

## Panduan Setup Development

**Prasyarat:** Python, PostgreSQL, Mosquitto, dan Grafana. Pengembangan checkpoint sebelumnya menggunakan Python 3.13.6 dan PostgreSQL 18 di Windows.

1. Clone repository lalu buka direktori proyek ini.
2. Buat virtual environment dan instal dependency:

```powershell
python -m venv .venv
.\.venv\Scripts\python.exe -m pip install -r requirements.txt
```

3. Siapkan **database Development terisolasi**, bukan database Stable atau produksi. Terapkan SQL migration `001`, `002`, kemudian `003` sesuai konfigurasi role Development.
4. Siapkan broker MQTT Development dan konfigurasi koneksi lokal melalui environment variable privat.
5. Jalankan subscriber dan simulator menggunakan prosedur yang sesuai dengan konfigurasi lingkungan.
6. Impor dashboard JSON pada Grafana Development dan sesuaikan datasource.

Jangan mengunggah password, `.env` aktual, SQLite runtime, database backup, maupun token layanan ke repository publik.

Panduan teknis lebih lengkap: [Phase 10.9 Development Checkpoint](docs/phase-10-9-development-checkpoint.md).

## Pengujian dan Validasi

Hasil pada checkpoint Development sebelumnya:

| Pengujian | Status Tercatat |
| :--- | :--- |
| Python compilation | PASS |
| Dependency check | PASS |
| Unit tests | 164 PASS |
| SQLite integrity | PASS |
| Dashboard JSON export | PASS |
| Alert rules export | PASS |
| Application ACK dan offline recovery | Diuji |

Untuk menjalankan pengujian unit pada lingkungan terisolasi:

```powershell
.\.venv\Scripts\python.exe -m unittest discover -s tests -q
```

**164 PASS** merupakan hasil checkpoint terdokumentasi sebelumnya, bukan hasil pengujian ulang saat pembaruan README ini. Sebagian pengujian integrasi memerlukan konfigurasi layanan Development yang valid.

## Batasan Pengembangan

Data Contract masih membutuhkan persetujuan final. Integrasi perangkat fisik end-to-end, autentikasi produksi, pengujian restore database penuh, serta validasi seluruh notifikasi resolved belum selesai.

Proyek ini merupakan **portofolio pengembangan pribadi dalam konteks magang BRIN**, bukan repository atau sistem resmi BRIN.

---

<div align="center">

**Development Checkpoint: Phase 10.9**

[Dokumentasi Teknis](docs/phase-10-9-development-checkpoint.md) · [Grafana Preview](docs/grafana-preview.md) · [English README](README.en.md)

</div>
