# Provenance and packaging notes

Original archive: `TN29-Engineering-Files-20261228-104452.zip` (19,629 bytes), SHA256 `8aeb66e52b515a14626e3f5e221f08665905f83aeafb975ea0723706dcdcd15e`. ZIP CRC check passed; all eight entries were read. No firmware backup, build directory or credentials detected in the eight reviewed files. This is not a guarantee that other local files are safe to publish.

- Six original engineering files preserved byte-for-byte: `.clangd`, root and main `CMakeLists.txt`, `main/gdb_counter.c`, `sdkconfig`, `.vscode/launch.json`.
- `.vscode/settings.json`: removed host-specific setup path, clangd executable path, COM12 and USB location `4-1`; changed compile commands path to workspace-relative. `.vscode/c_cpp_properties.json`: changed compile commands path to workspace-relative. Re-select local setup and port as appropriate; the portable variants have not been run on hardware.
- `sdkconfig.defaults` is a new minimal convenience configuration; `sdkconfig` remains the authoritative tested snapshot. `.gitignore`, bilingual READMEs, troubleshooting and evidence summary are new.
- The three GUI screenshots are original uploaded WebP bytes; generic laboratory paths visible, no MAC or credentials visible in the selected frames. The rebuild/flash/monitor log has the MAC redacted. No original firmware dump is included. Keep the original archive private.
- Historical source file SHA256 values follow. Manifest `SHA256SUMS.txt` describes the packaged module (excluding the manifest itself). No new hardware test was performed during packaging.

| Original path | SHA256 |
|---|---|
| `.clangd` | `b64f692298e718f35ed78bfdff2d4eccba2d5f8e7b995a119a7cfffba463b931` |
| `CMakeLists.txt` | `5bc5eb471f1644401b631ee1916063511ad756367a1613300a8486bb4fa7e84f` |
| `sdkconfig` | `924b2ba9d191f9efcd0d52099ef8b1f7735a1d2ea3ce5119b3114490e6dd062b` |
| `.vscode/c_cpp_properties.json` | `2a756ea3e4c05b89f4c5e403a7e3e79500463603fa78f2edd8552bc80056b6c5` |
| `.vscode/launch.json` | `cfe8b21533bddc7c44baab8a42cba25529743c65fbd9d8e17f323182752f6bfc` |
| `.vscode/settings.json` | `4bbf57a63200213de2723b2e8ab93fe6baace34e0a63c46304b9e649e6c50769` |
| `main/CMakeLists.txt` | `57f64f564988e78a66528504a8c3bc623904e93f451cb9783b8fcd4fc1f2ed2a` |
| `main/gdb_counter.c` | `457858ddff3374c80e63fd543fb1a4414d4b6e97d1f01ce6bd36b93077358526` |
