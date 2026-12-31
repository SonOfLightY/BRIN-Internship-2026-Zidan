# Experiment 16 — LVGL Modular HMI Architecture

[Indonesia](README.md) | [English](README.en.md) | [Project index](../../README.md)

Refactoring ke modul `hardware`, `app`, `ui` dan `config`; perilaku HMI dasar dipertahankan. Application model pada tahap ini masih terkait LVGL. Bukti pengujian historis; tidak ada foto khusus yang dapat diatribusikan.

Seluruh status jaringan dan sinyal merupakan simulasi, bukan hasil pengukuran modem fisik.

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
