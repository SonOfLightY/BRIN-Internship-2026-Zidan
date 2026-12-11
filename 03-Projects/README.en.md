# Engineering Projects

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

This directory contains personal engineering projects developed and documented during my internship at the National Research and Innovation Agency (BRIN), Pusat Riset Elektronika (PRE), KST Serpong.

The projects cover electronic circuit design, embedded systems, IoT communication, backend development, data processing, and monitoring systems.

## Project Index

| No. | Project | Category | Development Status |
|:---:|:---|:---|:---|
| 01 | [Fixed Station Gateway Backend](Fixed-Station-Gateway-Backend/README.en.md) | IoT Backend & Data Processing | Local Prototype |
| 02 | [SIM800L Gateway Carrier Board](SIM800L-Gateway-Carrier-Board/README.en.md) | PCB Design & IoT Communication | PCB Prototype V0.2 |
| 03 | [IoT Communication Gateway](IoT-Communication-Gateway/README.en.md) | Embedded IoT, MQTT & Dummy Telemetry | Incrementally tested prototype |
| 04 | [ESP32-S3 Cellular Communication Gateway V0.3](ESP32-S3-Cellular-Communication-Gateway/README.md) | Embedded Systems & PCB Design | Pre-Fabrication - Design Review |

---

## 01. Fixed Station Gateway Backend

**Category:** IoT Backend, Data Acquisition & Monitoring  
**Status:** Local Prototype — Work in Progress  
**Development Checkpoint:** November 26, 2026

### Overview

The Fixed Station Gateway Backend is a local IoT backend prototype developed to receive, validate, store, and visualize telemetry data.

During the current development phase, a Python-based dummy publisher simulates telemetry transmission from a Fixed Station without requiring physical sensor hardware.

The system integrates:

- Python Dummy Telemetry Publisher
- Eclipse Mosquitto MQTT Broker
- Python Backend Ingestion
- PostgreSQL Database
- Grafana Monitoring Dashboard

### Implemented Features

- MQTT telemetry publishing using QoS 1
- JSON telemetry validation
- PostgreSQL telemetry storage
- Duplicate message and Message ID conflict handling
- Database retry and recovery mechanisms
- Persistent MQTT session and manual acknowledgement
- Grafana monitoring dashboard with 12 panels
- Dynamic Station ID filtering
- Data freshness and delivery delay monitoring
- Dashboard JSON export and local recovery testing

### Current Limitations

The backend has been tested in a local development environment.

