# Experiment 16 — LVGL Modular HMI Architecture

[Indonesia](README.md) | [English](README.en.md) | [Project index](../../README.en.md)

Refactored hardware, app, UI and configuration modules; basic HMI behavior retained. Application model remains LVGL-dependent at this stage. Historical test evidence; no attributable dedicated photos.

All network and signal states are simulated, not measurements from a physical modem.

## Source / Evidence

- [`platformio.ini`](platformio.ini)
- [`scripts/lvgl_xtensa_fix.py`](scripts/lvgl_xtensa_fix.py)
- [`src/app.cpp`](src/app.cpp)
- [`src/app.hpp`](src/app.hpp)
- [`src/config.hpp`](src/config.hpp)
- [`src/hardware.cpp`](src/hardware.cpp)
- [`src/hardware.hpp`](src/hardware.hpp)
- [`src/main.cpp`](src/main.cpp)
- [`src/ui.cpp`](src/ui.cpp)
- [`src/ui.hpp`](src/ui.hpp)
- [TN35 engineering evidence](../../docs/evidence/TN35/README.md)
- [Image provenance](../../docs/TN35_TN36_IMAGE_PROVENANCE.tsv)

## Architecture

```mermaid
flowchart TD
    M[main.cpp] --> H[hardware]
    M --> A[app]
    M --> U[ui]
    H --> C[config]
    A --> C
    U --> C
```

Conceptual module structure derived from source files; not a runtime trace.
