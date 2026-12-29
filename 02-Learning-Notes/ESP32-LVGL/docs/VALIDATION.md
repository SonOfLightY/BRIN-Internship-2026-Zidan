# Engineering Validation Summary

## Test Overview

- Experiment: 18 - Standalone HMI Validation
- Test date: 2026-12-29
- Hardware: ESP32-2432S024C
- LVGL version: 9.3.0
- Data source: Simulation
- Status: Accepted with documented procedural deviation

## Firmware Resource Utilization

| Parameter | Result |
|:--|--:|
| Static RAM | 104324 bytes |
| Static RAM utilization | 31.8% |
| Application flash | 619225 bytes |
| Application flash utilization | 47.2% |
| Firmware binary | 625440 bytes |

## Runtime Validation

| Parameter | Observed result |
|:--|--:|
| Final observed uptime | 1055.440 seconds |
| Navigation stress test | 10 complete cycles |
| Total navigation events | 57 |
| Successful I2C reads at last report | 46993 |
| I2C failures at last report | 0 |
| Invalid coordinates at last report | 0 |
| ESP32 free heap | 252736 bytes |
| Minimum ESP32 free heap | 222992 bytes |
| Minimum observed LVGL free memory | 34080 bytes |
| LVGL fragmentation | 4% |
| History capacity | 60 samples |
| Source integrity | 10/10 PASS |

## Functional Verification

- TFT display initialization.
- I2C touchscreen initialization.
- LVGL display and input integration.
- Four-screen navigation.
- Simulated modem power control.
- Sampling pause and resume.
- History reset and rolling history.
- Signal visualization.
- Runtime memory monitoring.

## Validation Limitations

- HOME endurance was approximately 284 seconds,
  below the intended 300-second duration.
- Serial logging contained a gap of approximately
  432 seconds between capture sessions.
- The endurance result was accepted with a documented
  procedural deviation.
- No progressive memory loss was observed in the
  available status reports.
- UART and actual modem operation were not tested.
- Raw serial logs and factory firmware are not included
  in this initial source publication.
- Complete build warning review remains pending.

## Source Integrity

The ten baseline source and configuration files were
verified against the Experiment 17 baseline using SHA-256.

See:

[Experiment 18](../experiments/18-Standalone-HMI-Validation/)

## Supporting Evidence

[Runtime Evidence](evidence/README.md)
