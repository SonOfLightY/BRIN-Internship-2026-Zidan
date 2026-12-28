# Troubleshooting record / Catatan troubleshooting

| Observasi | Tindakan | Hasil dan batas |
|---|---|---|
| `set-target esp32s3` konflik dengan environment `esp32` | Set `$env:IDF_TARGET = "esp32s3"`, konfigurasi ulang | Build S3 berhasil |
| Pemilihan ulang target pada extension membersihkan build dan mengganti sdkconfig | Pulihkan `sdkconfig.old` setelah verifikasi, rebuild dan reflash | Flash 16 MB/40 MHz dan output counter kembali normal |
| F5 menawarkan instance debugger kedua | Cancel; gunakan toolbar debugger | Tidak mengatasi semua gangguan GUI |
| GUI RUNNING, breakpoint tidak tercapai, Pause gagal, `evaluateRequest.frameId is invalid or missing` | Query Tcl `targets` port 6666; kedua CPU running; `halt` menghentikan keduanya | Hardware halt terbukti; daftar `bp` kosong tidak cukup membuktikan penyebab |
| `Bad file descriptor` pada pengelolaan OpenOCD | Hentikan sesi lama dan OpenOCD otomatis; gunakan satu server manual | Workaround berhasil; sebab error tidak terisolasi |
| GUI manual: `runOpenOCD: false`, `initialBreakpoint: ""` | Jalankan `openocd -f board/esp32s3-builtin.cfg`, F5 dengan breakpoint baris 26 | Breakpoint, Watch, Step Into/Over/Out berhasil |
| `freertos_gdb` dan `idf_drivers_gdb` Python extensions tidak ditemukan | Tidak mengubah toolchain pada baseline | Tidak menghambat uji fundamental; investigasi lanjutan belum dilakukan |
| `Attempt to use a type name as an expression` | Tidak mengubah konfigurasi | Stepping selesai, sumber pesan belum pasti |

Peringatan awal FreeRTOS symbols kemudian diikuti deteksi FreeRTOS 10.5.1 pada OpenOCD. Tidak ada klaim perbaikan akar masalah, uji regresi GUI otomatis, atau dukungan produksi. Jangan menjalankan dua instance OpenOCD/GDB terhadap target yang sama.
