# Engineering Projects

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

This directory contains personal engineering projects developed and documented during my internship at the National Research and Innovation Agency (BRIN), Pusat Riset Elektronika (PRE), KST Serpong.

The projects cover electronic circuit design, embedded systems, IoT communication, backend development, data processing, and monitoring systems.

## Project Index

| No. | Project | Category | Development Status |
|:---:|:---|:---|:---|
| 01 | [Fixed Station Gateway Backend](Fixed-Station-Gateway-Backend/README.md) | IoT Backend & Data Processing | Local Prototype |
| 02 | SIM800L Gateway Carrier Board | PCB Design & IoT Communication | PCB Prototype V0.2 |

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

Physical ESP32, SIM800L, and sensor integration have not yet been completed. The system has not been deployed to a production server.

**Documentation:**  
[View Fixed Station Gateway Backend](Fixed-Station-Gateway-Backend/README.md)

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

The project documentation link will be added once the project files are available in the repository.

---

## Project Relationship

Both projects contribute to the planned Fixed Station IoT system.

The SIM800L Gateway Carrier Board focuses on the hardware interface for cellular communication, while the Fixed Station Gateway Backend handles telemetry ingestion, database storage, and monitoring.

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

The complete hardware-to-backend communication flow is a development objective and has not yet been validated end-to-end.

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
