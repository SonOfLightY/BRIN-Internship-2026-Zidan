# ESP32 LVGL Learning Notes

**Pilih Bahasa / Choose Language**

[Bahasa Indonesia](README.md) |
[English](README.en.md)

## Overview

Dokumentasi pembelajaran embedded graphics, TFT display,
capacitive touchscreen, dan LVGL menggunakan
ESP32-2432S024C.

Pembelajaran dilakukan secara bertahap melalui 18 experiment
independen, mulai dari karakterisasi hardware hingga
pengembangan dan validasi standalone Cellular Gateway HMI.

Proyek ini merupakan pembelajaran engineering pribadi
selama menjalani program magang di BRIN, bukan dokumentasi
atau repository resmi BRIN.

## Learning Objectives

- Memahami karakteristik ESP32 dan TFT Display.
- Mengimplementasikan komunikasi SPI dan I2C.
- Memahami RGB565 dan optimasi rendering.
- Mengintegrasikan capacitive touchscreen dengan LVGL.
- Mengimplementasikan widget dan event-driven interface.
- Mengembangkan visualisasi data dan multi-screen HMI.
- Memisahkan hardware, application model, dan UI.
- Melakukan pengujian performa dan stabilitas firmware.

## Hardware and Software

| Component | Specification |
|:--|:--|
| Display board | ESP32-2432S024C |
| Microcontroller | ESP32-D0WD-V3 |
| Display driver | ILI9341 |
| Display resolution | 320 x 240 landscape |
| Color format | RGB565 |
| Touch interface | I2C, address 0x15 |
| Touch controller ID | 0xB7, consistent with CST820 |
| Development environment | Visual Studio Code |
| Build system | PlatformIO |
| Framework | Arduino |
| Platform package | espressif32 9.0.0 |
| Graphics library | TFT_eSPI 2.5.43 |
| GUI framework | LVGL 9.3.0 |

## Learning Roadmap

| Phase | Materi | Experiment |
|:--|:--|:--|
| 00-01 | Hardware and display fundamentals | 01-07 |
| 02 | Capacitive touchscreen | 08-10 |
| 03 | LVGL porting and initialization | 11 |
| 04 | Widgets and styling | 12 |
| 05 | Events and user interaction | 13 |
| 06 | Data visualization | 14 |
| 07 | Multi-screen interface | 15 |
| 08 | Modular HMI and validation | 16-18 |

<!-- TN30-GALLERY-START -->
## Galeri Pengujian Hardware

Bukti perangkat fisik dari Experiment 01–03. Klik foto untuk membuka README experiment dan galeri lengkap. Foto 02–03 merupakan bukti verifikasi ulang yang disediakan 30 Desember 2026, bukan pengukuran akurasi warna.

| Hardware / Diagnostics | RGB LED |
|:--:|:--:|
| [![ESP32 board](experiments/01-System-Diagnostics/images/board-front-back.jpg)](experiments/01-System-Diagnostics/README.md) | [![RGB red](experiments/02-RGB-LED-and-Backlight/images/02-red.jpg)](experiments/02-RGB-LED-and-Backlight/README.md) |

| Backlight PWM | TFT full-screen fill |
|:--:|:--:|
| [![PWM 50 percent](experiments/02-RGB-LED-and-Backlight/images/12-pwm-50-up.jpg)](experiments/02-RGB-LED-and-Backlight/README.md) | [![TFT green](experiments/03-TFT-and-SPI-Initialization/images/02-green.jpg)](experiments/03-TFT-and-SPI-Initialization/README.md) |

- [Experiment 01](experiments/01-System-Diagnostics/README.md)
- [Experiment 02](experiments/02-RGB-LED-and-Backlight/README.md)
- [Experiment 03](experiments/03-TFT-and-SPI-Initialization/README.md)

<!-- TN30-GALLERY-END -->

<!-- TN31-GALLERY-START -->
## Galeri Rendering Grafis dan HMI

Experiment 04–07: bukti perangkat TFT; telemetri merupakan simulasi. Klik gambar untuk membuka galeri experiment.

| RGB565 Color Fundamentals | Graphics Primitives and HMI |
|:--:|:--:|
| [![Color Palette](experiments/04-RGB565-Color-Fundamentals/images/01-color-palette.jpg)](experiments/04-RGB565-Color-Fundamentals/README.md) | [![ONLINE](experiments/05-Graphics-Primitives-and-HMI/images/01-online.jpg)](experiments/05-Graphics-Primitives-and-HMI/README.md) |

| Text Rendering and Typography | Rendering Optimization and Benchmark |
|:--:|:--:|
| [![ONLINE 100%](experiments/06-Text-Rendering-and-Typography/images/01-online-100.jpg)](experiments/06-Text-Rendering-and-Typography/README.md) | [![ONLINE — offset 37 s](experiments/07-Rendering-Optimization-and-Benchmark/images/01-dashboard-online.png)](experiments/07-Rendering-Optimization-and-Benchmark/README.md) |

