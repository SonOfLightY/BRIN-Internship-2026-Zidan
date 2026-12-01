# SOP Operasional Remote MQTT Server (Prototipe)

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](operations.md) · [🇬🇧 English](operations.en.md)

SOP berikut menjelaskan urutan konseptual yang digunakan saat pengembangan. **Tidak perlu menjalankan ulang layanan saat menyiapkan publikasi GitHub.** Konfigurasi asli dan kredensial tidak disertakan.

## Persiapan

1. Periksa Mosquitto service dan versi broker, serta pastikan file konfigurasi efektif sudah dibackup secara privat.
2. Verifikasi listener `127.0.0.1:1883` untuk backend dan `127.0.0.1:1884` untuk jalur tunnel; jangan expose 1884 langsung ke LAN/Internet.
3. Verifikasi autentikasi dan ACL listener 1884 melalui pengujian negatif sebelum dipakai.
4. Pastikan PostgreSQL dan Grafana siap jika diperlukan pengujian end-to-end, dan data dummy tidak tercampur dengan data sensor nyata.
5. Pastikan SSH host fingerprint cocok dengan nilai tepercaya sebelum membuka tunnel. Jangan gunakan `StrictHostKeyChecking=no`.

## Startup saat eksperimen (bukan instruksi saat ini)

1. Jalankan/validasi Mosquitto dan Python backend subscriber menggunakan prosedur pada project backend.
2. Verifikasi broker lokal dan pembatasan akses sebelum membuat endpoint publik.
3. Buka reverse SSH TCP tunnel hanya selama sesi yang diizinkan; catat endpoint baru **secara privat**.
4. Lakukan satu pengiriman dummy dengan user remote yang diizinkan, periksa backend log terfilter dan jumlah data pada PostgreSQL.
5. Verifikasi perubahan dashboard Grafana. Pastikan `data_type='dummy'` jika sesuai query dashboard yang digunakan.

## Monitoring

- Monitor status tunnel dan koneksi SSH tanpa menampilkan alamat endpoint publik dalam screenshot GitHub.
- Bedakan ack MQTT broker dengan sukses transaksi SQL di backend.
- Pantau invalid JSON, duplicate message, DB error dan MQTT reconnect.
- Saat mempublikasikan hasil, gunakan ringkasan angka hasil, bukan log mentah yang bisa mengandung kredensial atau metadata sensitif.

## Recovery

**Broker restart:** backend sebelumnya pernah kembali terkoneksi secara otomatis; inspeksi ulang langganan MQTT dan konsistensi DB. Jangan menganggap 1,004 detik berlaku untuk semua kondisi.

**Tunnel terputus:** hentikan sesi SSH lama bila perlu, lakukan kembali validasi host key, buat sesi baru, terima hostname/port baru, dan perbarui client secara privat. **Tidak ada automatic tunnel restart** dalam prototipe ini.

**Akun berisiko bocor:** hentikan akses remote, rotasi kredensial di tempat aman, verifikasi password lama ditolak serta baru diterima, periksa ACL dan lakukan backup privat baru. Jangan masukkan password sebagai argumen CLI atau ke Git.

## Shutdown

1. Hentikan publisher uji.
2. Tutup reverse SSH tunnel dan pastikan endpoint publik tidak aktif.
3. Hentikan Python backend secara normal bila tidak dibutuhkan.
4. Jangan menghentikan layanan Mosquitto/PostgreSQL/Grafana yang dipakai aplikasi lain tanpa alasan dan otorisasi.

## Backup dan restore

Sebelumnya backup konfigurasi broker, password/ACL secara privat, PostgreSQL, log dan checksum SHA256 dilaporkan berhasil. Restore ke database uji terpisah di laptop yang sama menghasilkan 50 pesan, 100 readings, 5 stations. Jangan memasukkan backup/dump, password hash, dan raw logs ke repository. Dokumentasi backup bukan jaminan backup bisa dipakai lintas host atau versi.

## Pembatasan keamanan

Reverse SSH tunnel mengenkripsi hop laptop-ke-Pinggy tetapi **bukan** sesi MQTT TCP dari publisher ke endpoint publik. Gunakan TLS end-to-end sebelum deployment operasional; bukan fitur yang telah dilaksanakan di prototipe ini.
