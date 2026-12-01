# Setup dan Arsitektur Remote MQTT

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](setup.md) · [🇬🇧 English](setup.en.md)

## Tujuan dan lingkungan

Pengembangan ini menggunakan Mosquitto di Windows sebagai MQTT Broker lokal. Python backend mengakses listener lokal dan Pinggy Reverse TCP Tunnel meneruskan koneksi eksternal ke listener kedua. Jangan menafsirkan penggunaan station ID `FS-SIM800L-01` sebagai bukti SIM800L pernah terkoneksi: publisher yang dipakai saat pengujian ini adalah PowerShell dengan dummy data.

## Prasyarat yang tercatat

- Windows, PowerShell, Mosquitto Windows Service, OpenSSH client.
- Backend Python, PostgreSQL, dan Grafana dari [proyek backend](../../../Fixed-Station-Gateway-Backend/README.md).
- Broker dengan listener internal loopback port 1883 dan remote-forwarding loopback port 1884.
- Kredensial dan ACL disimpan privat, bukan dalam repository GitHub.

Audit read-only 1 Desember 2026: Mosquitto service `Running` dan `Automatic`; `mosquitto.conf` ada; `listener 1883` dan `listener 1884` ditemukan. File password/ACL dan directive keamanan **tidak terlihat melalui pola yang diperiksa pada config utama**. Itu **tidak cukup** untuk membuktikan autentikasi tidak ada maupun ada: bisa menggunakan `plugin_load`, `plugin_use`, konfigurasi berbeda, atau mekanisme lain. Audit sebelumnya tidak mengonfirmasi versi broker dan belum meninjau keseluruhan opsi plugin.

## Konfigurasi dan keamanan

1. Identifikasi versi Mosquitto dan config yang dipakai Windows Service dengan aman; jangan membagikan `password_file`, hash, password, atau ACL asli.
2. Pastikan kedua listener hanya bind ke `127.0.0.1` sebelum menghubungkan tunnel, bukan ke semua antarmuka.
3. Pastikan listener 1884 menolak koneksi anonim dan memiliki autentikasi serta aturan publish terbatas pada topik telemetry yang sesuai.
4. Listener 1883 merupakan jalur backend lokal. Akses anonim pada port ini hanya sesuai dengan **loopback**, bukan antarmuka publik.
5. Evaluasi versi sebelum menyiapkan konfigurasi: opsi lama `per_listener_settings/password_file/acl_file` berbeda dengan konfigurasi plugin Mosquitto 2.1+.
6. Uji negatif (tanpa password / user salah / topik tidak diizinkan) dengan cara terkontrol, tanpa mencetak credential ke terminal atau log.

`../config/mosquitto.conf.example` adalah **contoh nonaktif** yang memuat gambaran listener dan sintaks 2.1+; bukan file untuk langsung disalin ke sistem berjalan. `../config/acl.example` memakai username fiktif. Jangan mengubah file sistem Mosquitto berdasarkan contoh tanpa audit aktual dan backup privat.

## Prinsip TCP tunnel

Contoh perintah yang sebelumnya dilaporkan (hanya referensi, **jangan dijalankan saat persiapan GitHub**):

```powershell
ssh -p 443 -o StrictHostKeyChecking=yes -o ServerAliveInterval=30 -R 0:127.0.0.1:1884 tcp@free.pinggy.io
```

- Pastikan SSH host key fingerprint divalidasi sebelum menyetujui koneksi pertama.
- Endpoint publik dan port yang diberikan layanan dapat berubah antar sesi.
- Uji DNS, IPv4, MQTT login, dan ACL hanya dalam lingkungan yang diizinkan.
- Reverse SSH memberi enkripsi pada jalur laptop → Pinggy. Publisher → endpoint publik masih berupa MQTT TCP tanpa TLS dalam eksperimen ini. Jangan menyebutnya koneksi terenkripsi end-to-end.
- Tunnel dihentikan pada akhir sesi; auto-recovery tunnel belum tersedia.

## Menjalankan tanpa mengulang eksperimen

Untuk persiapan dokumentasi GitHub, **tidak perlu menyalakan tunnel, backend, database, atau Grafana**. Jalankan skrip read-only di `../scripts/audit-mosquitto.ps1` jika diperlukan untuk identifikasi versi/plugin. Jangan mengunggah log mentah, endpoint, password file atau backup database.

## Referensi umum

- https://mosquitto.org/man/mosquitto-conf-5.html
- https://www.mosquitto.org/documentation/listeners/per-listener-settings/
- https://mosquitto.org/documentation/plugins/password-file/
- https://mosquitto.org/documentation/plugins/acl-file/
