# ESP32-S3 — GDB Fundamental

[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md) · [Learning Hub](../README.en.md)

**Baseline:** 28 December 2026. Proposed TN 29: *Fundamentals of ESP32-S3 Hardware Debugging Using GDB, OpenOCD, and Visual Studio Code*. Personal learning documentation, not official BRIN documentation.

## Objective and configuration

Validate execution control, symbol and data inspection on physical hardware through native USB JTAG. The `gdb_counter` laboratory increments `counter`, calculates `result = counter * 2`, prints the values and delays the task for one second.

| Parameter | Observed baseline |
|---|---|
| ESP32-S3 | QFN56 rev v0.2, dual-core, runtime CPU 160 MHz |
| Flash / PSRAM | 16 MB / 8 MB detected by Esptool; PSRAM not enabled or tested |
| Flash mode / clock | DIO / 40 MHz |
| ESP-IDF / Esptool | 6.1.1 / 5.7.0 |
| GDB | esp-gdb 17.1_20260402 |
| OpenOCD | 0.12.0-esp32-20260831 |
| VS Code ESP-IDF Extension | 2.3.0 |
| Optimization / console | -O0 / USB Serial/JTAG |
| Local port | COM12 (test machine example) |

## Files

- [Firmware and configuration](project-files/gdb_counter/)
- [Troubleshooting and limits](verification/troubleshooting.md)
- [Test evidence summary](verification/results.md)
- [Build, flash and monitor log](verification/terminal-logs/rebuild-flash-monitor.txt)
- [Integrity manifest](verification/SHA256SUMS.txt) · [Provenance](verification/provenance.md)

## Reproduction

1. Install/activate ESP-IDF 6.1.1 and the ESP32-S3 toolchain. Open `project-files/gdb_counter` directly in VS Code. Select the local ESP-IDF setup and actual USB Serial/JTAG port; let the extension regenerate local Clangd paths if needed. Do not reselect an already-correct `esp32s3` target: it may replace `sdkconfig` and clean the build.
2. Use the supplied `sdkconfig` as the tested configuration snapshot. The new minimal `sdkconfig.defaults` has not been independently tested in a fresh regeneration. Verify target, -O0, DIO, 40 MHz, 16 MB and USB Serial/JTAG console. Adapt flash size to the actual board using `flash-id`.
3. Back up existing firmware if needed and keep it private. Flash only with authorization to overwrite. Replace COM12 with the correct port. Exit the monitor using Ctrl+].
4. Build, flash and monitor; then run OpenOCD in terminal one. Keep it running. Start GDB in terminal two using the ELF from the same build, and enter the GDB commands below.

```powershell
$env:IDF_TARGET = "esp32s3"
idf.py build
idf.py -p COM12 flash
idf.py -p COM12 monitor
```

```powershell
openocd -f board/esp32s3-builtin.cfg
```

```powershell
xtensa-esp32s3-elf-gdb .\build\gdb_counter.elf
```

```gdb
set pagination off
target remote localhost:3333
monitor reset halt
maintenance flush register-cache
set remote hardware-watchpoint-limit 2
thbreak app_main
continue
print counter
print result
```

After hitting the breakpoint, use `next`, `step`, `finish`, `info args`, `info locals`, `backtrace`, `frame`, `print`, `x/8xb &counter`, `set variable counter = 100`, a conditional hardware breakpoint, and `watch counter` in the relevant program context. See [results](verification/results.md) for observed values.

## VS Code GUI

End the CLI GDB session (`delete`, `detach`, `quit`) and the old OpenOCD process (Ctrl+C). Start a single manual OpenOCD instance as above. Select **ESP32-S3 Manual OpenOCD**, set a breakpoint on line 26, then press F5. The combination of `runOpenOCD: false` and `initialBreakpoint: ""` was observed to work for breakpoints, Watch and stepping. Use the Run and Debug panel and Step Into/Over/Out toolbar. Do not run an independent GDB CLI client concurrently with the GUI adapter.

![GUI Step Into](assets/screenshots/01-gui-step-into.webp)
![GUI Step Over](assets/screenshots/02-gui-step-over.webp)
![GUI return to app_main](assets/screenshots/03-gui-return.webp)

## Validation limits

Fundamental CLI and GUI were tested on one board. GUI conditional breakpoint (Step 24), advanced memory, FreeRTOS task analysis, multicore analysis and ESP32-C3 remain untested. The precise root cause of automatic OpenOCD failure was not isolated. The original flash backup was read and hashed but restore was not tested; it is excluded. This portable package has not been independently rebuilt after sanitization.
