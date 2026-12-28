# ESP32-S3 — GDB Fundamental

[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md) · [Learning Hub](../README.md)

**Baseline:** 28 Desember 2026. Technical Note 29 direncanakan dengan judul *Fundamentals of ESP32-S3 Hardware Debugging Using GDB, OpenOCD, and Visual Studio Code*. Ini adalah dokumentasi pembelajaran pribadi, bukan dokumentasi resmi BRIN.

## Tujuan dan konfigurasi

Menguji pengendalian eksekusi, inspeksi simbol dan data pada perangkat fisik dengan native USB JTAG, bukan simulasi. Firmware `gdb_counter` menaikkan `counter`, menghitung `result = counter * 2`, mencetak hasil dan menunda task selama 1 detik.

| Parameter | Baseline aktual |
|---|---|
| ESP32-S3 | QFN56 rev v0.2, dual-core, CPU runtime 160 MHz |
| Flash / PSRAM | 16 MB / 8 MB terdeteksi Esptool; PSRAM tidak diaktifkan atau diuji |
| Flash mode / clock | DIO / 40 MHz |
| ESP-IDF / Esptool | 6.1.1 / 5.7.0 |
| GDB | esp-gdb 17.1_20260402 |
| OpenOCD | 0.12.0-esp32-20260831 |
| VS Code ESP-IDF Extension | 2.3.0 |
| Optimisasi / console | -O0 / USB Serial/JTAG |
| Port lokal | COM12 (contoh pada laptop pengujian) |

## Berkas

- [Firmware dan konfigurasi](project-files/gdb_counter/)
- [Troubleshooting dan batas validasi](verification/troubleshooting.md)
- [Ringkasan bukti pengujian](verification/results.md)
- [Log build, flash dan monitor](verification/terminal-logs/rebuild-flash-monitor.txt)
- [Integritas dan provenance](verification/SHA256SUMS.txt) · [catatan perubahan](verification/provenance.md)

## Reproduksi

1. Instal/aktifkan ESP-IDF 6.1.1 dan toolchain ESP32-S3; buka folder `project-files/gdb_counter` secara langsung di VS Code. Pilih instalasi ESP-IDF lokal dan port USB Serial/JTAG yang aktual. Biarkan extension menghasilkan path Clangd yang sesuai bila diperlukan. Jangan memilih ulang target apabila sudah `esp32s3`: tindakan tersebut dapat menimpa `sdkconfig` dan membersihkan build.
2. Gunakan `sdkconfig` yang tersedia sebagai snapshot konfigurasi teruji. `sdkconfig.defaults` adalah baseline minimal baru, belum diuji regenerasi bersih secara terpisah. Verifikasi target, -O0, DIO, 40 MHz, 16 MB, dan console USB Serial/JTAG. Untuk board lain sesuaikan kapasitas flash berdasarkan `flash-id`.
3. Cadangkan firmware lama jika diperlukan dan simpan secara privat. Flash hanya jika Anda mengizinkan firmware lama ditimpa. Gunakan port yang benar, bukan selalu COM12. Keluar dari monitor dengan Ctrl+].
4. Jalankan build/flash/monitor, lalu OpenOCD pada terminal pertama. Biarkan server berjalan. Pada terminal kedua jalankan GDB dengan ELF dari build yang sama, kemudian perintah GDB berikut.

```powershell
$env:IDF_TARGET = "esp32s3"
idf.py build
idf.py -p COM12 flash
idf.py -p COM12 monitor
```

```powershell
openocd -f board/esp32s3-builtin.cfg
```

```powershell
xtensa-esp32s3-elf-gdb .\build\gdb_counter.elf
```

```gdb
set pagination off
target remote localhost:3333
monitor reset halt
maintenance flush register-cache
set remote hardware-watchpoint-limit 2
thbreak app_main
continue
print counter
print result
```

Setelah breakpoint tercapai, gunakan `next`, `step`, `finish`, `info args`, `info locals`, `backtrace`, `frame`, `print`, `x/8xb &counter`, `set variable counter = 100`, conditional hardware breakpoint dan `watch counter` sesuai konteks program. Lihat [hasil](verification/results.md) untuk urutan dan nilai aktual.

## VS Code GUI

Hentikan GDB CLI (`delete`, `detach`, `quit`) dan OpenOCD lama (Ctrl+C). Jalankan satu instance OpenOCD manual seperti di atas. Pilih konfigurasi **ESP32-S3 Manual OpenOCD**, pasang breakpoint baris 26, lalu F5. Konfigurasi `runOpenOCD: false` dan `initialBreakpoint: ""` merupakan workaround yang terbukti mencapai breakpoint, inspeksi Watch dan stepping. Gunakan toolbar Step Into/Over/Out dan panel Run and Debug. Jangan mulai GDB CLI paralel dengan adapter GUI.

![GUI Step Into](assets/screenshots/01-gui-step-into.webp)
![GUI Step Over](assets/screenshots/02-gui-step-over.webp)
![GUI setelah kembali ke app_main](assets/screenshots/03-gui-return.webp)

## Batas validasi

CLI dan GUI fundamental diuji pada satu board; GUI conditional breakpoint (Step 24), advanced memory, FreeRTOS task analysis, multicore analysis dan ESP32-C3 belum diuji. Akar gangguan OpenOCD otomatis belum terisolasi sepenuhnya. Backup flash berhasil dibaca dan di-hash, tetapi restore belum diuji; backup asli tidak dipublikasikan. Paket portabel ini belum dibangun ulang secara independen setelah sanitasi.
