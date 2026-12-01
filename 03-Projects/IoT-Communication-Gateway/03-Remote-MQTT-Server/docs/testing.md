# Pengujian Remote MQTT Server — 1 Desember 2026

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](testing.md) · [🇬🇧 English](testing.en.md)

Angka berikut adalah **hasil yang dilaporkan dari pengujian terdahulu**, bukan hasil tes ulang atau artefak log yang dilampirkan dalam paket GitHub ini. Tidak ada screenshot atau log pengujian baru yang dibuat.

## Skenario yang dilaporkan

| Skenario | Catatan hasil |
|---|---|
| Mosquitto service | Running; startup Automatic pada audit read-only |
| Autentikasi & ACL | Penolakan anonymous dan unauthorized publish pernah dilaporkan; konfigurasi efektif belum diaudit dari file aslinya |
| Reverse TCP forwarding | Menggunakan Pinggy, hostname/port dinamis |
| Publisher dummy via endpoint publik | Diuji dari PowerShell, bukan modem SIM800L |
| Backend → PostgreSQL → Grafana | Pesan remote tersimpan dan divisualisasikan |
| Consecutive/duplicate/invalid JSON | Ditangani sesuai catatan backend sebelumnya |
| Restart broker | Python backend reconnect otomatis, log menunjukkan 1,004 detik pada satu uji |
| Tunnel disconnect | Pemulihan **manual**, endpoint publik baru |
| MQTT password rotation | Password lama ditolak dan baru diterima dalam pengujian sebelumnya |
| Database restore | Restored ke database uji pada **laptop yang sama** |

## Identitas telemetri pengujian

| Parameter | Nilai |
|---|---|
| Station ID | `FS-SIM800L-01` (**simulasi**, tanpa SIM800L fisik) |
| MQTT topic | `fixed-station/FS-SIM800L-01/telemetry` |
| MQTT protocol | 3.1.1 |
| MQTT QoS | 1 |
| Data type | dummy |

## Statistik final backend

| Metrik | Nilai |
|---|---:|
| Received | 9 |
| Valid | 8 |
| Invalid | 1 |
| Stored | 7 |
| Sensor readings | 14 |
| Duplicates handled | 1 |
| Conflicts | 0 |
| Database errors | 0 |
| Processing errors | 0 |

Remote station: sequence 1–7; 7 pesan unik tersimpan; 14 pembacaan sensor; missing 0; duplicate sequence di database 0.

Database keseluruhan pada akhir pengujian: **50 telemetry messages**, **100 sensor readings**, **5 stations**. Restore yang dilaporkan menghasilkan jumlah yang sama serta 14 readings remote sesuai data pengujian. Restore lokal ini bukan bukti restore berhasil ke server BRIN.

## Batas validasi

1. Remote publisher menggunakan PowerShell, bukan koneksi fisik SIM800L atau klien independen di jaringan seluler.
2. MQTT QoS 1/PUBACK tidak membuktikan PostgreSQL storage pada sisi publisher; verifikasi ujung-ke-ujung membutuhkan database/log backend.
3. Timestamp reconnect 1,004 detik hanya satu pengukuran terdahulu, bukan SLA.
4. Manual tunnel recovery tidak berarti auto-recovery sudah diimplementasikan.
5. Audit 1 Desember mendeteksi listener 1883/1884 tetapi belum mengonfirmasi versi, plugin, atau autentikasi/ACL efektif.
6. Raw log dan database privat sengaja tidak disertakan; tidak ada pengujian tambahan dilakukan untuk pembuatan dokumen ini.
7. Tidak ada TLS end-to-end MQTT atau pengujian reliabilitas jangka panjang.