Physical ESP32 and real-sensor integration remain incomplete. A subsequent test on December 1, 2026, reported **dummy telemetry from a teammate’s physical SIM800L modem** reaching the same local backend over a cellular network. This is separate from the original backend source checkpoint and does not constitute production deployment. See the [SIM800L milestone](IoT-Communication-Gateway/README.en.md#sim800l-cellular-mqtt).

**Documentation:**  
[View Fixed Station Gateway Backend](Fixed-Station-Gateway-Backend/README.en.md)

---

## 02. SIM800L Gateway Carrier Board

**Category:** PCB Design & IoT Communication  
**Version:** V0.2  
**Status:** Work in Progress — PCB Prototype

### Overview

The SIM800L Gateway Carrier Board is a double-layer PCB prototype designed to support experiments involving a SIM800L EVB modem and an external ESP microcontroller.

The carrier board provides power connections, UART communication interfaces, an external power switch connection, an LED power indicator, and test points for debugging.

### Design Features

- SIM800L EVB V2.2 interface
- External ESP interface
- UART TX/RX communication routing
- Double-layer PCB design
- External power switch interface
- Power indicator LED
- Power decoupling capacitor
- Five debugging test points
- Ground copper plane

### Current Limitations

The PCB remains under development. Modem pinout verification, electrical validation, fabrication, assembly, and hardware communication testing are pending.

The board is not the final Fixed Station PCB.

**Documentation:**  
[View SIM800L Gateway Carrier Board V0.2](SIM800L-Gateway-Carrier-Board/README.en.md)

---

## 03. IoT Communication Gateway

**Category:** Embedded Systems, MQTT & Telemetry Processing  
**Status:** Dummy-Data Prototype — Incremental Testing  
**Checkpoint:** December 1, 2026

### Overview

This documentation connects four related development stages without duplicating backend source code:

1. **IoT Backend Development (Dummy Data):** Python dummy publisher → Mosquitto → Python subscriber → PostgreSQL → Grafana.
2. **ESP8266 MQTT Telemetry Integration:** Wemos D1 Mini uses Wi-Fi, NTP, MQTT QoS 1, and LittleFS to send simulated sensor readings to the same backend.
3. **Remote MQTT Server Development (Dummy Data):** The laptop’s Mosquitto broker is accessed through a Pinggy Reverse TCP Tunnel, using PowerShell as the remote test publisher on the morning of December 1.
4. **SIM800L Cellular MQTT Integration (Dummy Data):** A teammate’s physical SIM800L modem sent dummy telemetry over the cellular network to the same backend on the afternoon of December 1. [Stage 04 results](IoT-Communication-Gateway/README.en.md#sim800l-cellular-mqtt).

The **morning PowerShell remote-test checkpoint** was **50 telemetry messages / 100 readings / 5 stations**. After the **afternoon physical SIM800L test**, the historical checkpoint reached **69 messages / 138 readings / 5 stations**, including 19 additional stored messages and 38 readings. These figures were previously reported, not freshly tested on the GitHub package. A post-physical-test database backup/restore has not been confirmed.

### Limitations

Physical sensors, ESP32 integration, TLS for public MQTT connections, automatic tunnel recovery, and deployment to a BRIN server remain unverified. The physical SIM800L test used a **teammate’s modem**, not the self-designed V0.2 carrier PCB. The remote server example configuration has not been retested.

**Documentation:**  
[View IoT Communication Gateway](IoT-Communication-Gateway/README.en.md)

---

## 04. ESP32-S3 Cellular Communication Gateway V0.3

**Category:** Embedded Systems, PCB Design & IoT Communication
**Hardware revision:** V0.3
**Status:** Pre-fabrication prototype - ready for design review

### Overview

An experimental hardware platform based on the ESP32-S3 DevKitC-1 and SIM800L EVB V2.2. The KiCad 10 design includes a 120 x 90 mm two-layer PCB, input power protection, MOSFET-controlled modem power, UART interfaces, an I2C OLED, status LEDs, and diagnostic test points.

The schematic, PCB, custom libraries, screenshots, hardware specifications, and design-review checklist are included as the V0.3 baseline.

### Validation Limitations

The PCB has not been fabricated, assembled, or physically tested. KiCad library verification and final ERC/DRC remain pending. Modem UART mapping, electrical compatibility, and mechanical fit require further review before fabrication.

**Documentation:**
[View ESP32-S3 Cellular Communication Gateway V0.3](ESP32-S3-Cellular-Communication-Gateway/README.md)

---

## Project Relationship

These projects contribute to the planned Fixed Station IoT system.

The SIM800L Gateway Carrier Board focuses on cellular hardware interface design. Fixed Station Gateway Backend handles telemetry ingestion, database storage, and monitoring. IoT Communication Gateway documents incremental tests with dummy data, a physical ESP8266, PowerShell access through a temporary tunnel, and a teammate’s physical SIM800L over a cellular network.

The planned system architecture is:

```text
Physical Sensors
       |
       v
ESP32 Controller
       |
       v
SIM800L Modem
       |
       v
GSM/GPRS Network
       |
       v
MQTT Broker
       |
       v
Python Backend Ingestion
       |
       v
PostgreSQL Database
       |
       v
Grafana Dashboard
```

A physical SIM800L-to-backend-to-Grafana path was reported working with **dummy telemetry** on December 1, 2026. The complete path starting at **real sensors and an ESP32 using the self-designed carrier PCB** has not been validated end-to-end.

---

## Documentation Guidelines

Each project is documented using its actual source files, design decisions, implementation progress, and available validation evidence.

Project documentation distinguishes between:

- Implemented and verified functionality
- Features under development
- Planned improvements
- Known limitations

For new project documentation, refer to the [Project Documentation Template](../templates/project-template.md).

## Ownership and Publication Notice

This repository is a personal learning and development portfolio created during my internship at BRIN, not an official institutional repository. Published documentation is limited to personal materials.

---

[Back to Main Repository](../README.en.md)
