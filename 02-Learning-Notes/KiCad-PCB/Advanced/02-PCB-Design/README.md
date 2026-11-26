# Advanced 02 — PCB Design & Routing

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Studi kasus:** ESP32-S3 carrier dengan HX711, dua HC-SR04, OLED SSD1306 I²C dan konektor load cell  
**Penulis:** Zidan Fadil Yahya  
**Aplikasi sumber:** KiCad 10.0 (`pcbnew`), output Gerber dihasilkan KiCad `10.0.8`  
**Status:** Desain dan berkas fabrikasi tersedia; foto PCB nyata serta uji elektronik belum tersedia.

[← Kembali ke Advanced](../README.md) · [Lihat Advanced Schematic](../01-Schematic-Design/README.md)

---

## 1. Tujuan pembelajaran

- Merancang **footprint carrier** untuk modul custom ESP32-S3 dan HX711.
- Menempatkan konektor sensor, display dan load cell agar mudah diakses.
- Menghubungkan net dari schematic ke PCB dan melakukan routing menggunakan **dua lapis tembaga**.
- Menerapkan **copper zone GND**, meninjau clearance dan melakukan DRC.
- Menyiapkan **Gerber** dan **drill** untuk proses fabrikasi.

## 2. Tampilan PCB KiCad

![PCB KiCad — top view](images/pcb-layout.png)

*Gambar 1. Screenshot PCB Editor dengan layout, jalur tembaga, area GND, dan footprint. Warna/garis mengikuti tampilan editor, bukan foto papan hasil produksi.*

## 3. Data desain dari `.kicad_pcb`

| Parameter | Data |
|:--|:--|
| Bentuk dan nominal batas papan | Persegi panjang `63 × 70 mm` berdasarkan `Edge.Cuts` (`start 33.5, 31.5` — `end 96.5, 101.5`) |
| Lapisan sinyal | **F.Cu + B.Cu** (2 copper layers) |
| Ketebalan papan pada konfigurasi | **1.6 mm** |
| Footprint total | **14** |
| Segmen routing | **155** (96 F.Cu dan 59 B.Cu) |
| Via | **0** |
| Copper zone | **1**, GND pada F.Cu |
| Jumlah konektor fisik | **8** (J1–J8) |
| Resistor THT | **4** (R1–R4: 6.8 kΩ dan 10 kΩ) |

Jumlah via 0 tidak berarti hanya ada satu layer aktif; pad **through-hole** dapat terhubung ke kedua sisi tembaga. Data ukuran dalam metadata `gbrjob` tercantum mendekati **63.05 × 70.05 mm** karena batas strokenya ikut dihitung.

## 4. Footprint custom

### ESP32-S3 carrier (U1)

![Custom footprint ESP32-S3](images/footprint-esp32.png)

Dua baris pad through-hole memanjang untuk dev board. Di screenshot custom footprint terlihat label `PIN 1` dan `USB SIDE` sebagai petunjuk orientasi; kedua sisi pad dan silkscreen harus diverifikasi terhadap ukuran serta *pinout* dev board yang benar.

### HX711 breakout carrier (U2)

![Custom footprint HX711](images/footprint-hx711.png)

Footprint memuat 10 pad through-hole (E+, E−, A+, A−, B+, B−, VCC, GND, DOUT, SCK). Saluran B tidak digunakan pada schematic saat ini.

**Poin audit:** Di screenshot editor footprint terlihat placeholder `REF**` / `${REFERENCE}` yang merupakan tampilan pengeditan footprint. Pastikan penanda referensi dan silkscreen yang diekspor sesuai keinginan. Simpan library custom asli jika ingin mengeditnya kembali secara konsisten di komputer berbeda; geometri footprint sudah tertanam pada PCB yang ada.

## 5. Strategi penempatan dan routing

