# Beginner 02 — PCB Design & Routing

**Studi kasus:** LM393 Automatic Light Detector  
**Penulis:** Zidan Fadil Yahya  
**Sumber:** `LM393_Automatic_Light_Detector.kicad_pcb` (generator `pcbnew`, KiCad 10.0)  
**Status:** Geometri dan berkas manufaktur diperiksa secara statis; DRC, fabrikasi, serta pengujian fisik belum dikonfirmasi

[← Kembali ke Beginner](../README.md) · [Baca dokumentasi schematic](../01-Schematic-Design/README.md)

---

## 1. Tujuan pembelajaran

- Mengonversi schematic yang telah diberi footprint menjadi layout PCB 2-layer.
- Memahami placement komponen through-hole, perbedaan front/back copper, net, solder mask, silkscreen, dan outline PCB.
- Melakukan routing manual, memeriksa design rules, dan menyiapkan Gerber serta drill.

## 2. Pratinjau desain PCB

![PCB layout LM393 — visualisasi dari koordinat proyek asli](images/pcb-layout-source-derived.png)

*Pratinjau dihasilkan dari koordinat footprint dan jalur dalam file `.kicad_pcb` (front copper jingga, back copper biru). Ini bukan render KiCad atau hasil DRC; copper zone hanya ditandai secara ilustratif, bukan digambar presisi dari seluruh poligon Gerber.*

File desain: [`LM393_Automatic_Light_Detector.kicad_pcb`](../project-files/LM393_Automatic_Light_Detector.kicad_pcb)

## 3. Spesifikasi PCB dari file sumber

| Parameter | Nilai teridentifikasi |
|---|---|
| Dimensi outline | **58,5 × 46 mm** (`Edge.Cuts`: x 58,5–117; y 60–106) |
| Layer tembaga | **2 layer:** F.Cu dan B.Cu |
| Ketebalan PCB pada project | **1,6 mm** |
| Material yang dicatat pada stackup | FR4, dielektrik inti 1,51 mm (nilai desain) |
| Tebal copper per layer | 0,035 mm (35 µm, nilai stackup) |
| Jumlah footprint fisik | **11** |
| Segmen track | **41** (27 di F.Cu, 14 di B.Cu) |
| Lebar segmen track | **0,20 mm** pada semua segmen yang ditemukan |
| Via | **0** |
| Copper zone | **1 zona GROUND pada F.Cu**, memiliki data filled polygon pada berkas PCB |
| Fabrikasi | Gerber top/bottom, solder mask, silkscreen, paste, outline, dan drill PTH/NPTH tersedia |
| Finish | `None` pada Gerber job file; finishing manufaktur belum ditetapkan |

Data di atas mendeskripsikan konfigurasi dan geometri yang disimpan di project, **bukan** konfirmasi kelayakan dari pabrik PCB.

## 4. Footprint yang dipakai

| Ref | Footprint KiCad | Teknologi |
|---|---|---|
| U1 | `Package_DIP:DIP-8_W7.62mm` | THT |
| LDR1 | `OptoDevice:R_LDR_5.1x4.3mm_P3.4mm_Vertical` | THT |
| D1 | `LED_THT:LED_D5.0mm` | THT |
| R1–R6 | `Resistor_THT:R_Axial_DIN0207_L6.3mm_D2.5mm_P7.62mm_Horizontal` | THT |
| C1 | `Capacitor_THT:C_Disc_D5.0mm_W2.5mm_P5.00mm` | THT |
| J1 | `Connector_Molex:Molex_KK-254_AE-6410-02A_1x02_P2.54mm_Vertical` | THT |

Seluruh pad komponen yang ditemukan bertipe `thru_hole`, sehingga jalur F.Cu dan B.Cu bisa terhubung melalui pad berlapis pada komponen yang sama. Karena itu, **0 via tidak berarti tidak ada jalur belakang**.

## 5. Prinsip penempatan dan routing

### 5.1 Placement

Posisi komponen di file mencakup LDR1 dekat sisi kiri, U1 di bagian tengah, rangkaian resistor di bagian atas/kanan, C1 pada bagian bawah, dan D1 di kanan bawah. Koneksi board mengikuti net dari schematic, termasuk `Sensor`, `VREF`, `OUT`, `+5V`, dan `GROUND`.

### 5.2 Routing

Desain memanfaatkan F.Cu (27 segmen) dan B.Cu (14 segmen), masing-masing dengan lebar 0,20 mm. Nilai tersebut harus dibandingkan dengan kemampuan pabrik, arus pada setiap jalur, dan clearance aktual; tidak boleh disimpulkan langsung sudah memenuhi DRC.

