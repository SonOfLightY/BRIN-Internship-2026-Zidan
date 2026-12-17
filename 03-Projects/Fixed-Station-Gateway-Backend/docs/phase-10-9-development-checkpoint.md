# Fixed Station Gambut — Development Checkpoint Phase 10.9

**Status:** Development checkpoint completed  
**Scope:** Backend, MQTT, PostgreSQL, Station Simulator, Grafana Dashboard, dan Grafana Alerting  
**Data:** Simulasi / dummy telemetry  
**Production readiness:** Belum dinyatakan production-ready

> Dokumen ini merupakan catatan pengembangan prototipe pribadi selama kegiatan magang, bukan dokumen resmi BRIN. Hasil pengujian merujuk pada checkpoint Development yang telah didokumentasikan; bukan pengujian ulang setelah integrasi repository GitHub.

## 1. Tujuan

Mengembangkan dan menguji alur telemetri Fixed Station Gambut dengan lingkungan Development terisolasi, mulai dari publikasi MQTT, validasi dan penyimpanan PostgreSQL, konfirmasi Application ACK, mekanisme offline recovery, hingga dashboard dan alerting.

## 2. Arsitektur Development

```mermaid
flowchart TD
    A["Python Station Simulator"] --> B["SQLite Persistent Queue"]
    B --> C["Mosquitto Development :1885"]
    C --> D["Python MQTT Subscriber"]
    D --> E["Data Contract & Validation"]
    E --> F["PostgreSQL fixed_station_dev"]
    F --> G["Application ACK after COMMIT"]
    G --> C
    C --> B
    F --> H["Grafana Development Dashboard"]
    F --> I["Grafana Alert Rules"]
    I --> J["Local Test Webhook"]
```

Arsitektur ini menggambarkan jalur pengujian Development. Perangkat Fixed Station fisik dan server produksi BRIN belum terintegrasi secara end-to-end.

## 3. Pemisahan Stable dan Development

| Parameter | Stable | Development |
|---|---|---|
| Database | fixed_station | fixed_station_dev |
| MQTT | 127.0.0.1:1883 | 127.0.0.1:1885 |
| Tujuan | Baseline yang dipertahankan | Eksperimen dan validasi |
| Legacy telemetry messages pada checkpoint | 69 | 72 |
| Legacy sensor readings pada checkpoint | 138 | 144 |
| Tabel samples dan device_events | Belum tersedia pada checkpoint | Tersedia |

Development menggunakan role PostgreSQL terpisah untuk ingestion dan Grafana. Konfigurasi privat, log, dan SQLite aktual tetap berada di penyimpanan lokal, bukan GitHub.

## 4. Phase 10.0 — Development Isolation

Lingkungan virtual Python, koneksi database, broker Mosquitto, identitas client MQTT, station ID pengujian, dan direktori logging dipisahkan dari Stable.

Pengujian Development sebelumnya mengonfirmasi bahwa telemetri Development tidak menambah record pada database Stable.

## 5. Phase 10.1 — MQTT Data Contract

Referensi kontrak adalah Data Fixed Station Gambut v0.2 yang masih berstatus **Draft**, belum mendapat seluruh persetujuan final tim.

| Parameter | Konfigurasi |
|---|---|
| Schema version | 1 |
| DATA | fs/{station_id}/data |
| STATUS | fs/{station_id}/status |
| Application ACK | fs/{station_id}/ack |
| DATA subscription | fs/+/data |
| STATUS subscription | fs/+/status |
| QoS | 1 |
| Retain | false |
| Legacy topic | fixed-station/+/telemetry |

Payload DATA memiliki field utama `v`, `st`, `sid`, `seq`, `ts`, `soil`, `wind`, `bat`, `box`, `flags`, dan `dev`.

Validasi mencakup identitas station, timestamp UTC, ukuran payload, preservasi NULL, JSON round-trip, serta penolakan NaN dan Infinity. Contoh payload simulasi sekitar 460 byte.

Modul terkait:

- [Data Contract](../subscriber/fixed_station_contract.py)
- [Payload Builder](../publisher/fixed_station_payload.py)
- [Validation](../subscriber/fixed_station_validator.py)

