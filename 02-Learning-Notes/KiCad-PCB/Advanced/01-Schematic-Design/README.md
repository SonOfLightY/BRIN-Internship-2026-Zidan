# Advanced 01 — Schematic Design

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Studi kasus:** ESP32-S3, HX711, dua HC-SR04, OLED SSD1306 I²C, dan koneksi load cell  
**Penulis:** Zidan Fadil Yahya  
**Aplikasi sumber:** KiCad 10.0 (`eeschema`; berkas schematic menyatakan versi generator 10.0)  
**Tujuan:** Mendokumentasikan rancangan dan konsep teknik berdasarkan schematic asli, bukan mengklaim pengujian hardware.

[← Kembali ke Advanced](../README.md) · [Lanjut ke Advanced PCB →](../02-PCB-Design/README.md)

---

## 1. Tujuan Pembelajaran

- Membangun schematic multikomponen untuk mikrokontroler, sensor ultrasonik, sensor berat, dan display I²C.
- Membuat serta menggunakan **custom symbol** ESP32-S3 DevKit dan HX711 breakout dengan nama library `BRIN_Custom`.
- Menggunakan **net label** dan **bus** agar schematic tidak dipenuhi kabel silang.
- Merancang pembagi tegangan untuk dua jalur ECHO HC-SR04 yang berpotensi menghasilkan sinyal sekitar 5 V.
- Memahami penggunaan **PWR_FLAG**, *no-connect marker*, dan batasan hasil ERC.

## 2. Tampilan Schematic Asli

![Schematic ESP32-S3 dan modul pendukung dari KiCad](images/schematic-overview.png)

*Gambar 1. Screenshot schematic KiCad yang dikirim pengguna. Label menunjukkan distribusi sinyal dan catu daya di desain, bukan konfirmasi bahwa rangkaian sudah diuji secara fisik.*

## 3. Komponen dan Blok Fungsi

| Ref | Komponen pada schematic | Kegunaan dalam rancangan |
|:--|:--|:--|
| **U1** | `BRIN_Custom:ESP32_S3_DevKit_Custom` | Pengendali utama; menyediakan GPIO untuk trigger, echo, HX711, dan OLED |
| **U2** | `BRIN_Custom:HX711_Breakout` | Antarmuka pengukuran load cell melalui `DT/DOUT` dan `SCK` |
| **J2, J3** | HC-SR04 1 & 2 (konektor 1×4) | Penyambung dua sensor ultrasonik: `+5V_MAIN`, `TRIG`, `ECHO_RAW`, `GND` |
| **J4–J7** | Konektor empat posisi load cell (masing-masing 1×3) | Menghubungkan sinyal/pasangan kabel pada jaringan `BR_*` serta `LC_E±`, `LC_A±` |
| **J8** | OLED SSD1306 I²C (konektor 1×4) | `GND`, `+3V3`, `OLED.SCL`, `OLED.SDA` |
| **J1** | Konektor `EXT_5V_SENSOR` (1×2) | Jalur `+5V_MAIN` dan `GND`; bukan regulator tegangan |
| **R1, R3** | 6,8 kΩ | Resistor seri atas pembagi tegangan ECHO1 / ECHO2 |
| **R2, R4** | 10 kΩ | Resistor bawah pembagi tegangan ECHO1 / ECHO2 ke GND |

**Keterangan sumber:** Data komponen dan nilai diambil dari berkas `.kicad_sch`, sedangkan susunan konektor dicek silang dengan pad/net pada `.kicad_pcb`. Simbol daya dan PWR_FLAG bukan komponen fisik PCB.

## 4. Peta Koneksi dan GPIO

| Fungsi | Label net | GPIO pada custom symbol U1 |
|:--|:--|:--|
| Trigger HC-SR04 1 | `TRIG1` | `GPIO1` |
| Echo HC-SR04 1 (setelah pembagi) | `ECHO1_3V3` | `GPIO2` |
| Trigger HC-SR04 2 | `TRIG2` | `GPIO4` |
| Echo HC-SR04 2 (setelah pembagi) | `ECHO2_3V3` | `GPIO5` |
| HX711 clock | `HX711_SCK` | `GPIO41` |
| HX711 data | `HX711_DOUT` | `GPIO42` |
| OLED clock | `OLED.SCL` | `GPIO40` |
| OLED data | `OLED.SDA` | `GPIO39` |

*Peta di atas mengikuti penamaan dan koneksi custom symbol pada schematic. Nomor pin fisik modul tetap harus dicocokkan dengan datasheet/dev board yang benar sebelum perakitan.*

### Koneksi Sensor dan Catu Daya

