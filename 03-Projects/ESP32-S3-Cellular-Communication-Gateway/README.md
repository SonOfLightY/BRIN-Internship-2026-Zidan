# ESP32-S3 Cellular Communication Gateway

**Bahasa:** **Bahasa Indonesia** | [English](README.en.md)

**Versi hardware:** V0.3  
**Status:** Prototipe pra-fabrikasi; siap untuk evaluasi desain, **belum dirilis untuk manufaktur**  
**Perangkat lunak desain:** KiCad 10  
**Repository:** bagian dari portofolio magang pribadi yang bersifat publik. Proyek ini merupakan prototipe hardware eksperimental, bukan produk resmi BRIN.

![Pratinjau 3D sisi depan PCB ESP32-S3 Cellular Communication Gateway V0.3](docs/images/pcb-3d-front.webp)

## Gambaran Umum

PCB carrier dua lapis ini merupakan platform gateway eksperimental untuk mempelajari pengendalian ESP32-S3, komunikasi seluler SIM800L EVB V2.2, pengaturan daya menggunakan sakelar elektronik, akses diagnostik, dan antarmuka OLED. Proyek ditujukan untuk evaluasi desain, debugging, serta pengembangan laboratorium selanjutnya. PCB belum difabrikasi ataupun divalidasi melalui pengujian fisik.

File KiCad pada folder [`hardware/`](hardware/) merupakan **salinan dari rancangan yang telah diberikan**. Schematic dan PCB tidak di-routing ulang, tidak diberi anotasi ulang, dan tidak diubah koneksi listriknya. Path library disesuaikan menjadi relatif terhadap proyek **pada salinan**, untuk mendukung portabilitas.

## Tujuan Perancangan

- Menyediakan carrier untuk modul ESP32-S3 DevKitC-1, SIM800L EVB V2.2, dan OLED SSD1306 I²C 0,96 inci yang dapat dilepas.
- Menyediakan jalur input 5 V dengan fuse, proteksi polaritas terbalik, dan sakelar utama.
- Mendukung pengendalian suplai modem melalui GPIO serta pemantauan tegangan suplai modem.
- Menyediakan jalur UART melalui jumper yang dapat dilepas, konektor UART tambahan, serta test point.
- Menampilkan indikator power, network, data, dan error, dilengkapi tombol navigasi halaman OLED.

## Arsitektur Hardware

```mermaid
flowchart LR
  P[Kandidat suplai eksternal 5 V] --> F[Fuse dan proteksi polaritas]
  F --> SW[Sakelar daya utama]
  SW --> ESP[ESP32-S3 DevKitC-1 melalui JP1]
  SW --> MOS[Pengendali daya modem Q2]
  MOS --> SIM[SIM800L EVB V2.2]
  ESP <-->|UART melalui JP2 / JP3| SIM
  ESP --> OLED[OLED SSD1306 melalui I2C]
  ESP --> LED[LED network / data / error]
  ESP --> DIAG[UART eksternal dan test point]
```

Diagram ini menggambarkan **koneksi yang direncanakan dalam schematic**, bukan bukti bahwa rangkaian telah beroperasi dan tervalidasi. LED indikator input daya memiliki sumber suplai terpisah dari indikator yang dikendalikan GPIO.

## Schematic Keseluruhan dan Blok Rangkaian

Gambar di bawah merupakan **screenshot schematic KiCad V0.3**, bukan foto hardware yang sudah dirakit maupun bukti validasi listrik. Klik gambar untuk melihatnya dalam ukuran lebih besar.

### Schematic lengkap

![Schematic keseluruhan ESP32-S3 Cellular Communication Gateway V0.3](docs/images/schematic-overview.png)

### Detail tiap blok schematic

| Input daya dan proteksi | Suplai daya ESP32-S3 |
|---|---|
| [![Schematic input daya dan proteksi](docs/images/schematic-power-input-protection.png)](docs/images/schematic-power-input-protection.png) | [![Schematic suplai daya ESP32-S3](docs/images/schematic-esp32-power-supply.png)](docs/images/schematic-esp32-power-supply.png) |

