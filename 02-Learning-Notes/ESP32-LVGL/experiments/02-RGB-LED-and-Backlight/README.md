# Experiment 02 — RGB LED and Backlight

[Bahasa Indonesia](README.md) | [English](README.en.md)

## Tujuan

Verifikasi RGB LED aktif-LOW (GPIO4/16/17) dan backlight GPIO27 dengan PWM 5 kHz, resolusi 8 bit. Setiap kondisi ditahan selama 2 detik.

## Bukti foto perangkat fisik

Foto pengujian ulang disediakan pada 30 Desember 2026; waktu capture asli tidak diverifikasi independen. Label menunjukkan kondisi yang diperintahkan firmware, bukan hasil pengukuran kolorimetri.

### RGB LED

| Initial | RED | GREEN |
|:--:|:--:|:--:|
| [![Initial](images/01-initial.jpg)](images/01-initial.jpg) | [![RED](images/02-red.jpg)](images/02-red.jpg) | [![GREEN](images/03-green.jpg)](images/03-green.jpg) |

| BLUE | YELLOW | CYAN |
|:--:|:--:|:--:|
| [![BLUE](images/04-blue.jpg)](images/04-blue.jpg) | [![YELLOW](images/05-yellow.jpg)](images/05-yellow.jpg) | [![CYAN](images/06-cyan.jpg)](images/06-cyan.jpg) |

| MAGENTA | WHITE (expected) | OFF |
|:--:|:--:|:--:|
| [![MAGENTA](images/07-magenta.jpg)](images/07-magenta.jpg) | [![WHITE (expected)](images/08-white.jpg)](images/08-white.jpg) | [![OFF](images/09-off.jpg)](images/09-off.jpg) |
### Backlight — ascending

| 0% | 25% | 50% |
|:--:|:--:|:--:|
| [![0%](images/10-pwm-0-up.jpg)](images/10-pwm-0-up.jpg) | [![25%](images/11-pwm-25-up.jpg)](images/11-pwm-25-up.jpg) | [![50%](images/12-pwm-50-up.jpg)](images/12-pwm-50-up.jpg) |

| 75% | 100% |  |
|:--:|:--:|:--:|
| [![75%](images/13-pwm-75-up.jpg)](images/13-pwm-75-up.jpg) | [![100%](images/14-pwm-100.jpg)](images/14-pwm-100.jpg) |   |
### Backlight — descending

| 75% | 50% | 25% |
|:--:|:--:|:--:|
| [![75%](images/15-pwm-75-down.jpg)](images/15-pwm-75-down.jpg) | [![50%](images/16-pwm-50-down.jpg)](images/16-pwm-50-down.jpg) | [![25%](images/17-pwm-25-down.jpg)](images/17-pwm-25-down.jpg) |

| 0% |  |  |
|:--:|:--:|:--:|
| [![0%](images/18-pwm-0-down.jpg)](images/18-pwm-0-down.jpg) |   |   |

**Catatan:** kondisi WHITE terlihat cenderung magenta pada foto. Foto tingkat PWM menunjukkan perubahan visual, bukan pengukuran luminansi atau duty cycle dengan osiloskop. Penyebab penyimpangan warna belum ditetapkan.

## Reproduksi

Dari direktori experiment ini, verifikasi target board dan COM port terlebih dahulu. Upload akan mengganti firmware yang sedang berjalan; simpan baseline pemulihan sebelum upload.

```powershell
pio run
pio run -t upload
pio device monitor --port COM7 --baud 115200
```

- [platformio.ini](platformio.ini)
- [Source code](src/main.cpp)
- [LVGL Learning Hub](../../README.md)
- [Image provenance](../../docs/TN30_IMAGE_PROVENANCE.tsv)
