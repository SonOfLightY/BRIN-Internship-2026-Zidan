# Experiment 02 — RGB LED and Backlight

[Bahasa Indonesia](README.md) | [English](README.en.md)

## Objective

Verify active-low RGB LEDs (GPIO4/16/17) and GPIO27 backlight using 5 kHz, 8-bit PWM. Each state is held for 2 seconds.

## Physical hardware evidence

Reverification photographs supplied on 30 December 2026; original capture time has not been independently verified. Labels indicate commanded states, not colorimetric measurements.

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

**Note:** the commanded WHITE state appears magenta in the photograph. PWM photographs show visual changes, not measured luminance or oscilloscope duty cycle. The cause of the color discrepancy is unconfirmed.

## Reproduction

From this experiment directory, verify the board and serial port first. Upload replaces the running firmware; preserve a recovery baseline before uploading.

```powershell
pio run
pio run -t upload
pio device monitor --port COM7 --baud 115200
```

- [platformio.ini](platformio.ini)
- [Source code](src/main.cpp)
- [LVGL Learning Hub](../../README.en.md)
- [Image provenance](../../docs/TN30_IMAGE_PROVENANCE.tsv)
