# IoT Communication Gateway — Dummy Data Prototype

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Pengembangan:** November–1 Desember 2026  
**Lingkup:** Portofolio pengembangan pribadi selama magang di BRIN (PRE / OREI, KST Serpong).  
**Status:** Prototipe telemetri berbasis data dummy; bukan implementasi Fixed Station produksi.

## Gambaran umum

Proyek ini mencatat empat tahap pengembangan komunikasi dan pemantauan telemetri IoT. Tahap pertama menggunakan laptop sebagai **publisher dummy** sekaligus server lokal. Tahap kedua mengganti publisher Python dengan **Wemos D1 Mini ESP8266** yang mengirim nilai sensor simulasi melalui Wi-Fi. Tahap ketiga menguji akses ke broker Mosquitto di laptop melalui **Pinggy Reverse TCP Tunnel** dengan publisher PowerShell dan dummy data. Tahap keempat, pada siang 1 Desember 2026, menguji pengiriman **data dummy menggunakan modem SIM800L fisik milik rekan tim melalui jaringan seluler** ke backend yang sama.

Keempat tahap berbagi komponen backend Python, PostgreSQL, dan Grafana. Source backend disimpan hanya pada proyek [Fixed Station Gateway Backend](../Fixed-Station-Gateway-Backend/README.md), tidak disalin ke setiap tahap.

## Tahapan pengembangan