| ESP32-S3 dan pemetaan GPIO | Manajemen daya modem SIM800L |
|---|---|
| [![Schematic pengendali ESP32-S3](docs/images/schematic-esp32-controller.png)](docs/images/schematic-esp32-controller.png) | [![Schematic manajemen daya SIM800L](docs/images/schematic-modem-power-management.png)](docs/images/schematic-modem-power-management.png) |

| Antarmuka seluler SIM800L dan UART | Antarmuka OLED dan tombol |
|---|---|
| [![Schematic UART SIM800L](docs/images/schematic-cellular-interface.png)](docs/images/schematic-cellular-interface.png) | [![Schematic OLED dan tombol](docs/images/schematic-oled-user-interface.png)](docs/images/schematic-oled-user-interface.png) |

| Indikator LED | UART eksternal dan test point diagnostik |
|---|---|
| [![Schematic indikator LED](docs/images/schematic-status-leds.png)](docs/images/schematic-status-leds.png) | [![Schematic ekspansi dan diagnostik](docs/images/schematic-expansion-diagnostics.png)](docs/images/schematic-expansion-diagnostics.png) |

Kesembilan screenshot tersebut juga dicatat pada [inventaris gambar](docs/image-inventory.md). File desain yang dapat diedit tersedia pada folder [`hardware/`](hardware/). **ERC/DRC final dan verifikasi custom library masih tertunda.**

## Fitur dan Spesifikasi Listrik

| Komponen | Baseline rancangan |
|---|---|
| Pengendali utama | Carrier ESP32-S3 DevKitC-1, modul dapat dilepas |
| Modul komunikasi seluler | Carrier SIM800L EVB V2.2, modul dapat dilepas |
| Input | Kandidat suplai eksternal **5 V / 4 A**; belum dinyatakan memenuhi persyaratan hardware |
| Proteksi input | Fuse F1, rangkaian proteksi polaritas MOSFET Q1, sakelar utama SW1 |
| Pengendali daya modem | MOSFET Q2 dengan rangkaian penggerak gerbang Q3 (2N3904) |
| Kapasitor modem | C3 3300 µF / 10 V dan decoupling 100 nF |
| Decoupling suplai ESP32 | C1 47 µF / 16 V dan C2 100 nF |
| Pemantauan tegangan | Pembagi tegangan R5 20 kΩ / R6 10 kΩ; input ADC GPIO5 |
| Display dan antarmuka pengguna | OLED I²C SSD1306 0,96 inci, tombol halaman, empat LED |
| Ekspansi | UART eksternal J4, jumper isolasi UART modem JP2/JP3 |
| Akses diagnostik | TP1–TP9 |
| Ukuran PCB | 120 mm × 90 mm |
| Spesifikasi PCB | FR4 dua lapis; ketebalan nominal 1,6 mm dan tembaga 35 µm per lapis dalam konfigurasi KiCad |
| Fitur mekanis | Empat lubang pemasangan utama M3 dan lubang pemasangan khusus komponen |

Nilai-nilai tersebut merupakan **hasil perancangan**, bukan persetujuan pembelian komponen maupun pengujian power-on. Lihat [spesifikasi hardware](docs/hardware-specifications.md) dan [catatan evaluasi desain](docs/design-review.md).

## Pemetaan GPIO

| GPIO ESP32-S3 | Sinyal / fungsi yang direncanakan |
|---|---|
| 4 | `MODEM_PWR_EN` — kendali suplai modem |
| 5 | `MODEM_VSENSE` — pembagi tegangan suplai modem |
| 8 | `OLED_SDA` |
| 9 | `OLED_SCL` |
| 10 | `OLED_BTN` |
| 11 | `LED_NET` |
| 12 | `LED_DATA` |
| 13 | `LED_ERR` |
| 15 | `EXT_UART_TX` |
| 16 | `EXT_UART_RX` |
| 17 | `MODEM_UART_TX` (JP2) |
| 18 | `MODEM_UART_RX` (JP3) |

**Arah komunikasi UART dan kompatibilitas level listrik masih harus diverifikasi pada modul SIM800L EVB V2.2 yang digunakan.** Nama net di atas bukan bukti pemetaan pin konektor fisik modul.