## 6. Phase 10.2–10.4 — PostgreSQL & Ingestion

Migration Development menyediakan:

- `public.samples` — 31 kolom.
- `public.device_events` — 7 kolom.

Tabel `samples` menyimpan identitas sampel, sequence, timestamp, soil moisture pada kedalaman 10/25/40 cm, soil current, parameter angin, baterai, enclosure, validity flags, health metadata, dan raw JSONB.

Tabel `device_events` menyimpan STATUS dan peristiwa perangkat.

Backend menangani validasi DATA/STATUS, duplicate identik, sample conflict, delayed/out-of-order telemetry, retry database, transaksi, dan MQTT reconnection.

Migration:

- [001 — Create Tables](../sql/migrations/001_create_fixed_station_tables.sql)
- [002 — Constraints](../sql/migrations/002_add_fixed_station_constraints.sql)
- [003 — Permissions](../sql/migrations/003_grant_fixed_station_permissions.sql)

## 7. Phase 10.5 — Application ACK

Application ACK berbeda dari MQTT PUBACK.

ACK keberhasilan baru dikirim **setelah transaksi PostgreSQL COMMIT berhasil** dan hasil penyimpanan diketahui.

Contoh sampel baru:

```json
{"sid":"FS-GBT-TEST-01-000412","ok":true}
```

Contoh duplicate identik:

```json
{"sid":"FS-GBT-TEST-01-000412","ok":true,"dup":true}
```

Invalid JSON, sample conflict, serta kegagalan COMMIT tidak boleh menghasilkan success Application ACK. Pesan STATUS disimpan tanpa Application ACK.

Modul: [Application ACK](../subscriber/fixed_station_ack.py).

## 8. Phase 10.6–10.7 — Station Simulator

Station simulator menggunakan identitas `FS-GBT-SIM-01` dan SQLite persistent queue.

Fitur yang telah diuji mencakup:

- Unique sample ID, sequence, dan hourly measurement slot.
- Status `PENDING` serta `RETIRED`.
- Offline data retention dan automatic retry.
- MQTT QoS 1 dengan Application ACK.
- Perubahan menjadi `RETIRED` setelah menerima ACK yang sesuai.
- Automatic hourly generation dan delayed telemetry.
- Pencegahan duplikasi hourly slot dan pewarisan missed cycle counter.

Checkpoint SQLite sebelumnya: 12 record, 12 RETIRED, 0 PENDING, next sequence 13, missed_total 2.

Database SQLite aktual adalah runtime data dan tidak disertakan dalam publikasi.

Modul:

- [Simulator Queue](../publisher/fixed_station_simulator.py)
- [Simulator Transport](../publisher/fixed_station_simulator_transport.py)
- [Simulator Auto](../publisher/fixed_station_simulator_auto.py)

## 9. Phase 10.8 — Grafana Dashboard

Dashboard: **Fixed Station Gambut - Development**

| Parameter | Checkpoint |
|---|---|
| UID | ad8487v |
| Data source | Fixed-Station-Gambut-Dev |
| Database | fixed_station_dev |
| Time zone | Asia/Jakarta |
| Default station | FS-GBT-SIM-01 |
| Panel | 24 |
| Business Charts | 4 |
| Station selector | 1 |

Enam area monitoring: Station Status Overview; Peat Soil Moisture; Wind Monitoring and Wind Rose; Power and Enclosure Conditions; System Health, Queue and Storage; Alert Monitoring and Station Data Notes.

Pengujian visualisasi mencakup normal data, invalid flags, optional sensor yang tidak tersedia, station selector, dan kondisi no-data.

Export:

- [Development Dashboard](../grafana/fixed_station_gambut_dev.json)
- [Portable Dashboard](../grafana/fixed_station_gambut_portable.json)

Portable dashboard menggunakan satu datasource input. Pengujian import ulang pada instalasi Grafana berbeda masih tertunda.

## 10. Phase 10.9 — Grafana Alerting

Tujuh alert rule pada checkpoint Development:

