# 21 ESP NOW Payload Validation

Unicast 28 B: 123 radio cases, 108 accepted, 15 intentional rejects, one intentional gap.

Telemetri modem masih simulasi; tanpa LVGL, SIM800L, enkripsi atau application ACK.

## Reproduction

Run `powershell -ExecutionPolicy Bypass -File .\configure_peers.ps1 -Sender <STA MAC> -Receiver <STA MAC>`; build both, start monitors, type s then Enter on sender; one suite per boot.

`pio run -e receiver -j 4` / `pio run -e sender -j 4`

`pio run -e receiver -t upload -j 4` / `pio run -e sender -t upload -j 4`

Monitor both ports at 115200. Verify COM ports before upload.

[Engineering evidence](../../docs/evidence/TN37/README.md)

## Gallery

### 01-build

![01-build.png](images/01-build.png)

### 02-upload-initialization

![02-upload-initialization.png](images/02-upload-initialization.png)

### 03-baseline

![03-baseline.png](images/03-baseline.png)

### 04-rejection-and-final

![04-rejection-and-final.png](images/04-rejection-and-final.png)