- U1 (ESP32-S3) ditempatkan di sisi kiri papan; U2 (HX711) di sisi atas kanan.
- Empat konektor load cell ditempatkan berdekatan dengan jalur HX711 dan dibagi menjadi `UPPER/LOWER` serta `LEFT/RIGHT`.
- R1/R2 dan R3/R4 ditempatkan sebagai dua pasangan pembagi tegangan ECHO dari sensor ultrasonik.
- J2/J3 (HC-SR04), J8 (OLED), dan J1 (daya sensor) dikelompokkan di sisi kanan bawah.
- Menggunakan 96 segmen di F.Cu dan 59 segmen di B.Cu, dengan satu zona GND di F.Cu.

Penempatan ini merupakan **deskripsi geometri desain**, bukan bukti optimasi EMC, *signal integrity*, atau performa analog. Periksa kembali ground return dan jarak jalur untuk pembacaan HX711 yang sensitif.

## 6. Design Rules Checker (DRC)

![Hasil pemeriksaan DRC](images/drc-results.png)

| Panel pada screenshot | Hasil |
|:--|--:|
| `Violations` | **0** |
| `Unconnected Items` | **0** |
| `Schematic Parity` | **0** |
| `Ignored Tests` | **0** |

Pada screenshot, opsi *Refill zones before performing DRC* tampak dicentang. **Interpretasi:** DRC selesai pada kondisi file yang ditampilkan tanpa pelanggaran dan tanpa *unconnected items* yang terdeteksi. Hasil ini tetap tidak membuktikan kompatibilitas komponen fisik, kualitas fabrikasi, performa kelistrikan, atau keberhasilan perakitan.

## 7. Pratinjau 3D

![3D Viewer KiCad](images/pcb-3d-preview.png)

*Gambar 5. Pratinjau 3D PCB dari KiCad. Model resistor dan konektor terlihat, tetapi badan modul ESP32-S3 serta HX711 tidak tampil sebagai model 3D lengkap pada gambar; ini bukan foto hardware yang telah dirakit.*

## 8. File manufaktur yang telah disiapkan

Berkas sumber yang dikirim mencakup:

- **Copper:** `F_Cu.gbr`, `B_Cu.gbr`.
- **Solder mask:** `F_Mask.gbr`, `B_Mask.gbr`.
- **Solder paste:** `F_Paste.gbr`, `B_Paste.gbr`.
- **Silkscreen:** `F_Silkscreen.gbr`, `B_Silkscreen.gbr`.
- **Board outline:** `Edge_Cuts.gbr`.
- **Drill:** `PTH.drl`, `NPTH.drl`.
- **Gerber job metadata:** `job.gbrjob` (KiCad 10.0.8, dibuat 21 Nov 2026 pada data metadata).

Dalam dokumentasi sumber, file manufaktur tersebut dinyatakan **tidak disertakan dalam paket dokumentasi publik**. Jika telah dipastikan sesuai untuk dibagikan, file produksi dapat ditempatkan secara terpisah pada folder `project-files/manufacturing/`. Selalu lakukan pengecekan Gerber Viewer sebelum mengirimkannya ke fabrikator.

## 9. Checklist sebelum fabrikasi/pengujian

- [x] Screenshot DRC memperlihatkan 0 violations / 0 unconnected / 0 parity (pada kondisi saat tangkapan layar).
- [x] File Gerber dan drill tersedia dari sumber pengguna.
- [ ] Konfirmasi spesifikasi PCB dengan pabrik (ketebalan, solder mask, finishing, drill).
- [ ] Konfirmasi *mechanical fit*, posisi USB, *keepout*, tinggi komponen dan toleransi custom footprint.
- [ ] Konfirmasi sumber catu `+5V_MAIN`, jalur GND, perlindungan arus balik dan kesesuaian level sinyal.
- [ ] Konfirmasi hasil fabrikasi / solder / tes kontinuitas / tes fungsi ketika board nyata tersedia.

## Catatan Kepemilikan dan Publikasi

Repository ini merupakan portofolio pembelajaran dan pengembangan pribadi selama menjalani program magang di BRIN, bukan repository resmi lembaga. Dokumentasi yang dipublikasikan dibatasi pada materi pribadi.

---

[← Kembali ke Advanced](../README.md) · [Lihat Advanced Schematic](../01-Schematic-Design/README.md) · [Kembali ke KiCad Learning Hub](../../README.md)