| Alert rule | Severity |
|---|---|
| DEV - Station Offline | critical |
| DEV - Flash and Storage Fault | critical |
| DEV - RTC Fault | critical |
| DEV - Sensor INVALID | warning |
| DEV - Cycle Missed | warning |
| DEV - High Delivery Latency | warning |
| DEV - Transmission Failure | warning |

Contoh kondisi pengujian: Station Offline lebih dari 150 menit tanpa DATA; flash utilization minimal 85%; sensor INVALID pada tiga hourly samples berturut-turut; minimal tiga transmission failures berturut-turut.

Threshold tepat untuk High Delivery Latency perlu diverifikasi terhadap export aktual sebelum dijadikan referensi final.

Pengujian kondisi Firing dilakukan untuk ketujuh rule. Resolved notification untuk Station Offline telah terkonfirmasi melalui local webhook. Jangan menganggap seluruh resolved notification telah terverifikasi.

[Grafana Alert Rules Export](../grafana/fixed_station_gambut_alert_rules_dev.json)

Contact point dengan endpoint pengujian lokal tidak disertakan pada checkpoint publik ini. Pengaturan receiver harus dibuat ulang sesuai lingkungan yang diizinkan.

## 11. Regression Testing

Menurut checkpoint Phase 10.9 sebelumnya:

| Pemeriksaan | Hasil tercatat |
|---|---|
| Python compilation | PASS |
| Python dependency check | PASS |
| Unit tests | 164 PASS |
| SQLite integrity | PASS |
| Simulator counter inheritance | PASS |
| Dashboard JSON export | PASS |
| Alert rules export | PASS |
| Contact point export | PASS |
| PostgreSQL backup archive inventory | PASS |
| SHA256 manifest | PASS |

Perintah pengujian dalam lingkungan Development yang terisolasi:

```powershell
python -m unittest discover -s tests -q
python -m compileall -q publisher subscriber tests
python -m pip check
```

Perintah tersebut merupakan referensi reproduksi. Jangan menjalankannya terhadap database Stable atau sistem produksi. Pengujian yang bergantung pada database dan MQTT memerlukan konfigurasi Development yang valid.

Pemeriksaan inventaris backup tidak berarti full database restore sudah diuji.

## 12. Reproduksi Lingkungan

Kebutuhan yang digunakan pada checkpoint:

- Windows dan PowerShell.
- Python 3.13.6 dengan virtual environment.
- PostgreSQL 18.
- Eclipse Mosquitto.
- Grafana dengan Business Charts.
- SQLite untuk queue simulator.

Gunakan konfigurasi Development terpisah dan environment variable privat. File `.env.example` hanya boleh digunakan sebagai referensi placeholder, bukan tempat menyimpan credential aktual.

Langkah umum: persiapkan virtual environment, instal dependency melalui `requirements.txt`, buat database Development terisolasi, terapkan migration sesuai urutan, jalankan broker Development, konfigurasi subscriber, lalu simulator dan Grafana.

Repository ini tidak menyertakan database backup, private logs, SQLite queue aktual, atau secret runtime. Karena itu, reproduksi lengkap memerlukan konfigurasi layanan lokal milik masing-masing engineer.

## 13. Batasan dan Pekerjaan Lanjutan

- Persetujuan final data contract masih tertunda.
- Threshold battery warning dan critical belum final.
- Oldest pending record age dan remaining storage estimate belum lengkap.
- Priority drain telemetry belum selesai.
- Seluruh resolved notification belum terverifikasi.
- Full PostgreSQL restore test belum dilakukan.
- Portable dashboard import pada environment lain belum diuji.
- Production authentication, TLS, VPN/APN, serta server deployment belum final.
- Integrasi perangkat Fixed Station fisik belum dibuktikan end-to-end.

Pengembangan ESP32-S3 dan Cloudflare pada Phase 10.10 berlangsung terpisah dan **tidak termasuk fitur selesai pada checkpoint ini**.

---

**Checkpoint:** Phase 10.9 Development  
**Klasifikasi:** Prototipe pengujian menggunakan data simulasi  
**Publikasi:** Portofolio teknis pribadi, bukan produk atau repository resmi BRIN