[Data benchmark, ekstrak historis dan audit numerik](docs/evidence/TN31/README.md)

<!-- TN31-GALLERY-END -->

<!-- TN32-GALLERY-START -->
## Galeri Pengujian Capacitive Touchscreen

Experiment 08–10: deteksi I2C, koordinat mentah, mapping dan tombol simulasi.

| I2C Discovery | Raw Touch | Interactive HMI |
|:--:|:--:|:--:|
| [![I2C scan](experiments/08-Capacitive-Touchscreen/images/01-hardware-i2c-scan.jpg)](experiments/08-Capacitive-Touchscreen/README.md) | [![Raw touch](experiments/09-Touch-Controller-and-Raw-Coordinates/images/03-center.jpg)](experiments/09-Touch-Controller-and-Raw-Coordinates/README.md) | [![Button ON](experiments/10-Touch-Mapping-and-Interactive-HMI/images/02-button-on.jpg)](experiments/10-Touch-Mapping-and-Interactive-HMI/README.md) |

[TN32 Engineering Evidence](docs/evidence/TN32/README.md)

<!-- TN32-GALLERY-END -->

<!-- TN33-GALLERY-START -->

## Validasi porting LVGL — Experiment 11

[Galeri Experiment 11](experiments/11-LVGL-Porting-and-Initialization/README.md) | [TN33 Engineering Evidence](docs/evidence/TN33/README.md)

[![LVGL click counter](experiments/11-LVGL-Porting-and-Initialization/images/03-clicks-10.jpg)](experiments/11-LVGL-Porting-and-Initialization/README.md)

Sepuluh klik dan pengamatan idle nominal 125 detik; tidak ada failed reads atau invalid coordinates pada retest.

<!-- TN33-GALLERY-END -->

<!-- TN34-GALLERY-START -->

## Validasi widget, event dan visualisasi data LVGL — Experiment 12–14

[Engineering evidence TN34](docs/evidence/TN34/README.md) | [Image provenance](docs/TN34_IMAGE_PROVENANCE.tsv)

[Experiment 12](experiments/12-LVGL-Widgets-and-Styling/README.md)

[![Physical click counter 11](experiments/12-LVGL-Widgets-and-Styling/images/08-clicks-11.jpg)](experiments/12-LVGL-Widgets-and-Styling/README.md)

[Experiment 13](experiments/13-LVGL-Events-and-User-Interaction/README.md)

[![ON, 100%, SIGNAL AVAILABLE](experiments/13-LVGL-Events-and-User-Interaction/images/05-power-on-full.jpg)](experiments/13-LVGL-Events-and-User-Interaction/README.md)

[Experiment 14](experiments/14-LVGL-Data-Visualization/README.md)

[![Running, 65 samples, history 60/60](experiments/14-LVGL-Data-Visualization/images/03-running-history-60.jpg)](experiments/14-LVGL-Data-Visualization/README.md)

<!-- TN34-GALLERY-END -->

<!-- TN35-TN36-GALLERY-START -->
## Galeri Multi-Screen dan Standalone HMI

Experiment 15 retest 31 Desember 2026; foto HMI final adalah evidence bersama Experiment 17/18 tanpa identitas sesi pasti. Seluruh status jaringan disimulasikan.

| Multi-screen HMI | Cellular Gateway HMI (SIM) |
|:--:|:--:|
| [![HOME](experiments/15-LVGL-Multi-Screen-Interface/images/04-home-running.jpg)](experiments/15-LVGL-Multi-Screen-Interface/README.md) | [![ONLINE](shared-evidence/cellular-gateway-hmi/images/05-online-47.jpg)](shared-evidence/cellular-gateway-hmi/README.md) |

- [Experiment 15](experiments/15-LVGL-Multi-Screen-Interface/README.md)
- [Experiment 16](experiments/16-LVGL-Modular-HMI-Architecture/README.md)
- [Experiment 17](experiments/17-Cellular-Gateway-HMI-Finalization/README.md)
- [Experiment 18](experiments/18-Standalone-HMI-Validation/README.md)
- [TN35 evidence](docs/evidence/TN35/README.md)
- [TN36 evidence](docs/evidence/TN36/README.md)

<!-- TN35-TN36-GALLERY-END -->

## Experiment Index

