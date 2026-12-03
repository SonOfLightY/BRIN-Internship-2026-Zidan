# SIM800L Gateway Carrier Board V0.2

**🌐 Pilih Bahasa / Choose Language**

[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Kategori:** Perancangan Perangkat Keras IoT / Communication Gateway  
**Tanggal pengembangan:** 24 November 2026  
**Perangkat lunak:** KiCad (file sumber menggunakan format KiCad 10.0)  
**Status:** Prototipe desain digital — pemeriksaan ERC/DRC terdokumentasi; validasi hardware belum dilakukan.

## Ringkasan proyek

Proyek ini merupakan desain **carrier board untuk modul SIM800L EVB** yang menyediakan koneksi daya, konektor sakelar eksternal, indikator daya, antarmuka mikrokontroler ESP eksternal, serta titik pengujian. Mikrokontroler tidak dipasang langsung di PCB. ESP8266 WeMos D1 Mini merupakan kandidat untuk pengujian awal, sedangkan ESP32-S3 menjadi rencana pengembangan berikutnya.

Desain ini merupakan media eksperimen dan debugging. **Bukan PCB final Fixed Station** dan belum terbukti melalui fabrikasi, perakitan, pengujian suplai daya, pengujian AT Command, ataupun komunikasi GSM/GPRS dan MQTT pada hardware.

## Schematic

![Schematic SIM800L Gateway Carrier Board V0.2](Images/schematic.png)

*Gambar 1. Schematic prototipe V0.2.*

Rangkaian terdiri atas:

- **J1 (POWER_IN):** terminal dua pin untuk suplai eksternal (`VIN`, `GND`).
- **J4 (EXT_SWITCH):** konektor dua pin untuk sakelar SPST eksternal, menghubungkan `VIN` ke `V_MODEM_SW` saat ON. Sakelar tidak dipasang onboard.
- **J3 (SIM800L_EVB):** konektor tujuh pin menuju antarmuka modem sesuai net schematic.
- **J2 (EXTERNAL_ESP):** header empat pin untuk `ESP_TX`, `ESP_RX`, `GND`, dan `ESP_3V3`.
- **R1 (1 kΩ) dan D1:** LED penanda keberadaan daya pada jalur `V_MODEM_SW`, bukan indikator keberhasilan komunikasi.
- **C1 (100 nF):** kapasitor antara `V_MODEM_SW` dan `GND`.
- **TP1–TP5:** test point untuk daya modem, ground, UART TX, UART RX, dan reset modem.

### Mapping konektor

| Konektor | Pin | Net pada schematic |
|---|---:|---|
| J1 | 1 / 2 | `VIN` / `GND` |
| J4 | 1 / 2 | `V_MODEM_SW` / `VIN` |
| J2 | 1 / 2 / 3 / 4 | `ESP_TX` / `ESP_RX` / `GND` / `ESP_3V3` |
| J3 | 1 / 2 / 3 / 4 / 5 / 6 / 7 | `V_MODEM_SW` / `GND` / `ESP_3V3` / `ESP_TX` / `ESP_RX` / `GND` / `MODEM_RST` |

**Catatan penting:** Nama net di atas mengikuti schematic prototipe, **bukan verifikasi pinout fisik SIM800L EVB**. Fungsi `VDD`, orientasi pemasangan, tegangan suplai modem, batas level logika UART, dan arah sinyal perlu dicocokkan dengan modul fisik sebelum dinyalakan. ESP eksternal dan modem dapat memiliki sumber daya berbeda; lakukan pemeriksaan kemungkinan *backfeeding* saat sakelar modem OFF.

## PCB layout

![PCB layout SIM800L Gateway Carrier Board](Images/pcb-layout.webp)

*Gambar 2. Layout PCB dan ground copper plane.*

Berdasarkan file `KiCad/SIM800L_Modem_Carrier_Board.kicad_pcb` yang dilampirkan:

| Parameter | Data desain |
|---|---|
| Jumlah footprint | 12 |
| Lapisan tembaga | 2 (`F.Cu`, `B.Cu`) |
| Segmen track | 44 |
| Via | 0 |
| Copper zone | 1 zona `GND` pada `B.Cu` (`GND_PLANE`) |
| Ukuran dari `Edge.Cuts` | 59,5 × 43,5 mm |
| Jalur utama daya | 1,00 mm (konfigurasi yang didokumentasikan) |
| Jalur UART dan test point | 0,25 mm (konfigurasi yang didokumentasikan) |

Dimensi merupakan ukuran gambar desain, bukan ukuran papan hasil fabrikasi. Kecukupan lebar jalur daya untuk arus modem dan margin mekanik belum dibuktikan pada perangkat sebenarnya.

## Tampilan 3D

![Tampilan depan 3D PCB SIM800L](Images/pcb-3d-front.webp)

*Gambar 3. Visualisasi 3D bagian depan.*

![Tampilan belakang 3D PCB SIM800L](Images/pcb-3d-back.webp)

*Gambar 4. Visualisasi 3D bagian belakang.*

Visualisasi ini berasal dari KiCad, **bukan foto PCB fisik**.

## Pemeriksaan desain

![Hasil ERC schematic SIM800L](Images/erc-results.webp)

*Gambar 5. Hasil ERC yang didokumentasikan: 0 violations, 4 ignored tests.*

Technical Notes V1.0 mencatat hasil **DRC V0.2: 0 errors, 0 warnings, 0 unconnected items, 0 schematic parity issues, dan 5 ignored tests**. Screenshot DRC tidak termasuk dalam paket gambar saat ini, dan ERC/DRC **tidak dijalankan ulang** saat penyiapan dokumentasi GitHub. Semua ignored tests tetap perlu ditinjau sebelum fabrikasi. Lolos ERC/DRC bukan bukti kompatibilitas pinout atau keberhasilan hardware.

## File proyek

```text
SIM800L-Gateway-Carrier-Board/
├── README.md
├── README.en.md
├── .gitignore
├── KiCad/
│   ├── SIM800L_Modem_Carrier_Board.kicad_pro
│   ├── SIM800L_Modem_Carrier_Board.kicad_sch
│   └── SIM800L_Modem_Carrier_Board.kicad_pcb
└── Images/
    ├── schematic.png
    ├── erc-results.webp
    ├── pcb-layout.webp
    ├── pcb-3d-front.webp
    └── pcb-3d-back.webp
```

Ketiga file KiCad dalam paket merupakan **salinan dari file yang diunggah**, dengan nama dasar yang diseragamkan agar bisa dibuka sebagai satu proyek. Isi file sumber tidak diedit. Gunakan versi KiCad yang kompatibel dengan format proyek. Tidak ada file `.kicad_prl`, cache, backup otomatis, Gerber, atau Drill pada paket ini.

**Technical Notes V1.0** telah disusun secara terpisah di Google Docs. Dokumen itu belum dimasukkan ke paket publikasi sambil menunggu pemeriksaan isi dan pengaturan akses berbagi.

## Tahap selanjutnya

Sebelum fabrikasi dan pengujian fisik: periksa pinout dan dimensi SIM800L EVB, batas suplai dan arus puncak, level UART/VDD, rating sakelar eksternal, kemungkinan *backfeeding*, serta aturan DRC yang diabaikan. Kemudian finalisasi desain, siapkan Gerber/Drill, dan lakukan validasi elektrik secara bertahap.

### Catatan Kepemilikan dan Publikasi

Repository ini merupakan portofolio pembelajaran dan pengembangan pribadi selama menjalani program magang di BRIN, bukan repository resmi lembaga. Dokumentasi yang dipublikasikan dibatasi pada materi pribadi.