- **HC-SR04 1 (J2):** pin 1 `+5V_MAIN`, pin 2 `TRIG1`, pin 3 `ECHO1_RAW`, pin 4 `GND`.
- **HC-SR04 2 (J3):** pin 1 `+5V_MAIN`, pin 2 `TRIG2`, pin 3 `ECHO2_RAW`, pin 4 `GND`.
- **OLED (J8):** pin 1 `GND`, pin 2 `+3V3`, pin 3 `OLED.SCL`, pin 4 `OLED.SDA`.
- **HX711 (U2):** `E+` → `LC_E_P`, `E−` → `LC_E_N`, `A+` → `LC_A_P`, `A−` → `LC_A_N`, `VCC` → `+3V3`, `GND` → `GND`, `DT/DOUT` → `HX711_DOUT`, `SCK` → `HX711_SCK`. `B+` dan `B−` tidak digunakan pada rancangan ini.

`+5V_MAIN` tampak terhubung ke pin `5V` dev board ESP32-S3, konektor J1, dan jalur daya HC-SR04. **Arah pemasokan daya, kemungkinan arus balik ke USB/dev board, serta kesesuaian level dan rating modul wajib diverifikasi sebelum diberi tegangan.** Simbol `PWR_FLAG` hanya membantu ERC mengenali net sebagai tersuplai.

## 5. Pembagi Tegangan ECHO

![Lokasi pembagi tegangan dalam schematic](images/schematic-overview.png)

Terdapat dua susunan setara: `R1 (6.8 kΩ) + R2 (10 kΩ)` untuk ECHO1 dan `R3 (6.8 kΩ) + R4 (10 kΩ)` untuk ECHO2. Ketika sinyal ECHO memiliki level tinggi ideal sebesar **5 V**, estimasi tegangan titik tengah adalah:

$$
V_{out}=V_{in}\frac{R_{bawah}}{R_{atas}+R_{bawah}}=5\,\mathrm{V}\times\frac{10}{6.8+10}\approx 2.98\,\mathrm{V}
$$

Ini merupakan **perhitungan nominal**, bukan hasil pengukuran. Kelayakan untuk masukan ESP32-S3 harus mempertimbangkan toleransi resistor, tingkat tegangan keluaran sensor, noise, arus input, serta karakteristik GPIO yang digunakan.

## 6. Penggunaan Label dan Bus

- Label `TRIG1` dan `TRIG2` menghubungkan sinyal dari GPIO ke konektor tanpa menggambar wire panjang.
- Bus `TRIG[1..2]` mengelompokkan dua sinyal trigger dan disalurkan melalui *bus entry*.
- Bus OLED bertuliskan `OLED{SDA SCL}` mengelompokkan sinyal I²C `OLED.SDA` dan `OLED.SCL`.
- Net `BR_LEFT`, `BR_RIGHT`, `BR_TOP`, dan `BR_BOTTOM` dipakai dalam pola koneksi empat kelompok konektor load cell; **fungsi penggabungan sensor fisik dan jenis jembatan Wheatstone belum diverifikasi melalui pengujian**.

## 7. Custom Symbol & Footprint Development

Pada tahap Advanced, rancangan menggunakan **custom symbol** dan **custom footprint** untuk ESP32-S3 DevKit dan HX711 breakout. Bagian ini menampilkan **keempat gambar secara langsung**, tanpa menu yang perlu diklik. Simbol menggambarkan hubungan logis antar-pin pada schematic, sedangkan footprint menunjukkan bentuk, posisi, dan nomor pad pada PCB.

### 7.1 ESP32-S3 DevKit — Custom Symbol

<p align="center">
  <img src="images/symbol-esp32.png" alt="Custom symbol ESP32-S3 DevKit di KiCad Symbol Editor" width="560">
</p>

*Gambar 2. Custom symbol ESP32-S3 dengan label GPIO, catu daya, dan nomor pin pada dua sisi simbol.*

**Poin desain simbol:**
- Memuat penamaan GPIO, `3V3`, `5V`, `GND`, `EN/RST`, `TX`, dan `RX`.
- Mengatur nomor pin dan jenis electrical pin sesuai fungsi yang dimodelkan.
- Menyediakan pemetaan logis untuk koneksi sensor, HX711, serta OLED pada schematic.

### 7.2 ESP32-S3 DevKit — Custom Footprint

<p align="center">
  <img src="../02-PCB-Design/images/footprint-esp32.png" alt="Custom footprint ESP32-S3 DevKit carrier di KiCad Footprint Editor" width="390">
</p>

*Gambar 3. Custom footprint carrier ESP32-S3 dengan dua deret pad through-hole serta penanda orientasi `PIN 1` dan `USB SIDE`.*