| Tahap | Periode | Ringkasan | Dokumentasi |
|---|---|---|---|
| 01 — IoT Backend Development (Dummy Data) | Hingga 26 Nov 2026 | Python dummy publisher → Mosquitto → Python subscriber → PostgreSQL → Grafana | [Tahap 01](01-IoT-Backend-Development/README.md) |
| 02 — ESP8266 MQTT Telemetry Integration | 30 Nov 2026 | Wemos D1 Mini, Wi-Fi, NTP, MQTT QoS 1, LittleFS; sensor tetap dummy | [Tahap 02](02-ESP8266-MQTT-Telemetry/README.md) |
| 03 — Remote MQTT Server Development (Dummy Data) | 1 Des 2026 (pagi) | Mosquitto Windows Service, listener autentikasi, Pinggy tunnel, pengiriman dummy dari PowerShell | [Tahap 03](03-Remote-MQTT-Server/README.md) |
| 04 — SIM800L Cellular MQTT Integration (Dummy Data) | 1 Des 2026 (siang) | Modem SIM800L fisik milik rekan tim mengirim data dummy melalui jaringan seluler menuju backend yang sama | [Tahap 04](README.md#sim800l-cellular-mqtt) |

## Arsitektur keseluruhan

```mermaid
flowchart LR
    A[Python Dummy Publisher] --> M[Local Mosquitto MQTT Broker]
    E[Wemos D1 Mini ESP8266<br/>Simulated readings] -->|Wi-Fi / MQTT QoS 1| M
    R[PowerShell Dummy Publisher] -->|Internet / MQTT TCP| T[Pinggy Reverse TCP Tunnel]
    L[Physical SIM800L / Dummy telemetry] -->|GPRS / Internet / MQTT QoS 1| T
    T -->|Forward to authenticated listener| M
    M --> S[Python Backend Subscriber]
    S -->|Validated writes| P[(PostgreSQL)]
    P -->|Read-only queries| G[Grafana Dashboard]
```

Diagram menggabungkan **empat konfigurasi pengujian pada tahap yang berbeda**, bukan bukti bahwa seluruh publisher beroperasi secara bersamaan. Pada sesi remote, tunnel meneruskan koneksi ke listener Mosquitto terautentikasi `127.0.0.1:1884`, sedangkan subscriber Python terhubung ke listener lokal `127.0.0.1:1883`. Endpoint Pinggy bersifat dinamis dan dioperasikan secara manual. Koneksi MQTT dari publisher ke endpoint publik belum menggunakan TLS end-to-end.

## Teknologi

Python 3, Paho MQTT, Eclipse Mosquitto, MQTT v3.1.1 QoS 1, PostgreSQL, Grafana, PowerShell, Windows; Wemos D1 Mini ESP8266 dengan PlatformIO, Arduino Framework, `espMqttClient`, ArduinoJson, dan LittleFS; OpenSSH serta Pinggy untuk pengujian akses jarak jauh.

## Hasil pengujian yang dilaporkan

| Checkpoint | Pesan telemetri total di database | Sensor readings total | Jumlah station |
|---|---:|---:|---:|
| Backend lokal (hingga 26 Nov 2026) | 21 | 42 | 3 |
| Setelah ESP8266 (30 Nov 2026) | 43 | 86 | 4 |
| Setelah pengujian remote PowerShell (1 Des 2026 pagi) | 50 | 100 | 5 |
| Setelah pengujian SIM800L fisik (1 Des 2026 siang) | 69 | 138 | 5 |

Pada tahap ESP8266, dilaporkan **22 pesan** dan **44 sensor readings** untuk station `FS-ESP8266-01`, dengan missing/duplicate sequence **0** pada pemeriksaan akhir. Tahap remote **PowerShell pagi** menambahkan **7 pesan unik** dan **14 sensor readings** untuk station `FS-SIM800L-01` (identitas simulasi, **belum menggunakan modem fisik**). Tahap **SIM800L fisik siang** menambahkan **19 pesan** dan **38 sensor readings** pada station yang sama. Kedua sesi dibedakan melalui format `message_id`, bukan hanya `station_id`.

Angka tersebut berasal dari catatan pengujian pada masing-masing checkpoint, **bukan pengujian ulang pada file paket GitHub**. Backup/restore database **50/100/5** dilakukan sebelum sesi SIM800L fisik; backup final setelah checkpoint **69/138/5** belum terkonfirmasi. Bukti dan keterbatasan tiap tahap dijelaskan pada dokumentasi proyek terkait.

<a id="sim800l-cellular-mqtt"></a>
## Tahap 04 — SIM800L Cellular MQTT Integration (Dummy Data)

**Waktu pengujian:** 1 Desember 2026, siang. Modem SIM800L fisik yang digunakan merupakan perangkat **milik rekan tim**; firmware dan wiring modem bukan source code yang dipublikasikan di sini. Data sensor tetap **dummy**, bukan hasil pembacaan sensor aktual.

**Alur yang dilaporkan:** SIM800L → GPRS/Internet → Pinggy Reverse TCP Tunnel → Mosquitto (listener `1884`, autentikasi) → Python subscriber (listener lokal `1883`) → PostgreSQL → Grafana. MQTT v3.1.1, QoS 1, topic `fixed-station/FS-SIM800L-01/telemetry`, `schema_version = 1.0`, `data_type = dummy`, `position = null`, dengan dua sensor simulasi per pesan.

| Hasil sesi SIM800L fisik | Nilai |
|---|---:|
| Received / Valid / Invalid | 27 / 21 / 6 |
| Stored / Sensor readings | 19 / 38 |
| Duplicates / Conflicts | 0 / 2 |
| Database errors / Processing errors | 0 / 0 |
| Sequence tersimpan | 1–19 (19 unik) |
| Missing / duplicate sequence di subset fisik | 0 / 0 |

Dua konflik melibatkan `FS-SIM800L-01-000001` dan `FS-SIM800L-01-000002`: ID pesan sama tetapi konten berbeda, sehingga backend menolak penulisan yang bertentangan. Penyebab penggunaan ulang ID pada firmware modem belum dipastikan. Sebagian pesan uji awal bukan JSON valid; **19 tersimpan bukan berarti 100% percobaan berhasil**. Subset fisik dibedakan dari pesan PowerShell pagi menggunakan pola `message_id` `^FS-SIM800L-01-[0-9]{6}$`.

Dashboard Grafana pada sesi tersebut menunjukkan latest sequence **19**, sensor dummy **15,25%** dan **80,50 °C**, serta total **26 pesan station** (7 PowerShell pagi + 19 SIM800L fisik). Delivery delay sequence 19 adalah **250,776 detik**, sedangkan pemrosesan backend setelah penerimaan sekitar **74 ms**. Delivery delay adalah selisih `received_at - window_end`, **bukan pengukuran murni latensi jaringan seluler**; sumber timestamp modem belum dipastikan.

**Batas validasi:** keberhasilan ini membuktikan alur komunikasi modem fisik milik rekan tim hingga database dan Grafana dalam skenario pengujian tersebut. Ini **bukan** pengujian PCB [SIM800L Gateway Carrier Board V0.2](../SIM800L-Gateway-Carrier-Board/README.md), ESP32-S3 utama, sensor fisik, TLS end-to-end, antrean offline persisten, atau reliabilitas jangka panjang. MQTT `PUBACK` tidak sama dengan Application ACK setelah PostgreSQL commit.

**Referensi pendukung:** *Technical Notes — IoT Communication Gateway: ESP8266 & Cellular MQTT Integration (Dummy Data)* (revisi), **Bab 3: SIM800L Cellular MQTT Integration**. Dokumen lengkap tidak disertakan dalam repository ini.

## Struktur repository

```text
03-Projects/
├── Fixed-Station-Gateway-Backend/         # Source backend yang sudah ada
└── IoT-Communication-Gateway/
    ├── README.md
    ├── README.en.md
    ├── 01-IoT-Backend-Development/       # Ringkasan + tautan, tanpa duplikasi source
    ├── 02-ESP8266-MQTT-Telemetry/        # Firmware ESP8266 dan catatan pengujian
    └── 03-Remote-MQTT-Server/            # Dokumentasi sesi PowerShell pagi; tahap 04 di README ini
```

## Status dan batasan

- Backend lokal sudah dikembangkan dan pernah diuji menggunakan data dummy, tetapi arsip backend belum menyertakan SQL schema/migration yang ditinjau untuk inisialisasi database kosong.
- Firmware ESP8266 v0.6.0 pernah diuji pada perangkat Wemos D1 Mini; **salinan GitHub yang alamat brokernya disanitasi belum dikompilasi atau diuji ulang**. Mode hourly belum diuji satu siklus penuh.
- Remote MQTT Server pernah diuji melalui publisher **PowerShell** dan Pinggy. Audit konfigurasi terbaru baru mengonfirmasi keberadaan listener, bukan secara independen membuktikan konfigurasi autentikasi/ACL yang aktif. Contoh konfigurasi GitHub adalah materi baru yang belum diterapkan atau diuji ulang.
- MQTT `PUBACK` menandakan penerimaan oleh broker, bukan konfirmasi penyimpanan PostgreSQL.
- Pengujian SIM800L fisik melalui jaringan seluler **telah dilaporkan untuk sesi terpisah pada Tahap 04** menggunakan modem rekan tim dan data dummy; ini tidak memvalidasi PCB carrier V0.2 atau firmware modem milik rekan tim.
- **Belum dibuktikan:** sensor fisik, gateway ESP32 terintegrasi, TLS MQTT untuk endpoint publik, antrean offline persisten, pemulihan otomatis tunnel, maupun deployment ke server BRIN.

## Navigasi

- [01 — Backend Development](01-IoT-Backend-Development/README.md)
- [02 — ESP8266 MQTT Telemetry](02-ESP8266-MQTT-Telemetry/README.md)
- [03 — Remote MQTT Server (PowerShell, pagi)](03-Remote-MQTT-Server/README.md)
- [04 — SIM800L Cellular MQTT (modem fisik, siang)](README.md#sim800l-cellular-mqtt)
- [Source backend dan dokumentasi rinci](../Fixed-Station-Gateway-Backend/README.md)
- [Kembali ke Engineering Projects](../README.md)

## Catatan Kepemilikan dan Publikasi

Repository ini merupakan portofolio pembelajaran dan pengembangan pribadi selama menjalani program magang di BRIN, bukan repository resmi lembaga. Dokumentasi yang dipublikasikan dibatasi pada materi pribadi.
