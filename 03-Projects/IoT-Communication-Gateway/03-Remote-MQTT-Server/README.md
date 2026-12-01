# Remote MQTT Server Development (Dummy Data)

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Tahap pengembangan:** 1 Desember 2026  
**Status:** Prototipe server MQTT jarak jauh sementara, diuji menggunakan publisher PowerShell dan data dummy  
**Lingkup:** Dokumentasi pribadi pekerjaan engineering selama magang BRIN; bukan server atau repository resmi BRIN.

## Gambaran umum

Proyek ini mendokumentasikan eksperimen mengakses **Eclipse Mosquitto yang berjalan di laptop** melalui endpoint publik sementara dari **Pinggy Reverse TCP Tunnel**. Telemetri dummy yang dipublikasikan melalui endpoint tersebut diproses menggunakan backend Python, disimpan di PostgreSQL, dan ditampilkan di Grafana.

Eksperimen dilakukan sebagai langkah persiapan kebutuhan komunikasi jarak jauh bagi gateway berbasis SIM800L. **SIM800L fisik, koneksi seluler dari perangkat independen, dan server BRIN tidak digunakan dalam pengujian remote ini.** Publisher pengujian menggunakan PowerShell.

## Arsitektur yang diuji

```mermaid
flowchart LR
  P[PowerShell Remote Publisher<br/>Dummy Data] -->|MQTT TCP / Internet| T[Pinggy Reverse TCP Tunnel]
  T -->|SSH reverse forwarding| M[Mosquitto di Laptop<br/>127.0.0.1:1884]
  M --> S[Python Backend Subscriber<br/>Local listener 1883]
  S --> DB[(PostgreSQL)]
  DB --> G[Grafana]
```

**Catatan arsitektur:** Publisher MQTT sebenarnya terhubung ke listener broker melalui forwarding TCP; koneksi antara listener remote dan subscriber internal ditangani broker yang sama. Diagram menggambarkan aliran telemetri, bukan dua broker yang berbeda.

| Komponen | Fungsi pada pengujian |
|---|---|
| Mosquitto Windows Service | MQTT Broker lokal, startup otomatis |
| Listener `127.0.0.1:1883` | Jalur lokal untuk backend subscriber |
| Listener `127.0.0.1:1884` | Jalur untuk koneksi yang diteruskan dari tunnel |
| Pinggy | Endpoint TCP publik sementara menuju port 1884 |
| Python Backend | Validasi payload/topic, penyimpanan PostgreSQL |
| Grafana | Visualisasi telemetry yang tersimpan |

Menurut catatan pengembangan, listener remote menggunakan autentikasi MQTT dan ACL. **Audit read-only pada 1 Desember 2026 baru mendeteksi kedua listener di `mosquitto.conf`, belum membuktikan pengaturan autentikasi/ACL mana yang aktif.** Mekanisme keamanan aktual masih perlu dikonfirmasi menggunakan konfigurasi yang disanitasi dan pengujian perilaku.

## Pekerjaan dan pengujian yang dilaporkan

- Konfigurasi Windows Mosquitto Service dengan automatic startup dan listener lokal.
- Pengaturan autentikasi username/password serta ACL; pengujian penolakan koneksi anonim dan publish tanpa izin dilaporkan sebelumnya.
- Reverse TCP tunnel via Pinggy dengan OpenSSH, pemeriksaan host key, DNS dan konektivitas IPv4.
- Pengiriman dummy telemetry melalui endpoint publik menggunakan PowerShell; penerimaan backend, penyimpanan PostgreSQL, dan visualisasi Grafana.
- Pengujian pesan berurutan, duplikat, JSON tidak valid, pemulihan broker, rotasi kredensial, dan pemulihan tunnel manual.
- Backup konfigurasi, log, database, checksum SHA256, serta restore ke database uji terpisah **pada laptop yang sama**.

### Hasil checkpoint 1 Desember 2026

| Indikator | Hasil yang dilaporkan |
|---|---:|
| Sequence remote | 1–7 |
| Pesan unik remote tersimpan | 7 |
| Sensor readings remote | 14 |
| Missing sequence remote | 0 |
| Duplicate sequence remote di database | 0 |
| Total pesan seluruh database | 50 |
| Total sensor readings seluruh database | 100 |
| Total station | 5 |

Checkpoint ingestion backend: `received=9`, `valid=8`, `invalid=1`, `stored=7`, `readings=14`, `duplicates_handled=1`, `conflicts=0`, `database_errors=0`, `processing_errors=0`. Reconnection backend setelah restart broker sebelumnya dihitung **1,004 detik** dari timestamp log; hasil ini bukan jaminan durasi pemulihan pada kondisi lain.

Restore database pernah dilaporkan menghasilkan 50 pesan, 100 readings, 5 station, serta kecocokan 14 readings remote. Hasil tersebut berasal dari pengujian sebelumnya, **tidak diuji ulang saat pembuatan paket dokumentasi ini**.

[Lihat catatan pengujian](docs/testing.md).

## Berkas proyek

```text
03-Remote-MQTT-Server/
├── README.md
├── README.en.md
├── config/
│   ├── mosquitto.conf.example
│   └── acl.example
├── scripts/
│   └── audit-mosquitto.ps1
└── docs/
    ├── setup.md
    ├── setup.en.md
    ├── testing.md
    ├── testing.en.md
    ├── operations.md
    └── operations.en.md
```

**Konfigurasi di `config/` merupakan contoh dokumentasi yang sengaja belum diaktifkan**, bukan salinan konfigurasi berjalan atau konfigurasi yang telah diverifikasi. Berkas privat (password file, password hash, credential backup, endpoint tunnel aktual, raw log, database dump) tidak disertakan.

## Panduan

- [Setup dan arsitektur keamanan](docs/setup.md)
- [Pengujian, angka checkpoint, dan batasan](docs/testing.md)
- [SOP startup, monitoring, recovery, shutdown, dan backup](docs/operations.md)
- [Contoh konfigurasi Mosquitto](config/mosquitto.conf.example)
- [Contoh ACL](config/acl.example)
- [Skrip pemeriksaan read-only](scripts/audit-mosquitto.ps1)
- [Backend yang sudah dipublikasikan](../../Fixed-Station-Gateway-Backend/README.md)
- [Firmware ESP8266 dengan data dummy](../02-ESP8266-MQTT-Telemetry/README.md)

## Batasan penting

- Pinggy menggunakan **endpoint dinamis**, dan pemulihan tunnel dilakukan **manual**; belum ada auto-recovery tunnel atau alamat publik statis.
- SSH mengenkripsi koneksi **laptop–layanan tunnel**, **tidak menjamin enkripsi end-to-end** dari publisher MQTT ke Mosquitto; publisher menggunakan MQTT TCP tanpa TLS.
- Modem SIM800L, sensor fisik, koneksi seluler independen, dan deployment ke server resmi BRIN belum diuji.
- Pelaksanaan uji sebelumnya tidak membuktikan reliabilitas jangka panjang atau keamanan produksi.
- Mosquitto versi instalasi belum dikonfirmasi. Syntax konfigurasi autentikasi berbeda menurut versi; jangan menerapkan contoh tanpa memeriksa versi dan plugin yang terpasang.

## Catatan Kepemilikan dan Publikasi

Repository ini merupakan portofolio pembelajaran dan pengembangan pribadi selama menjalani program magang di BRIN, bukan repository resmi lembaga. Dokumentasi yang dipublikasikan dibatasi pada materi pribadi.
