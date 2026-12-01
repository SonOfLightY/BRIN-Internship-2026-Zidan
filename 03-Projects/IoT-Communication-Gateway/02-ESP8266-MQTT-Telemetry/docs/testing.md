# Pengujian dan Batasan — ESP8266

[🇮🇩 Bahasa Indonesia](testing.md) · [🇬🇧 English](testing.en.md)  
[Kembali ke README](../README.md)

## Cakupan verifikasi

Ini adalah rangkuman **pengujian yang dilaporkan pada 30 November 2026**, bukan hasil eksekusi firmware saat paket publikasi dibuat. Source yang disertakan adalah firmware v0.6.0. Bukti mentah, log Serial, dan dump PostgreSQL tidak termasuk dalam ZIP review.

| Pemeriksaan | Catatan |
|---|---|
| Koneksi Wi-Fi dan TCP | Pernah diuji |
| Sinkronisasi NTP | Pernah diuji |
| Autentikasi MQTT / QoS 1 / PUBACK | Pernah diuji |
| Pengiriman manual dan berturut-turut | Pernah diuji |
| Pemutusan serta penyambungan ulang Wi-Fi dan Broker | Pernah diuji |
| USB power cycle dan persistensi sequence | Pernah diuji |
| Konsistensi PostgreSQL dan visualisasi Grafana | Pernah diuji |
| Pengiriman Hourly dalam satu siklus 3.600 detik | **Belum diverifikasi** |
| Sensor fisik / modem SIM800L / seluler | **Belum diuji** |

**Hasil checkpoint:** 22 pesan ESP8266, 44 sensor readings, urutan 1–22, missing 0, duplicate 0. Total database sesudah integrasi dilaporkan 43 pesan, 86 sensor readings, 4 station.

## Catatan engineering

- Firmware menggunakan `INITIAL_SEQUENCE = 7`; itu adalah nilai penyesuaian untuk state uji lama, bukan default untuk instalasi baru.
- `mqttClient.publish()` dan `PUBACK` mencerminkan status komunikasi dengan broker saja. Periksa PostgreSQL secara terpisah untuk konfirmasi ingestion.
- Ketika publish dimulai, sequence disimpan sebelum permintaan MQTT dikirim; kegagalan publish dapat menghasilkan nomor yang tidak digunakan.
- Saat `PUBACK` timeout atau terjadi pemutusan ketika menunggu ACK, mode otomatis dijeda. Firmware tidak menyimpan antrean offline tahan-restart atau melaksanakan application-level acknowledgement.
- `setCleanSession(true)` berarti ini bukan konfigurasi MQTT persistent session di broker.
- Waktu 30 detik adalah **metadata window**, bukan durasi sampling sensor sebenarnya.
- Nilai broker publikasi yang telah disanitasi harus diganti sebelum pengujian ulang.

## Verifikasi yang disarankan sebelum publikasi source final

1. Build firmware melalui PlatformIO sesuai versi `platformio.ini`.
2. Pastikan `include/secrets.h`, `.pio/`, dan file kredensial tidak masuk Git staging.
3. Verifikasi broker lokal/ACL/port sesuai environment dan cocokkan payload dengan backend.
4. Jika melakukan uji ulang, lampirkan bukti Serial, SQL query atau screenshot asli yang telah disanitasi.
