# Test evidence / Hasil pengujian

28 Desember 2026. Ringkasan ditranskripsi dari log dan screenshot aktual pengguna dalam sesi pembelajaran; bukan hasil menjalankan ulang hardware oleh penyusun paket.

| Eksperimen | Observasi aktual |
|---|---|
| Flash dan monitor setelah recovery | Bootloader/application hash verified; partition table identik, skip; 5/5 iterasi `result=2*counter` |
| CLI hardware breakpoint | app_main:20, `0x4200d5b1`; `counter=0`, `result=0` |
| CLI next | app_main:26; counter 1, result 0 |
| CLI step | calculate:12; value 1; multiplier belum diinisialisasi `-1287651329` |
| CLI next | calculate:13 multiplier 2, kemudian calculate:15 output 2 |
| CLI backtrace | calculate:15 → app_main:26 → main_task:206 |
| CLI finish | return 2, result masih 0; next ke baris 28 menghasilkan result 2 |
| Modifikasi variabel | `set variable counter = 100`; result tetap 2 |
| Memory | 0x3fc9d1a4: `64 00 00 00 02 00 00 00`; dua word `0x00000064 0x00000002`; little-endian |
| Conditional breakpoint | `hbreak gdb_counter.c:28 if counter == 105`; counter 105, result 210 |
| Hardware watchpoint | `watch counter`; old 105, new 106; berhenti baris 26, result 210 |
| GUI manual OpenOCD | Breakpoint baris 26; Step Into calculate:12; value 1; 5 Watch expressions |
| GUI Step Over | calculate:13; multiplier 2 |
| GUI return | app_main:28; counter 1, result 2; local variables di luar scope |

Alamat global `counter=0x3fc9d1a4`, `result=0x3fc9d1a8`, sizeof(counter)=4; alamat juga tampak pada screenshot GUI setelah rebuild. Alamat dapat berubah pada build lain.

CLI excerpt (transkripsi terpilih):

```text
(gdb) set variable counter = 100
(gdb) x/8xb &counter
0x3fc9d1a4 <counter>: 0x64 0x00 0x00 0x00 0x02 0x00 0x00 0x00
(gdb) x/2wx &counter
0x3fc9d1a4 <counter>: 0x00000064 0x00000002
(gdb) hbreak gdb_counter.c:28 if counter == 105
(gdb) continue
(gdb) print counter
$20 = 105
(gdb) print result
$21 = 210
(gdb) watch counter
Hardware watchpoint 3: counter
(gdb) continue
Old value = 105
New value = 106
(gdb) print result
$23 = 210
```

Excerpt hanya ilustrasi bukti terpilih, bukan script lengkap (breakpoint sebelumnya dihapus sebelum `watch`). Screenshot asli terlampir di `../assets/screenshots/`. Full raw CLI transcripts tidak disertakan dalam paket ini; nilai berasal dari percakapan aktual. Bukti build/flash/monitor terbaru tersedia sebagai log yang disanitasi.
