# IoT Communication Gateway — Dummy Data Prototype

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Pengembangan:** November–1 Desember 2026  
**Lingkup:** Portofolio pengembangan pribadi selama magang di BRIN (PRE / OREI, KST Serpong).  
**Status:** Prototipe telemetri berbasis data dummy; bukan implementasi Fixed Station produksi.

## Gambaran umum

Proyek ini mencatat tiga tahap pengembangan komunikasi dan pemantauan telemetri IoT. Tahap pertama menggunakan laptop sebagai **publisher dummy** sekaligus server lokal. Tahap kedua mengganti publisher Python dengan **Wemos D1 Mini ESP8266** yang mengirim nilai sensor simulasi melalui Wi-Fi. Tahap ketiga menguji akses ke broker Mosquitto di laptop melalui **Pinggy Reverse TCP Tunnel** dengan publisher PowerShell dan dummy data.

Ketiga tahap berbagi komponen backend Python, PostgreSQL, dan Grafana. Source backend disimpan hanya pada proyek [Fixed Station Gateway Backend](../Fixed-Station-Gateway-Backend/README.md), tidak disalin ke setiap tahap.

## Tahapan pengembangan

| Tahap | Periode | Ringkasan | Dokumentasi |
|---|---|---|---|
| 01 — IoT Backend Development (Dummy Data) | Hingga 26 Nov 2026 | Python dummy publisher → Mosquitto → Python subscriber → PostgreSQL → Grafana | [Tahap 01](01-IoT-Backend-Development/README.md) |
| 02 — ESP8266 MQTT Telemetry Integration | 30 Nov 2026 | Wemos D1 Mini, Wi-Fi, NTP, MQTT QoS 1, LittleFS; sensor tetap dummy | [Tahap 02](02-ESP8266-MQTT-Telemetry/README.md) |
| 03 — Remote MQTT Server Development (Dummy Data) | 1 Des 2026 | Mosquitto Windows Service, listener autentikasi, Pinggy tunnel, pengiriman dummy dari PowerShell | [Tahap 03](03-Remote-MQTT-Server/README.md) |

## Arsitektur keseluruhan

```mermaid
flowchart LR
    A[Python Dummy Publisher] --> M[Local Mosquitto MQTT Broker]
    E[Wemos D1 Mini ESP8266<br/>Simulated readings] -->|Wi-Fi / MQTT QoS 1| M
    R[PowerShell Dummy Publisher] -->|Internet / MQTT TCP| T[Pinggy Reverse TCP Tunnel]
    T -->|Forward to authenticated listener| M
    M --> S[Python Backend Subscriber]
    S -->|Validated writes| P[(PostgreSQL)]
    P -->|Read-only queries| G[Grafana Dashboard]
```

Diagram menggabungkan **tiga konfigurasi pengujian pada tahap yang berbeda**, bukan bukti bahwa ketiga publisher beroperasi secara bersamaan. Dalam pengujian remote, endpoint Pinggy bersifat dinamis dan dioperasikan secara manual. MQTT dari publisher ke endpoint publik belum menggunakan TLS.

## Teknologi

Python 3, Paho MQTT, Eclipse Mosquitto, MQTT v3.1.1 QoS 1, PostgreSQL, Grafana, PowerShell, Windows; Wemos D1 Mini ESP8266 dengan PlatformIO, Arduino Framework, `espMqttClient`, ArduinoJson, dan LittleFS; OpenSSH serta Pinggy untuk pengujian akses jarak jauh.

## Hasil pengujian yang dilaporkan

| Checkpoint | Pesan telemetri total di database | Sensor readings total | Jumlah station |
|---|---:|---:|---:|
| Backend lokal (hingga 26 Nov 2026) | 21 | 42 | 3 |
| Setelah ESP8266 (30 Nov 2026) | 43 | 86 | 4 |
| Setelah pengujian remote (1 Des 2026) | 50 | 100 | 5 |

Pada tahap ESP8266, dilaporkan **22 pesan** dan **44 sensor readings** untuk station `FS-ESP8266-01`, dengan missing/duplicate sequence **0** pada pemeriksaan akhir. Tahap remote menambahkan **7 pesan unik** dan **14 sensor readings** untuk station `FS-SIM800L-01`, dengan missing/duplicate sequence database **0**. Nama station remote adalah identitas pesan simulasi; **tidak membuktikan bahwa modem SIM800L telah digunakan**.

Angka tersebut berasal dari catatan pengujian pada masing-masing checkpoint, **bukan pengujian ulang pada file paket GitHub**. Bukti dan keterbatasan tiap tahap dijelaskan pada dokumentasi proyek terkait.

## Struktur repository

```text
03-Projects/
├── Fixed-Station-Gateway-Backend/         # Source backend yang sudah ada
└── IoT-Communication-Gateway/
    ├── README.md
    ├── README.en.md
    ├── 01-IoT-Backend-Development/       # Ringkasan + tautan, tanpa duplikasi source
    ├── 02-ESP8266-MQTT-Telemetry/        # Firmware ESP8266 dan catatan pengujian
    └── 03-Remote-MQTT-Server/            # Dokumentasi tunnel dan contoh konfigurasi
```

## Status dan batasan

- Backend lokal sudah dikembangkan dan pernah diuji menggunakan data dummy, tetapi arsip backend belum menyertakan SQL schema/migration yang ditinjau untuk inisialisasi database kosong.
- Firmware ESP8266 v0.6.0 pernah diuji pada perangkat Wemos D1 Mini; **salinan GitHub yang alamat brokernya disanitasi belum dikompilasi atau diuji ulang**. Mode hourly belum diuji satu siklus penuh.
- Remote MQTT Server pernah diuji melalui publisher **PowerShell** dan Pinggy. Audit konfigurasi terbaru baru mengonfirmasi keberadaan listener, bukan secara independen membuktikan konfigurasi autentikasi/ACL yang aktif. Contoh konfigurasi GitHub adalah materi baru yang belum diterapkan atau diuji ulang.
- MQTT `PUBACK` menandakan penerimaan oleh broker, bukan konfirmasi penyimpanan PostgreSQL.
- **Belum ada** pengujian sensor fisik, modem SIM800L melalui jaringan seluler, gateway ESP32 terintegrasi, TLS MQTT untuk endpoint publik, antrean offline persisten, pemulihan otomatis tunnel, maupun deployment ke server BRIN.

## Navigasi

- [01 — Backend Development](01-IoT-Backend-Development/README.md)
- [02 — ESP8266 MQTT Telemetry](02-ESP8266-MQTT-Telemetry/README.md)
- [03 — Remote MQTT Server](03-Remote-MQTT-Server/README.md)
- [Source backend dan dokumentasi rinci](../Fixed-Station-Gateway-Backend/README.md)
- [Kembali ke Engineering Projects](../README.md)

## Catatan Kepemilikan dan Publikasi

Repository ini merupakan portofolio pembelajaran dan pengembangan pribadi selama menjalani program magang di BRIN, bukan repository resmi lembaga. Dokumentasi yang dipublikasikan dibatasi pada materi pribadi.
