# Source integrity and conversion note

This package was produced from the supplied KiCad 10 source files **without editing their contents**. The three project files were renamed in the repository copy so KiCad can open them under one base name. The original `.kicad_pro`, `.kicad_sch` and `.kicad_pcb` bytes were preserved.

A reconstructed symbol library was taken from the schematic `lib_symbols` definitions and four footprint sources were copied from the supplied `.kicad_mod` files. Library **tables only** were newly authored to use `${KIPRJMOD}`. This portability arrangement is not yet verified in the KiCad GUI.

| Original supplied file | Repository copy | SHA-256 of both |
|---|---|---|
| `ESP32-S3 Cellular Communication Gateway V0.3(1).kicad_pro` | `hardware/ESP32-S3-Cellular-Communication-Gateway.kicad_pro` | `a1a51d62dbf0655d4b737118a82e749fe2c32c2f505ea848223bb36e8f523898` |
| `ESP32-S3 Cellular Communication Gateway V0.3(3).kicad_sch` | `hardware/ESP32-S3-Cellular-Communication-Gateway.kicad_sch` | `a84680ec112b5e5082c92ddcce549ffcf363f759f73ee39575c85852d2edea40` |
| `ESP32-S3 Cellular Communication Gateway V0.3(5).kicad_pcb` | `hardware/ESP32-S3-Cellular-Communication-Gateway.kicad_pcb` | `d667e718a9b5f60a3f8b5030a8585e285744349a1b7d4d9e9bb31eaf10e73462` |

Excluded from review package: KiCad lock and local preference files (`.lck`, `.kicad_prl`), prior absolute-path `fp-lib-table`, backup (`.bak`) files, Gerbers and drill outputs.

No KiCad CLI is available in the preparation environment. No ERC, DRC, or physical tests were performed for this packaged copy. Any review of rule-check results must use new KiCad outputs.
