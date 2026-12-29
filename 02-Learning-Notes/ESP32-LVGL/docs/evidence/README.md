# Experiment 18 - Supporting Evidence

These files contain selected structured runtime records
from physical ESP32 hardware testing.

The application uses simulated Cellular Gateway telemetry.

## Evidence Inventory

| Original capture | Published extract | Records |
|:--|:--|--:|
| device-monitor-261229-141448.log | [Experiment18_Runtime_Capture_01.txt](Experiment18_Runtime_Capture_01.txt) | 928 |
| device-monitor-261229-143042.log | [Experiment18_Runtime_Capture_02.txt](Experiment18_Runtime_Capture_02.txt) | 429 |

## Evidence Limitations

- These files are extracts, not complete raw serial logs.
- Non-application serial output has been excluded.
- There is a recording gap between capture sessions.
- The sample counter continued during the recording gap.
- The HOME endurance duration was below the planned target.
- No actual SIM800L or UART integration was tested.

See [Engineering Validation Summary](../VALIDATION.md).
