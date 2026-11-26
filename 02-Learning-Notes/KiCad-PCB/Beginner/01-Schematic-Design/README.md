# Beginner 01 — Schematic Design

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Studi kasus:** LM393 Automatic Light Detector  
**Penulis:** Zidan Fadil Yahya  
**Perangkat lunak sumber:** KiCad 10.0 (generator `eeschema`, versi file 20260306)  
**Jenis:** Latihan skematik elektronika, portofolio pribadi  
**Status:** **ERC lulus** berdasarkan konfirmasi pemilik proyek; **DRC desain PCB juga lulus**. Hasil uji hardware fisik belum diverifikasi. Rincian laporan ERC belum disertakan pada dokumentasi ini.

[← Kembali ke Beginner](../README.md) · [Lanjut ke PCB Design →](../02-PCB-Design/README.md)

---

## 1. Tujuan pembelajaran

- Membangun skematik rangkaian pendeteksi cahaya dengan sensor LDR dan IC pembanding LM393.
- Memahami fungsi simbol, *reference designator*, koneksi net, resistor, kapasitor, dan konektor catu daya.
- Menjelaskan hubungan perubahan intensitas cahaya terhadap tegangan sensor dan respons LED.
- Memahami pemeriksaan *Electrical Rules Checker* (ERC) dan batasannya.

## 2. Tampilan skematik

![Skematik LM393 Automatic Light Detector — visualisasi dari file KiCad](images/schematic-source-derived.png)

*Gambar dibuat dari koordinat simbol, wire, dan label dalam file `.kicad_sch`; tampilannya adalah visualisasi turunan dan bukan tangkapan layar editor KiCad.*

Berkas asli: [`LM393_Automatic_Light_Detector.kicad_sch`](../project-files/LM393_Automatic_Light_Detector.kicad_sch)

## 3. Daftar komponen berdasarkan skematik

| Ref | Nilai / jenis | Jumlah | Fungsi |
|---|---|---:|---|
| U1 | LM393 (*dual comparator*, DIP-8) | 1 IC, 3 unit simbol | Membandingkan tegangan sensor dengan referensi; unit ketiga adalah pin catu daya |
| LDR1 | Photoresistor (nilai belum diisi) | 1 | Mengubah resistansi sesuai intensitas cahaya |
| R1 | 10 kΩ | 1 | Resistor seri di sisi atas rangkaian sensor |
| R2 | 10 kΩ | 1 | Resistor ke GROUND pada node `Sensor` |
| R3 | 20 kΩ | 1 | Resistor atas pembagi tegangan `VREF` |
| R4 | 10 kΩ | 1 | Resistor bawah pembagi tegangan `VREF` |
| R5 | 10 kΩ | 1 | *Pull-up* untuk output *open-collector* LM393 |
| R6 | 1 kΩ | 1 | Pembatas arus LED |
| C1 | 100 nF | 1 | *Decoupling* antara +5V dan GROUND |
| D1 | LED | 1 | Indikator kondisi keluaran *comparator* |
| J1 | Connector 1×2 | 1 | Masukan catu daya +5V / GROUND |
| `#FLG01`, `#FLG02` | `PWR_FLAG` | 2 simbol | Penanda sumber daya untuk ERC, bukan komponen fisik |

**Catatan:** file `.kicad_sch` menempatkan simbol `U1` tiga kali (unit 1, 2, dan 3); di PCB, ketiganya diwujudkan oleh **satu IC fisik** LM393.

## 4. Jaringan (net) dan hubungan penting

Berdasarkan net pada file PCB pasangan proyek, koneksi pin penting terpetakan sebagai berikut:

| Net | Terhubung ke |
|---|---|
| `+5V` | J1-2, R1-1, R3-1, R5-1, R6-1, C1-1, U1-8 |
| `GROUND` | J1-1, R2-2, R4-2, C1-2, U1-4, U1-5 |
| `Sensor` | LDR1-2, R2-1, U1-3 (+) |
| `VREF` | R3-2, R4-1, U1-2 (−), U1-6 (−) |
| `OUT` | U1-1, R5-2, D1-1 (katoda) |
| `Net-(LDR1-Pad1)` | R1-2, LDR1-1 |
| `Net-(D1-A)` | R6-2, D1-2 (anoda) |

U1-7 (output *comparator* kedua) ditandai *no-connect*; pin masukan unit kedua tetap terhubung (pin 5 ke GROUND, pin 6 ke VREF). Jangan menganggap kedua *comparator* dipakai untuk dua fungsi aktif sekaligus.

## 5. Prinsip kerja rangkaian

### 5.1 Jalur sensor LDR

Jalur yang ditemukan di skematik/PCB adalah:

`+5V → R1 (10 kΩ) → LDR1 → Sensor → R2 (10 kΩ) → GROUND`

Artinya, **LDR tersusun seri dengan R1 di atas node Sensor**, sedangkan R2 berada di bawah node tersebut. Tegangan pada node Sensor, untuk model ideal tanpa beban masukan *comparator*, adalah:

$$
V_{Sensor}=V_{CC}\frac{R_2}{R_1+R_{LDR}+R_2}
$$

Saat terang, resistansi LDR umumnya turun sehingga `V_Sensor` meningkat. Saat gelap, resistansi LDR meningkat sehingga `V_Sensor` menurun.

### 5.2 Tegangan referensi VREF

`+5V → R3 (20 kΩ) → VREF → R4 (10 kΩ) → GROUND`

$$
V_{REF}=5\,\mathrm V\times\frac{10}{20+10}\approx 1{,}67\,\mathrm V
$$

