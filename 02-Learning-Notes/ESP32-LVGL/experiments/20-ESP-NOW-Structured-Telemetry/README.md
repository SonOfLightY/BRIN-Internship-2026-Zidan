# 20 ESP NOW Structured Telemetry

Unicast 24 B: two sessions with final RX count 100 each; RX capture incomplete as detailed in evidence.

Telemetri modem masih simulasi; tanpa LVGL, SIM800L, enkripsi atau application ACK.

## Reproduction

Build receiver first; obtain its STA MAC. Generate local header with `powershell -ExecutionPolicy Bypass -File .\configure_peer.ps1 -Receiver <STA MAC>`; build sender, start both monitors, type s then Enter.

`pio run -e receiver -j 4` / `pio run -e sender -j 4`

`pio run -e receiver -t upload -j 4` / `pio run -e sender -t upload -j 4`

Monitor both ports at 115200. Verify COM ports before upload.

[Engineering evidence](../../docs/evidence/TN37/README.md)

## Gallery

### 01-receiver-init

![01-receiver-init.png](images/01-receiver-init.png)

### 02-upload

![02-upload.png](images/02-upload.png)

### 03-session1-start

![03-session1-start.png](images/03-session1-start.png)

### 04-session1-final

![04-session1-final.png](images/04-session1-final.png)

### 05-session2-start

![05-session2-start.png](images/05-session2-start.png)

### 06-session2-final

![06-session2-final.png](images/06-session2-final.png)