**Poin desain footprint:**
- Dua baris pad through-hole mengikuti tata letak pin carrier dev board.
- Penanda `PIN 1` dan `USB SIDE` membantu menentukan orientasi pemasangan.
- Nomor pad dan posisi fisik harus diverifikasi terhadap model ESP32-S3 DevKit yang benar sebelum fabrikasi.

### 7.3 HX711 Breakout — Custom Symbol

<p align="center">
  <img src="images/symbol-hx711.png" alt="Custom symbol HX711 Breakout di KiCad Symbol Editor" width="560">
</p>

*Gambar 4. Custom symbol HX711 dengan `E+`, `E−`, `A+`, `A−`, `B+`, `B−`, `VCC`, `GND`, `DT/DOUT`, dan `SCK`.*

**Poin desain simbol:**
- Memisahkan jalur load cell, daya, dan komunikasi digital.
- Memodelkan `DT/DOUT` sebagai sinyal data dan `SCK` sebagai sinyal clock.
- Membantu pemeriksaan kesesuaian koneksi ke ESP32-S3 pada schematic.

### 7.4 HX711 Breakout — Custom Footprint

<p align="center">
  <img src="../02-PCB-Design/images/footprint-hx711.png" alt="Custom footprint HX711 Breakout carrier di KiCad Footprint Editor" width="420">
</p>

*Gambar 5. Custom footprint carrier HX711 dengan sepuluh pad through-hole dan penanda terminal modul.*

**Poin desain footprint:**
- Penempatan pad disesuaikan dengan terminal breakout HX711 yang digunakan pada desain.
- Nomor dan nama terminal harus cocok dengan pin custom symbol.
- Ukuran, pitch, dan orientasi modul fisik tetap perlu dicocokkan sebelum perakitan.

### 7.5 Hubungan Symbol dan Footprint

| Modul | Custom symbol | Custom footprint |
|:--|:--|:--|
| **ESP32-S3 DevKit** | Representasi fungsi, GPIO, tipe pin, dan nomor pin | Representasi dua baris pad, jarak, dan orientasi pemasangan |
| **HX711 breakout** | Representasi terminal load cell, daya, dan sinyal digital | Representasi posisi serta nomor pad pada carrier PCB |

**Penting:** Screenshot memperlihatkan desain simbol dan footprint kustom yang digunakan dalam proyek. Bukti proses pembuatan akan lebih kuat jika dilengkapi berkas library sumber `.kicad_sym` dan `.pretty/*.kicad_mod` (jika tersedia untuk publikasi). Kesesuaian ukuran dengan modul fisik belum dibuktikan melalui pengujian perakitan.

**Lihat juga:** [Advanced 02 — PCB Design & Routing](../02-PCB-Design/README.md) untuk analisis penempatan, routing, dan DRC.

## 8. Electrical Rules Checker (ERC)

![Hasil Electrical Rules Checker](images/erc-results.png)

**Hasil yang tampak pada screenshot:**

| Indikator | Nilai |
|:--|--:|
| `Violations` | **0** |
| Errors yang ditampilkan | **0** |
| Warnings yang ditampilkan | **0** |
| `Ignored Tests` | **4** |

**Status ERC: Lulus untuk aturan yang dijalankan (0 violations).** Empat *ignored tests* berarti ada aturan yang tidak dievaluasi; hal ini perlu dicatat/ditinjau melalui pengaturan ERC sebelum menyatakan pemeriksaan menyeluruh. ERC tidak menguji nilai tegangan aktual, sensor fisik, kesesuaian firmware, atau ketahanan hardware.

## 9. Pekerjaan Lanjutan

- [ ] Konfirmasi jenis board ESP32-S3 serta kesesuaian pin fisik custom symbol/footprint.
- [ ] Tinjau empat aturan ERC yang diabaikan dan catat alasan masing-masing.
- [ ] Pastikan skema daya `+5V_MAIN` tidak menimbulkan masalah *backfeed*.
- [ ] Verifikasi polaritas pin/kabel load cell dan wiring jembatan.
- [ ] Lakukan uji tegangan ECHO dan fungsi I²C, HX711, serta HC-SR04 pada hardware (jika tersedia).

## Catatan Kepemilikan dan Publikasi

Repository ini merupakan portofolio pembelajaran dan pengembangan pribadi selama menjalani program magang di BRIN, bukan repository resmi lembaga. Dokumentasi yang dipublikasikan dibatasi pada materi pribadi.

---

[← Kembali ke Advanced](../README.md) · [Lanjut ke Advanced PCB →](../02-PCB-Design/README.md)