Dengan nilai ideal dari desain ini, titik ambang `V_Sensor ≈ V_REF` terjadi saat resistansi LDR sekitar **10 kΩ**. Ambang intensitas cahaya (lux) tidak bisa dihitung tanpa karakteristik dan kalibrasi LDR yang dipakai.

| Contoh resistansi LDR | `V_Sensor` (untuk 5 V ideal) | Dibandingkan dengan VREF |
|---:|---:|---|
| 1 kΩ (lebih terang) | ~2,38 V | Lebih tinggi |
| 10 kΩ (sekitar ambang) | ~1,67 V | Mendekati ambang |
| 100 kΩ (lebih gelap) | ~0,42 V | Lebih rendah |

### 5.3 LM393, pull-up, dan LED

LM393 adalah **IC dual comparator**, bukan modul sensor cahaya. LDR adalah elemen yang merespons cahaya. *Comparator* pertama memakai `U1-3` sebagai masukan *non-inverting* (+), `U1-2` sebagai masukan *inverting* (−), dan `U1-1` sebagai output.

Output LM393 adalah **open-collector**: ia dapat menarik node output ke level rendah, tetapi tidak secara aktif mendorongnya ke tinggi. Karena itu, `R5 (10 kΩ)` menarik node `OUT` ke `+5V` saat transistor output *comparator* tidak aktif.

Jalur indikator yang ditemukan adalah `+5V → R6 (1 kΩ) → LED D1 (anoda → katoda) → OUT`.

- **Gelap:** `V_Sensor < V_REF` → output LM393 menarik `OUT` rendah → arus dapat mengalir melalui R6 dan LED menuju output LM393 → **LED menyala** (berdasarkan rancangan).
- **Terang:** `V_Sensor > V_REF` → transistor output tidak menarik rendah; R5 menaikkan `OUT` → beda potensial LED mengecil → **LED padam** (berdasarkan rancangan).

Ini merupakan penjelasan **perilaku yang diharapkan berdasarkan koneksi**, bukan hasil pengujian fisik. Tanpa resistor umpan balik *hysteresis*, LED juga mungkin berkedip ketika kondisi cahaya tepat di sekitar ambang.

### 5.4 Kapasitor dan catu daya

`C1 = 100 nF` terhubung antara `+5V` dan `GROUND` untuk membantu meredam gangguan/riak suplai frekuensi tinggi. Skematik menggunakan label `+5V`; ini adalah **tegangan desain yang dipilih**, bukan bukti bahwa LM393 hanya dapat bekerja dengan 5 V. Memakai tegangan lain memerlukan pemeriksaan ulang rentang IC, resistor, LED, dan rangkaian.

## 6. Tahapan praktik skematik (direkonstruksi dari hasil desain)

1. Membuat proyek baru di KiCad.
2. Menempatkan LM393, fotoresistor, resistor R1–R6, LED, kapasitor, dan konektor 2 pin.
3. Menetapkan nilai dan *reference designator*.
4. Menghubungkan rangkaian dengan wire, junction, dan label net (`+5V`, `GROUND`, `Sensor`, `VREF`, `OUT`).
5. Menempatkan `PWR_FLAG` pada net suplai sesuai kebutuhan ERC.
6. Menetapkan *footprint through-hole* yang cocok, lalu menghubungkan skematik ke PCB Editor.
7. Menjalankan **Inspect → Electrical Rules Checker**. **ERC telah dinyatakan lulus berdasarkan konfirmasi pemilik proyek**, tetapi laporan rinci tidak disertakan dalam dokumentasi sumber yang digunakan untuk halaman ini.

*Urutan di atas adalah rekonstruksi praktik yang lazim dan konsisten dengan file final, bukan catatan kronologis langkah yang terverifikasi.*

## 7. Hal yang perlu diperiksa atau dilengkapi

- [x] Konfirmasi status ERC: **lulus**, berdasarkan keterangan pemilik proyek.
- [ ] Lampirkan laporan atau tangkapan layar ERC beserta jumlah error/warning, jika tersedia.
- [ ] Cocokkan orientasi LED dan pinout LM393 dengan datasheet komponen fisik yang dipakai.
- [ ] Perjelas model/part number serta karakteristik resistansi LDR.
- [ ] Verifikasi tegangan `Sensor`, `VREF`, dan `OUT` pada kondisi terang maupun gelap saat uji fisik (jika dilakukan).
- [ ] Pertimbangkan *hysteresis* jika terjadi *switching* berulang di sekitar ambang.

## 8. Ringkasan pembelajaran

Skematik menggunakan **pembanding tegangan** alih-alih menyalakan LED dengan mengandalkan perubahan resistansi LDR secara langsung. Hubungan rangkaian sensor (R1–LDR–R2), referensi (R3–R4), output *open-collector* (R5), dan pembatas arus LED (R6) menentukan perilaku sistem.

**Status akhir:** file skematik tersedia dan telah dianalisis secara statis; **ERC telah dinyatakan lulus** menurut konfirmasi pemilik proyek. Tidak dicantumkan angka ERC yang belum didukung laporan pada halaman ini. Kelulusan DRC untuk desain PCB juga telah dikonfirmasi, tetapi pengujian hardware fisik belum dinyatakan berhasil.

## Catatan Kepemilikan dan Publikasi

Repository ini merupakan portofolio pembelajaran dan pengembangan pribadi selama menjalani program magang di BRIN, bukan repository resmi lembaga. Dokumentasi yang dipublikasikan dibatasi pada materi pribadi.

---

[← Beginner Index](../README.md) · [Lanjut: PCB Design & Routing →](../02-PCB-Design/README.md) · [↑ Indeks KiCad](../../README.md)
