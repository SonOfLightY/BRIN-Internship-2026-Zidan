# 19 ESP NOW Fundamentals

Broadcast 12 B: 100/100 unique in complete session; initial 23 RX before sender restart.

Telemetri modem masih simulasi; tanpa LVGL, SIM800L, enkripsi atau application ACK.

## Reproduction

Build receiver and sender, upload, start both monitors; reset receiver then sender.

`pio run -e receiver -j 4` / `pio run -e sender -j 4`

`pio run -e receiver -t upload -j 4` / `pio run -e sender -t upload -j 4`

Monitor both ports at 115200. Verify COM ports before upload.

[Engineering evidence](../../docs/evidence/TN37/README.md)

## Gallery

### 01-com-ports

![01-com-ports.png](images/01-com-ports.png)

### 02-build-sender

![02-build-sender.png](images/02-build-sender.png)

### 03-upload

![03-upload.png](images/03-upload.png)

### 04-initial-packets

![04-initial-packets.png](images/04-initial-packets.png)

### 05-final-counters

![05-final-counters.png](images/05-final-counters.png)

### 06-hardware

![06-hardware.jpg](images/06-hardware.jpg)