### 5.3 Copper zone

Terdapat satu copper zone bernama `GROUND` pada F.Cu, serta data polygon terisi dalam file. Fungsinya adalah menyediakan area tembaga yang terhubung pada net GROUND jika koneksi dan isolasinya valid.

### 5.4 Mechanical outline

Outline `Edge.Cuts` berupa persegi panjang, ukuran 58,5 × 46 mm. Job Gerber menyatakan ukuran 58,55 × 46,05 mm karena memperhitungkan lebar garis outline 0,05 mm; **ini bukan kontradiksi ukuran desain**.

## 6. Alur kerja pembuatan PCB (rekonstruksi dari hasil akhir)

1. Memastikan schematic telah diberi footprint dan memperbarui PCB dari schematic.
2. Memeriksa design outline, membangun perimeter board pada `Edge.Cuts`.
3. Menempatkan 11 footprint agar wiring logis dan dapat dirakit.
4. Melakukan routing pada F.Cu dan B.Cu, dengan seluruh segmen yang tersimpan memakai lebar 0,20 mm.
5. Menambahkan ground copper zone pada F.Cu dan mengisi zone.
6. Meninjau layer mask, silkscreen, pad, dan aturan mekanis.
7. Menjalankan **Inspect → Design Rules Checker**. **Tidak ada report DRC pada file unggahan sehingga status kelulusan DRC belum dapat dipastikan.**
8. Mengekspor Gerber/Excellon drill dan mengecek kesesuaian layer dengan Gerber Viewer.

*Ini merupakan deskripsi tahapan teknik yang konsisten dengan file final, bukan log urutan klik yang dibuktikan oleh file.*

## 7. Gerber dan drill yang disertakan

Semua berkas di folder [Gerber-and-Drill](../project-files/Gerber-and-Drill/) berasal dari upload pengguna.

| Layer / keluaran | File |
|---|---|
| Front copper | `*-F_Cu.gbr` |
| Back copper | `*-B_Cu.gbr` |
| Front / back mask | `*-F_Mask.gbr`, `*-B_Mask.gbr` |
| Front / back silkscreen | `*-F_Silkscreen.gbr`, `*-B_Silkscreen.gbr` |
| Front / back paste | `*-F_Paste.gbr`, `*-B_Paste.gbr` |
| Board outline | `*-Edge_Cuts.gbr` |
| Excellon plated drill | `*-PTH.drl` |
| Excellon non-plated drill | `*-NPTH.drl` |
| Gerber job metadata | `*-job.gbrjob` |

**Catatan:** berkas front/back paste hanya berisi header/metadata tanpa gambar aperture atau objek plot. File drill NPTH juga tidak mencantumkan koordinat lubang; seluruh 28 koordinat lubang yang tercantum berada pada file PTH. Verifikasi ulang hasil Gerber Viewer sebelum mengirim file ke fabrikator.

## 8. Pemeriksaan akhir dan hal yang masih terbuka

- [ ] Jalankan DRC pada file PCB dan simpan hasilnya (jumlah error/warning).
- [ ] Bandingkan jumlah pad, net, dan layer pada PCB dengan schematic saat **Update PCB from Schematic**.
- [ ] Pastikan ground zone benar-benar terisi dan clearance tidak bermasalah.
- [ ] Tinjau akurasi footprint terhadap komponen yang akan dipasang (khususnya LDR dan konektor).
- [ ] Pastikan posisi anoda/katoda D1 dan pin 1 LM393 sesuai komponen fisik.
- [ ] Buka Gerber dan drill dalam Gerber Viewer, periksa outline dan diameter lubang.
- [ ] Tinjau DRC setelah perubahan apa pun sebelum produksi.
- [ ] Catat hasil uji PCB fisik (jika sudah diproduksi), termasuk tegangan pada `Sensor`, `VREF`, dan `OUT`.

## 9. Kesimpulan

Sumber desain menunjukkan PCB **2-layer berisi 11 footprint through-hole** yang mengimplementasikan rangkaian LM393 pendeteksi cahaya. Jalur terlihat pada kedua sisi copper dan file output Gerber/drill telah tersedia. Data tersebut mengonfirmasi desain tersimpan dan output dibuat, tetapi **belum mengonfirmasi DRC bersih, manufaktur, maupun fungsi alat secara fisik**.

[← Beginner Index](../README.md) · [Kembali ke Schematic Design](../01-Schematic-Design/README.md)
