<div align="center">

<img src="assets/brin-logo.png" alt="BRIN Logo - National Research and Innovation Agency" width="380">

# 🔬 BRIN Internship — 2026

### Zidan Fadil Yahya

**PRE — Research Assistant for IoT Data Processing and Digital Dashboard**

**Research Organization for Electronics and Informatics (OREI)**  
**Serpong Science and Technology Area (KST Serpong)**

`Batch 3` · `Cohort 2` · `2026`

**🌐 Pilih Bahasa / Choose Language**

[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

*A personal learning journal and engineering portfolio developed during my internship.*

[Learning Notes](02-Learning-Notes/README.en.md) · [Projects](03-Projects/README.en.md) · [Activity Logs](04-Activity-Logs/README.md)

</div>

---

## 👋 About This Repository

Hello! I am **Zidan Fadil Yahya**. This repository documents my **personal learning, experiments, and engineering practice** during an internship at the **National Research and Innovation Agency (BRIN)**, **KST Serpong**, focusing on data processing for **IoT Digital Dashboards**.

The documentation is organized incrementally so that learning progress, technical decisions, problems, testing, and improvements remain traceable. Activities include KiCad circuit and PCB design, along with prototype development for IoT communication and data monitoring.

> **Publication note:** This is a personal portfolio, **not an official BRIN repository**. Internal materials, institutional source code or data not cleared for sharing, confidential information, agreements, and unpublished work without authorization **must not be made public**. This repository is **public** and should contain only materials appropriate and permitted for publication.

## 🪪 Internship Profile

| Information | Details |
| :-- | :-- |
| **Name** | Zidan Fadil Yahya |
| **Program / Research Center** | PRE |
| **Role** | Research Assistant for IoT Data Processing and Digital Dashboard |
| **Institution** | National Research and Innovation Agency (BRIN) |
| **Research Organization** | Research Organization for Electronics and Informatics (OREI) |
| **Location** | KST Serpong |
| **Cohort** | Batch 3, Cohort 2 — 2026 |
| **GitHub** | [@SonOfLightY](https://github.com/SonOfLightY) |

## 🧭 Navigation

| Section | Contents |
| :-- | :-- |
| 🏛️ [01 — About Internship](01-About-Internship/README.en.md) | Internship profile and learning objectives |
| 📚 [02 — Learning Notes](02-Learning-Notes/README.en.md) | Concepts, notes, and technical exercises |
| 🛠️ [03 — Projects](03-Projects/README.en.md) | Personal projects and materials suitable for publication |
| 🗓️ [04 — Activity Logs](04-Activity-Logs/README.md) | Learning progress and activity records |
| 🔗 [05 — References](05-References/README.md) | Public technical references |
| 📝 [Templates](templates/README.md) | Standard documentation templates |
| 🔐 [Publication Checklist](docs/PUBLICATION-CHECKLIST.md) | Publication permission and information-security checks |

## 📖 Learning Index

### 01 · Circuit Design & Electronics

| Topic | Documentation | Status |
| :-- | :-- | :-- |
| KiCad Beginner — LDR and LM393 schematic and PCB | [View notes](02-Learning-Notes/KiCad-PCB/Beginner/README.en.md) | ERC and DRC passed; physical testing not demonstrated |
| KiCad Advanced — ESP32-S3, HX711, HC-SR04, and OLED | [View notes](02-Learning-Notes/KiCad-PCB/Advanced/README.en.md) | ERC and DRC passed; physical testing not demonstrated |
| SIM800L Gateway Carrier Board V0.2 | [View project](03-Projects/SIM800L-Gateway-Carrier-Board/README.en.md) | Digital design and DRC completed; hardware validation pending |
| ESP32-S3 Cellular Communication Gateway V0.3 | [View project](03-Projects/ESP32-S3-Cellular-Communication-Gateway/README.md) | Two-layer schematic and PCB baseline; KiCad library checks and final ERC/DRC pending |

The complete KiCad learning index is available at [KiCad — Schematic & PCB](02-Learning-Notes/KiCad-PCB/README.en.md).

### 02 · IoT & Data Processing

**IoT Communication Gateway** development is documented in four stages: local backend testing with dummy data, physical ESP8266 telemetry over Wi-Fi, cross-network MQTT testing through a Pinggy Reverse TCP Tunnel with a PowerShell publisher, and cellular communication testing using a teammate's physical SIM800L modem. Sensor values throughout these tests remained **dummy data**.

| Stage | Documentation | Focus |
| :-- | :-- | :-- |
| 01 — IoT Backend Development (Dummy Data) | [View documentation](03-Projects/IoT-Communication-Gateway/01-IoT-Backend-Development/README.en.md) | MQTT, Python subscriber, PostgreSQL, and Grafana |
| 02 — ESP8266 MQTT Telemetry Integration | [View documentation](03-Projects/IoT-Communication-Gateway/02-ESP8266-MQTT-Telemetry/README.en.md) | Wemos D1 Mini, Wi-Fi, MQTT QoS 1, and LittleFS sequence persistence |
| 03 — Remote MQTT Server Development (Dummy Data) | [View documentation](03-Projects/IoT-Communication-Gateway/03-Remote-MQTT-Server/README.en.md) | Mosquitto, authentication/ACL, and Pinggy reverse TCP tunnel |
| 04 — SIM800L Cellular MQTT Integration (Dummy Data) | [View stage 04 documentation](03-Projects/IoT-Communication-Gateway/README.en.md) | Physical SIM800L modem over cellular data to MQTT, PostgreSQL, and Grafana |

The architecture and relationships between stages are documented in [IoT Communication Gateway](03-Projects/IoT-Communication-Gateway/README.en.md). The shared backend implementation remains in [Fixed Station Gateway Backend](03-Projects/Fixed-Station-Gateway-Backend/README.en.md), without duplicating the source code. During the **December 1, 2026** physical SIM800L session, **19 messages and 38 sensor readings** were stored, while two conflicting `message_id` values were rejected. The cumulative database checkpoint reached **69 messages, 138 readings, and 5 stations**. These are historical test results, not a general network-performance benchmark.

### 03 · Embedded Systems & Programming

The **Wemos D1 Mini (ESP8266) v0.6.0** firmware is documented in [ESP8266 MQTT Telemetry Integration](03-Projects/IoT-Communication-Gateway/02-ESP8266-MQTT-Telemetry/README.en.md). Development includes Wi-Fi connectivity, NTP time synchronization, MQTT JSON publishing, PUBACK monitoring, and sequence persistence using LittleFS. The ESP8266 hardware was used in testing, while sensor measurements remained **dummy data**.

The **ESP32-S3 Cellular Communication Gateway V0.3** is available as a [KiCad hardware-design project](03-Projects/ESP32-S3-Cellular-Communication-Gateway/README.md). It is a design baseline, not completed ESP32-S3 firmware or evidence of physical hardware validation.

> The learning index is updated as work is completed and deemed appropriate for public documentation.

## ⚙️ Project Index

Project documentation is organized under [03 — Projects](03-Projects/README.en.md).

| Project | Summary | Status |
| :-- | :-- | :-- |
| [Fixed Station Gateway Backend](03-Projects/Fixed-Station-Gateway-Backend/README.en.md) | Local IoT backend prototype using Python, MQTT, PostgreSQL, and a 12-panel Grafana dashboard with simulated telemetry | Local backend prototype; not a complete Fixed Station implementation |
| [IoT Communication Gateway](03-Projects/IoT-Communication-Gateway/README.en.md) | Four stages: dummy-data backend, ESP8266 over Wi-Fi, PowerShell-based remote MQTT, and physical SIM800L cellular tests | Dummy SIM800L telemetry reached the backend, PostgreSQL, and Grafana; not a final system validation |
| [SIM800L Gateway Carrier Board V0.2](03-Projects/SIM800L-Gateway-Carrier-Board/README.en.md) | KiCad schematic and PCB for a SIM800L EVB module, external ESP, external power switch, and test points | Digital prototype; DRC passed, fabrication and physical testing pending |
| [ESP32-S3 Cellular Communication Gateway V0.3](03-Projects/ESP32-S3-Cellular-Communication-Gateway/README.md) | KiCad 10 schematic and 120 × 90 mm two-layer PCB with ESP32-S3, SIM800L, input protection, OLED, UART, and diagnostics | Pre-fabrication design-review baseline; library checks and final ERC/DRC not yet reverified |

**Scope limitations:** Cellular communication was tested using a **teammate's physical SIM800L modem**, not either of the self-designed V0.2 or V0.3 PCBs, which have not been fabricated or physically tested. ESP8266 and SIM800L telemetry still used simulated sensor values. Real sensor integration, final ESP32-S3 firmware, physical PCB validation, end-to-end TLS, and full Fixed Station deployment have not been demonstrated in these milestones. The ESP32-S3 V0.3 design still requires KiCad library verification, final ERC/DRC, and mentor review before fabrication.

*Documentation updated: December 11, 2026.*

## 📆 Activity Logs

Personal learning activity records are available in [04 — Activity Logs](04-Activity-Logs/README.md). Public documentation must not disclose restricted internal reports, research data, or other people's identities without permission.

## ⬇️ Download / Clone Repository

```bash
git clone https://github.com/SonOfLightY/BRIN-Internship-2026-Zidan.git
```

This repository is **public**, so it can be accessed and cloned without being a collaborator. Reuse of materials must respect attribution and applicable terms; publication on GitHub does not itself grant a license to reuse all content.

## 🌐 Language Versions

- [🇮🇩 Bahasa Indonesia — README.md](README.md)
- [🇬🇧 English — README.en.md](README.en.md)

Documentation in other folders may still be available in only one language and will be aligned gradually.

---

<div align="center">

**Learning • Documenting • Building**

<sub>Maintained by Zidan Fadil Yahya · Personal portfolio · 2026</sub>

</div>


## Fixed Station Gambut — Development Checkpoint Phase 10.9

The **IoT Communication Gateway and Backend development using simulated data** has reached Development checkpoint Phase 10.9.

| Component | Development Achievement |
| :-- | :-- |
| MQTT & Backend | Data Contract, validation, PostgreSQL ingestion, retry, duplicate handling, and Application ACK after database COMMIT |
| PostgreSQL | `samples` and `device_events` tables, SQL migrations, and separated database roles |
| Station Simulator | SQLite persistent queue, offline recovery, automatic retry, hourly measurement slots, and ACK-based retirement |
| Grafana Dashboard | 24 monitoring panels, including 4 Business Charts |
| Grafana Alerting | 7 alert rules tested under Firing conditions |
| Regression Testing | 164 unit tests PASS in the previously documented Development checkpoint |

**Status:** Phase 10.9 has been completed as a Development checkpoint using dummy/simulated telemetry. Physical Fixed Station end-to-end integration, final Data Contract approval, and production deployment remain outstanding.

**Technical documentation:**
- [English — Phase 10.9 Development Checkpoint](03-Projects/Fixed-Station-Gateway-Backend/docs/phase-10-9-development-checkpoint.en.md)
- [Bahasa Indonesia — Phase 10.9 Development Checkpoint](03-Projects/Fixed-Station-Gateway-Backend/docs/phase-10-9-development-checkpoint.md)

**Source code:** [Fixed Station Gateway Backend](03-Projects/Fixed-Station-Gateway-Backend/README.md)

> Phase 10.10, including ESP32-S3 and Cloudflare development, is tracked separately and is not claimed as completed in this checkpoint.