## Layout PCB dan Pratinjau 3D

![Layout PCB dengan routing, copper zone, dan silkscreen](docs/images/pcb-layout.webp)

| PCB sisi depan | PCB sisi belakang |
|---|---|
| ![Pratinjau PCB depan](docs/images/pcb-3d-front.webp) | ![Pratinjau PCB belakang](docs/images/pcb-3d-back.webp) |

File layout saat ini berisi 46 footprint, 187 segmen routing, 15 via, empat copper zone daya MOSFET, dua ground zone, dan satu antenna keepout. Angka ini merupakan hasil pembacaan struktur file; **ERC/DRC final belum dijalankan ulang untuk paket ini**. Gambar 3D merupakan representasi KiCad, bukan foto perakitan atau bukti kecocokan dimensi mekanis.

Untuk daftar lengkap gambar schematic dan setiap blok rangkaian, lihat [inventaris gambar](docs/image-inventory.md).

## Struktur Repository Proyek

```text
ESP32-S3-Cellular-Communication-Gateway/
├── hardware/
│   ├── ESP32-S3-Cellular-Communication-Gateway.kicad_pro
│   ├── ESP32-S3-Cellular-Communication-Gateway.kicad_sch
│   ├── ESP32-S3-Cellular-Communication-Gateway.kicad_pcb
│   ├── fp-lib-table
│   ├── sym-lib-table
│   └── libraries/
│       ├── BRIN_Custom.kicad_sym
│       └── BRIN_Custom.pretty/       # empat footprint custom
├── docs/
│   ├── images/
│   ├── image-inventory.md
│   ├── hardware-specifications.md
│   ├── design-review.md
│   ├── validation-checklist.md
│   └── source-integrity.md
├── CHANGELOG.md
├── README.md
├── README.en.md
└── .gitignore
```

## Membuka Proyek di KiCad

1. Unduh atau clone repository tanpa memindahkan file proyek secara terpisah dari folder `hardware/`.
2. Pada **KiCad 10**, buka `hardware/ESP32-S3-Cellular-Communication-Gateway.kicad_pro`.
3. Pastikan **Footprint Libraries** dan **Symbol Libraries** menampilkan `BRIN_Custom`, dengan path relatif `${KIPRJMOD}`.
4. Buka schematic dan PCB. Periksa resolusi simbol dan footprint custom, model terkait, serta hasil ERC/DRC. **Jangan** menjalankan update otomatis dari library atau refill zone sebelum salinan desain diperiksa.
5. Bandingkan rancangan dengan screenshot yang tersedia dan verifikasi orientasi pin serta ukuran mekanis terhadap modul fisik.

Library standar KiCad dan aset 3D perlu tersedia pada komputer pengguna. Library simbol custom **dipulihkan dari definisi simbol yang tertanam di schematic**, bukan dari file library asli. Proyek dalam paket ini belum diuji pembukaannya melalui KiCad GUI/CLI, dan ERC/DRC belum dijalankan ulang. Validasi lokal tetap diperlukan.

## Status Pengembangan Saat Ini

Selesai **sebagai pekerjaan perancangan**: pembuatan schematic, custom carrier, penempatan komponen, routing power dan sinyal, ground plane dan stitching via, antenna keepout, silkscreen fungsional, serta identifikasi revisi.

**Masih perlu diperiksa:** portabilitas library simbol/footprint, ERC/DRC lengkap setelah perubahan terakhir, pemilihan komponen dan anggaran daya, kecocokan mekanis, pinout serta level tegangan UART modem, pengujian power-on, dan persetujuan sebelum fabrikasi. Hasil DRC sebelumnya tidak boleh dianggap sebagai persetujuan final setelah ada perubahan layout.

Baca [pertanyaan design review](docs/design-review.md) dan [checklist validasi pra-fabrikasi](docs/validation-checklist.md) sebelum memesan PCB.

## Perancang

Dirancang oleh **Zidan Fadil Yahya**, 2026. Dokumentasi pembelajaran magang dan rekayasa pribadi; bukan rilis resmi BRIN. Akses ke repository tidak serta-merta memberikan lisensi tambahan atau izin fabrikasi.
