# Advanced KiCad — Berkas Proyek Asli

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

**Proyek:** ESP32-S3 multisensor carrier board (studi kasus dari skripsi pribadi)  
**Perangkat lunak EDA:** KiCad 10.0  
**Pengelola:** Zidan Fadil Yahya

[← Ringkasan Advanced](../README.md) · [Advanced Schematic](../01-Schematic-Design/README.md) · [Advanced PCB](../02-PCB-Design/README.md)

## Berkas sumber

Folder [`source/`](source/) berisi tiga berkas native KiCad dengan **nama dasar (*basename*) asli yang sama**:

- `.kicad_pro` — pengaturan proyek
- `.kicad_sch` — schematic yang dapat diedit
- `.kicad_pcb` — layout PCB yang dapat diedit

**Cara membuka:** Unduh isi folder `source/`, pertahankan ketiga berkas dalam satu folder, kemudian buka berkas `.kicad_pro` menggunakan KiCad 10.0.

## Keluaran manufaktur

- [`manufacturing/gerber/`](manufacturing/gerber/) — berkas F.Cu, B.Cu, solder mask, paste, silkscreen, Edge.Cuts, serta Gerber job
- [`manufacturing/drill/`](manufacturing/drill/) — berkas pengeboran PTH dan NPTH

Berkas tersebut hanya mendokumentasikan **persiapan fabrikasi**, bukan bukti bahwa PCB telah diproduksi atau lulus pengujian fisik. Sebelum melakukan pemesanan, periksa kembali seluruh berkas hasil ekspor, ukuran lubang, batasan desain, dan susunan lapisan PCB (*board stackup*) bersama produsen PCB yang akan digunakan.

## Catatan custom library

File schematic menyimpan simbol kustom yang digunakan pada desain, sedangkan file PCB menyimpan definisi footprint yang sudah ditempatkan. Library simbol asli yang dapat digunakan kembali, yaitu `BRIN_Custom.kicad_sym`, dan berkas `.pretty/*.kicad_mod` **tidak disertakan sebagai berkas terpisah** dalam paket ini.

Berkas library tersebut dapat ditambahkan apabila tersedia dan dapat didistribusikan. Penggunaan nama library `BRIN_Custom` **tidak berarti proyek ini merupakan repository resmi BRIN**.

## Status validasi

Bukti pemeriksaan Advanced terdapat pada dokumentasi yang ditautkan:

| Pemeriksaan | Hasil yang terdokumentasi | Catatan |
|:--|:--|:--|
| **ERC** | **Lulus:** 0 pelanggaran dilaporkan; 4 *ignored tests* | Empat aturan pengujian diabaikan dalam konfigurasi saat screenshot diambil |
| **DRC** | **Lulus:** 0 pelanggaran, 0 *unconnected items*, 0 masalah *schematic parity* | Hasil berdasarkan screenshot sebelumnya |

Hasil tersebut berasal dari screenshot yang telah disertakan sebelumnya. **Paket berkas ini belum diperiksa ulang secara independen** menggunakan mesin ERC atau DRC KiCad. Hasil tersebut juga bukan bukti pengujian hardware fisik.

## Catatan Kepemilikan dan Publikasi

Repository ini merupakan portofolio pembelajaran dan pengembangan pribadi selama menjalani program magang di BRIN, bukan repository resmi lembaga. Dokumentasi yang dipublikasikan dibatasi pada materi pribadi.

---

[← Kembali ke Advanced](../README.md) · [Kembali ke Learning Hub](../../README.md)
