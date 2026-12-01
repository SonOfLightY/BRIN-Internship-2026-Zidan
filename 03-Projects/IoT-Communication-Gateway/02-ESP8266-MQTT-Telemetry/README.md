# ESP8266 MQTT Telemetry Integration

[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Perangkat:** Wemos D1 Mini (ESP8266)  
**Firmware:** v0.6.0  
**Tanggal pengembangan:** 30 November 2026  
**Status:** Prototipe telemetri dummy yang sebelumnya diuji secara lokal; paket GitHub ini belum dikompilasi ulang.

## Gambaran umum

Firmware ini menggantikan Python Dummy Publisher dengan **Wemos D1 Mini ESP8266** yang mengirim **data sensor simulasi**, bukan pembacaan sensor fisik, melalui Wi-Fi dan MQTT QoS 1. Pesan diterima oleh Mosquitto, diproses oleh backend Python, disimpan ke PostgreSQL, dan ditampilkan di Grafana. Backend tetap berada pada proyek terpisah agar tidak terjadi duplikasi kode.

```mermaid
flowchart LR
  ESP[Wemos D1 Mini ESP8266] -->|Wi-Fi / MQTT QoS 1| MQTT[Mosquitto MQTT Broker]
  MQTT --> PY[Python Backend Subscriber]
  PY --> PG[(PostgreSQL)]
  PG --> GF[Grafana]
```

[Dokumentasi backend yang sudah dipublikasikan](../../Fixed-Station-Gateway-Backend/README.md).

## Implementasi firmware v0.6.0

- Koneksi dan penyambungan ulang Wi-Fi serta MQTT menggunakan kredensial dari `include/secrets.h` (file privat).
- Sinkronisasi NTP dan timestamp ISO 8601 dengan zona waktu `+07:00`.
- Pembuatan JSON telemetry dummy dengan `station_id`, `message_id`, `sequence_number`, jendela waktu 30 detik, dan dua nilai sensor simulasi.
- MQTT 3.1.1 QoS 1 dengan pemantauan `PUBACK` dan mode manual / interval 10 detik / interval 3.600 detik.
- Penyimpanan sequence number melalui LittleFS, file sementara, verifikasi ulang, dan pemulihan nilai valid.
- Antarmuka perintah Serial Monitor 115200 baud.

**Penting:** jendela 30 detik adalah label waktu pesan; firmware **tidak** mengukur lalu merata-ratakan sensor fisik selama 30 detik. `PUBACK` hanya menandakan penerimaan oleh MQTT Broker, bukan bukti data sudah tersimpan di PostgreSQL. Firmware menggunakan `setCleanSession(true)` dan tidak menyediakan antrean offline persisten. Sequence dapat sudah dicadangkan sebelum publish benar-benar berhasil.

## Struktur proyek

```text
02-ESP8266-MQTT-Telemetry/
├── README.md
├── README.en.md
├── platformio.ini
├── .gitignore
├── src/
│   └── main.cpp
├── include/
│   └── secrets.example.h
└── docs/
    ├── testing.md
    └── testing.en.md
```

`include/secrets.h`, `.pio/`, file build, serta kredensial Wi-Fi/MQTT asli **tidak disertakan**.

## Konfigurasi dan menjalankan firmware

1. Buka folder ini di VS Code dengan PlatformIO, pilih environment `d1_mini`.
2. Salin `include/secrets.example.h` menjadi `include/secrets.h` **hanya di komputer sendiri**. Isi SSID, password Wi-Fi, serta username dan password MQTT. Jangan commit `secrets.h`.
3. Dalam `src/main.cpp`, ganti `BROKER_HOST = "192.0.2.1"` menjadi alamat MQTT Broker di jaringanmu. `192.0.2.1` adalah alamat dokumentasi yang **tidak ditujukan untuk koneksi nyata**. Firmware sumber pribadi menggunakan alamat LAN lain yang sengaja tidak dipublikasikan.
4. Sesuaikan `upload_port` dan `monitor_port` pada `platformio.ini` jika USB Serial bukan `COM7`.
5. Pastikan MQTT Broker menerima koneksi pada port 1883 dan akun serta ACL sesuai.
6. Jalankan build dan upload di PlatformIO, kemudian buka Serial Monitor pada **115200 baud**.

```powershell
pio run
pio run -t upload
pio device monitor -b 115200
```

Perintah contoh di atas belum dijalankan ulang dalam proses penyiapan ZIP ini. Jangan menganggap konfigurasi contoh dapat terhubung tanpa penyesuaian.

### Serial commands

| Perintah | Fungsi |
|---|---|
| `p` | Kirim satu pesan dummy |
| `1` | Manual mode |
| `2` | Fast Test: interval 10 detik |
| `3` | Hourly: interval 3.600 detik |
| `s` | Status sistem |
| `h` | Menu bantuan |

## Identitas dan konfigurasi pengujian

| Parameter | Nilai pada firmware |
|---|---|
| Station ID | `FS-ESP8266-01` |
| Client ID | `FS-ESP8266-PUB-01` |
| MQTT topic | `fixed-station/FS-ESP8266-01/telemetry` |
| MQTT QoS | 1 |
| Payload data type | `dummy` |
| `INITIAL_SEQUENCE` | `7` — baseline pengujian sebelumnya, **bukan nilai awal universal** |
| Library MQTT | `bertmelis/espMqttClient@1.7.3` |
| Library JSON | `bblanchon/ArduinoJson@7.4.3` |

## Hasil pengujian terdahulu

Menurut catatan pengujian tanggal **30 November 2026**:

| Indikator | Hasil yang dilaporkan |
|---|---:|
| Urutan sequence ESP8266 | 1–22 |
| Pesan ESP8266 tersimpan | 22 |
| Sensor readings tersimpan | 44 |
| Missing sequence | 0 |
| Duplicate sequence | 0 |

Koneksi Wi-Fi, TCP, NTP, MQTT, `PUBACK`, power cycle, reconnection, integrasi PostgreSQL, dan visualisasi Grafana pernah diuji pada tahap pengembangan. Angka di atas berasal dari **catatan uji sebelumnya**, bukan pengujian ulang terhadap salinan untuk GitHub. Mode Hourly tersedia tetapi **belum diverifikasi melalui satu siklus penuh 3.600 detik**. Nilai `INITIAL_SEQUENCE=7` pada v0.6.0 tidak berarti seluruh sequence 1–22 dibuat oleh satu startup firmware ini.

Lihat [Testing & Limitations](docs/testing.md) untuk rinciannya.

## Batasan dan keselamatan

- Sensor fisik, SIM800L, dan jaringan seluler belum diintegrasikan pada firmware ini.
- Komunikasi menggunakan MQTT TCP biasa; kode belum menerapkan TLS.
- Konfigurasi broker untuk GitHub telah disanitasi; sebelum build dan upload, sesuaikan alamat broker secara lokal.
- Pemulihan Wi-Fi/MQTT tidak sama dengan jaminan pengiriman tepat satu kali atau penyimpanan database.
- Tidak ada tes produksi, uji reliabilitas jangka panjang, maupun pembuktian siklus Hourly penuh.

## Catatan Kepemilikan dan Publikasi

Repository ini merupakan portofolio pembelajaran dan pengembangan pribadi selama menjalani program magang di BRIN, bukan repository resmi lembaga. Dokumentasi yang dipublikasikan dibatasi pada materi pribadi.