| No. | Experiment | Materi |
|:--|:--|:--|
| 01 | [System Diagnostics](experiments/01-System-Diagnostics/) | Diagnostik sistem dan karakterisasi ESP32 |
| 02 | [RGB LED and Backlight](experiments/02-RGB-LED-and-Backlight/) | Pengujian RGB LED dan backlight PWM |
| 03 | [TFT and SPI Initialization](experiments/03-TFT-and-SPI-Initialization/) | Inisialisasi TFT dan komunikasi SPI |
| 04 | [RGB565 Color Fundamentals](experiments/04-RGB565-Color-Fundamentals/) | Representasi warna RGB565 |
| 05 | [Graphics Primitives and HMI](experiments/05-Graphics-Primitives-and-HMI/) | Primitif grafis dan prototipe HMI |
| 06 | [Text Rendering and Typography](experiments/06-Text-Rendering-and-Typography/) | Rendering teks dan tipografi |
| 07 | [Rendering Optimization and Benchmark](experiments/07-Rendering-Optimization-and-Benchmark/) | Optimasi rendering dan benchmark |
| 08 | [Capacitive Touchscreen](experiments/08-Capacitive-Touchscreen/) | Pemindaian perangkat I2C touchscreen |
| 09 | [Touch Controller and Raw Coordinates](experiments/09-Touch-Controller-and-Raw-Coordinates/) | Identifikasi controller dan koordinat mentah |
| 10 | [Touch Mapping and Interactive HMI](experiments/10-Touch-Mapping-and-Interactive-HMI/) | Pemetaan koordinat dan interaksi touchscreen |
| 11 | [LVGL Porting and Initialization](experiments/11-LVGL-Porting-and-Initialization/) | Porting LVGL dan integrasi driver |
| 12 | [LVGL Widgets and Styling](experiments/12-LVGL-Widgets-and-Styling/) | Widget dan reusable styles |
| 13 | [LVGL Events and User Interaction](experiments/13-LVGL-Events-and-User-Interaction/) | Event handling dan interaksi pengguna |
| 14 | [LVGL Data Visualization](experiments/14-LVGL-Data-Visualization/) | Gauge, chart, dan visualisasi telemetri |
| 15 | [LVGL Multi Screen Interface](experiments/15-LVGL-Multi-Screen-Interface/) | Antarmuka multi-screen |
| 16 | [LVGL Modular HMI Architecture](experiments/16-LVGL-Modular-HMI-Architecture/) | Pemisahan hardware, application, dan UI |
| 17 | [Cellular Gateway HMI Finalization](experiments/17-Cellular-Gateway-HMI-Finalization/) | Finalisasi model aplikasi Cellular Gateway |
| 18 | [Standalone HMI Validation](experiments/18-Standalone-HMI-Validation/) | Validasi standalone HMI |

## Final HMI Architecture

```mermaid
flowchart TD
    A[Simulated Gateway Telemetry] --> B[Application Model]
    B --> C[LVGL UI Module]
    C --> D[Display Driver]
    D --> E[TFT Display]
    F[Capacitive Touchscreen] --> G[Touch Driver]
    G --> C
    C --> B
```

HMI menggunakan empat halaman utama:

| Screen | Function |
|:--|:--|
| HOME | Monitoring status modem dan konektivitas |
| DATA | Visualisasi CSQ, RSSI, dan signal history |
| DIAG | Informasi diagnostik sistem |
| SET | Kontrol simulasi power, sampling, dan history |

## Validation Results

Lihat [Engineering Validation Summary](docs/VALIDATION.md)
untuk hasil pengujian dan keterbatasannya.

Baseline standalone HMI: **v1.0.0**.

Seluruh status modem dan konektivitas masih menggunakan
simulasi. Integrasi UART dengan ESP32-S3 Cellular Gateway
belum dilakukan.

## Reproducing the Experiments

Setiap experiment memiliki konfigurasi PlatformIO independen.

Dari direktori ESP32-LVGL, contoh build:

```powershell
pio run -d "experiments/18-Standalone-HMI-Validation"
```

Upload firmware:

```powershell
pio run -d "experiments/18-Standalone-HMI-Validation" -t upload
```

Serial monitor:

```powershell
pio device monitor --port COM7 --baud 115200
```

Sesuaikan COM port dan periksa kompatibilitas hardware
sebelum melakukan upload.

## Technical Notes

Lima Technical Note LVGL direncanakan sebagai TN 30-34.
Dokumen tersebut belum dipublikasikan.

## Next Development

Integrasi UART, pertukaran telemetri aktual, command
acknowledgment, communication timeout, dan recovery.

## Navigation

- [Engineering Learning Hub](../README.md)
- [Repository utama](../../README.md)

<!-- TN37-ESP-NOW-START -->

## ESP-NOW standalone communication — Experiment 19–21

The next communication phase uses ESP-NOW between the gateway and HMI boards; cellular telemetry remains simulated. No LVGL integration or application ACK in these experiments.

- [Experiment 19 — ESP NOW Fundamentals](experiments/19-ESP-NOW-Fundamentals/README.md)
- [Experiment 20 — ESP NOW Structured Telemetry](experiments/20-ESP-NOW-Structured-Telemetry/README.md)
- [Experiment 21 — ESP NOW Payload Validation](experiments/21-ESP-NOW-Payload-Validation/README.md)
- [TN37 engineering evidence](docs/evidence/TN37/README.md)

![Experiment 21 validation](experiments/21-ESP-NOW-Payload-Validation/images/04-rejection-and-final.png)

<!-- TN37-ESP-NOW-END -->
