# 01 — IoT Backend Development (Dummy Data)

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Checkpoint:** 26 November 2026  
**Status:** Implementasi backend lokal dengan publisher Python dan data sensor dummy.

## Ringkasan

Tahap pertama membangun alur pengiriman, validasi, penyimpanan, dan visualisasi telemetri menggunakan laptop sebagai publisher simulasi dan server lokal.

```mermaid
flowchart LR
    A[Python Dummy Publisher] -->|MQTT QoS 1| B[Mosquitto]
    B --> C[Python Backend Subscriber]
    C --> D[(PostgreSQL)]
    D --> E[Grafana]
```

Fitur yang dikembangkan meliputi validasi JSON/topic/timestamp, identitas pesan unik, nomor urut persisten, pengendalian duplikasi dan konflik, retry database, manual MQTT acknowledgement, logging, tiga mode publisher (manual, 10 detik, 3.600 detik), serta dashboard Grafana 12 panel.

Menurut catatan checkpoint awal, database memiliki **21 pesan telemetri, 42 sensor readings, dan 3 station**. Data tersebut adalah hasil simulasi; tidak ada sensor fisik atau SIM800L pada tahap ini.

## Lokasi source code

**Source code asli proyek backend tidak disalin ke folder ini.** Silakan gunakan proyek yang sudah dipublikasikan:

- [Fixed Station Gateway Backend — README Indonesia](../../Fixed-Station-Gateway-Backend/README.md)
- [Panduan penyiapan backend](../../Fixed-Station-Gateway-Backend/docs/setup.md)
- [Arsitektur dan siklus pesan](../../Fixed-Station-Gateway-Backend/docs/architecture.md)
- [Pengujian dan batasan](../../Fixed-Station-Gateway-Backend/docs/testing.md)
- [Dashboard Grafana](../../Fixed-Station-Gateway-Backend/grafana/dashboards/fixed_station_monitoring.json)

Dokumentasi backend merujuk pada implementasi yang tersedia di repository. Beberapa file dapat merefleksikan perbaikan setelah checkpoint awal; folder ini **tidak mengklaim sebagai snapshot historis source tanggal 26 November**.

## Hubungan dengan tahap selanjutnya

- [ESP8266 MQTT Telemetry Integration](../02-ESP8266-MQTT-Telemetry/README.md) mengganti Python dummy publisher dengan Wemos D1 Mini, tetapi data sensor tetap simulasi.
- [Remote MQTT Server Development](../03-Remote-MQTT-Server/README.md) menguji akses broker dari endpoint publik sementara melalui Pinggy.
- [Kembali ke ringkasan IoT Communication Gateway](../README.md).

## Catatan Kepemilikan dan Publikasi

Repository ini merupakan portofolio pembelajaran dan pengembangan pribadi selama menjalani program magang di BRIN, bukan repository resmi lembaga. Dokumentasi yang dipublikasikan dibatasi pada materi pribadi.
