
<div align="center">

<img src="assets/brin-logo.png" alt="BRIN Logo - National Research and Innovation Agency" width="380">

# 🔬 BRIN Internship — 2026

### Zidan Fadil Yahya

**PRE — Research Assistant for IoT Data Processing and Digital Dashboards**

**Electronics and Informatics Research Organization (OREI)**  
**Serpong Science and Technology Area (KST Serpong)**

`Batch 3` · `Cohort 2` · `2026`

**🌐 Choose Language / Pilih Bahasa**

[🇮🇩 Bahasa Indonesia](README.md) · [🇬🇧 English](README.en.md)

*A personal learning journal and engineering portfolio documenting my internship experience.*

[Learning Notes](02-Learning-Notes/README.md) · [Projects](03-Projects/README.md) · [Activity Logs](04-Activity-Logs/README.md)

</div>

---

## 👋 About This Repository

Hello! I'm **Zidan Fadil Yahya**. This repository documents my **personal learning, experiments, and engineering practice** during an internship at the **National Research and Innovation Agency (BRIN)**, KST Serpong, with a focus on data processing for **IoT Digital Dashboards**.

The documentation is organized progressively so that learning activities, technical understanding, challenges, testing, and improvements can be traced and revisited. Activities include learning KiCad, designing schematics and PCBs, and developing IoT communication and data-monitoring prototypes.

> **Publication notice:** This is a personal portfolio, **not an official BRIN repository**. Internal materials, institutional source code or data without publication permission, confidential agreements, restricted information, and work that has not been approved for public release must not be published. This repository is **public** and should contain only materials appropriate and authorized for publication.

## 🪪 Internship Profile

| Information | Details |
| :-- | :-- |
| **Name** | Zidan Fadil Yahya |
| **Program** | PRE |
| **Role** | Research Assistant for IoT Data Processing and Digital Dashboards |
| **Institution** | National Research and Innovation Agency (BRIN) |
| **Research Organization** | Electronics and Informatics Research Organization (OREI) |
| **Location** | KST Serpong |
| **Cohort** | Batch 3, Cohort 2 — 2026 |
| **GitHub** | [@SonOfLightY](https://github.com/SonOfLightY) |

## 🧭 Navigation

| Section | Description |
| :-- | :-- |
| 🏛️ [01 — About Internship](01-About-Internship/README.md) | Internship profile and learning objectives |
| 📚 [02 — Learning Notes](02-Learning-Notes/README.md) | Technical concepts, summaries, and exercises |
| 🛠️ [03 — Projects](03-Projects/README.md) | Personal and publicly shareable development projects |
| 🗓️ [04 — Activity Logs](04-Activity-Logs/README.md) | Learning activities and progress |
| 🔗 [05 — References](05-References/README.md) | Public technical references |
| 📝 [Templates](templates/README.md) | Standard documentation formats |
| 🔐 [Publication Checklist](docs/PUBLICATION-CHECKLIST.md) | Publication permission and security checks |

## 📖 Learning Index

### 01 · Circuit Design & Electronics

| Topic | Documentation | Status |
| :-- | :-- | :-- |
| KiCad Beginner — LDR and LM393 schematic and PCB | [Open notes](02-Learning-Notes/KiCad-PCB/Beginner/README.md) | ERC and DRC passed; physical testing not yet demonstrated |
| KiCad Advanced — ESP32-S3, HX711, HC-SR04, and OLED | [Open notes](02-Learning-Notes/KiCad-PCB/Advanced/README.md) | ERC and DRC passed; physical testing not yet demonstrated |
| SIM800L Gateway Carrier Board V0.2 | [Open project](03-Projects/SIM800L-Gateway-Carrier-Board/README.md) | Digital design and DRC completed; hardware validation pending |
| ESP32-S3 Cellular Communication Gateway V0.3 | [Open project](03-Projects/ESP32-S3-Cellular-Communication-Gateway/README.md) | Two-layer schematic and PCB baseline; final KiCad and ERC/DRC verification pending |

The complete KiCad learning index is available in [KiCad — Schematic & PCB](02-Learning-Notes/KiCad-PCB/README.md).

### 02 · IoT & Data Processing

The **IoT Communication Gateway** was developed through four stages: local backend development using dummy data, telemetry transmission using a physical ESP8266 over Wi-Fi, cross-network MQTT access through a Pinggy Reverse TCP Tunnel with a PowerShell publisher, and cellular communication testing using a physical SIM800L modem belonging to a teammate. All sensor values in these experiments remained **dummy data**.

| Stage | Documentation | Focus |
| :-- | :-- | :-- |
| 01 — IoT Backend Development (Dummy Data) | [Open documentation](03-Projects/IoT-Communication-Gateway/01-IoT-Backend-Development/README.md) | MQTT, Python subscriber, PostgreSQL, and Grafana |
| 02 — ESP8266 MQTT Telemetry Integration | [Open documentation](03-Projects/IoT-Communication-Gateway/02-ESP8266-MQTT-Telemetry/README.md) | Wemos D1 Mini, Wi-Fi, MQTT QoS 1, and LittleFS sequence persistence |
| 03 — Remote MQTT Server Development (Dummy Data) | [Open documentation](03-Projects/IoT-Communication-Gateway/03-Remote-MQTT-Server/README.md) | Mosquitto, authentication/ACL, and Pinggy reverse TCP tunnel |
| 04 — SIM800L Cellular MQTT Integration (Dummy Data) | [Open Stage 04 documentation](03-Projects/IoT-Communication-Gateway/README.md) | Physical SIM800L modem communicating over a cellular network with an MQTT broker, PostgreSQL, and Grafana |

The architecture and relationships among these stages are explained in [IoT Communication Gateway](03-Projects/IoT-Communication-Gateway/README.md). The shared backend implementation remains in [Fixed Station Gateway Backend](03-Projects/Fixed-Station-Gateway-Backend/README.md), without duplicating source code.

During the physical SIM800L testing session on **December 1, 2026**, **19 messages and 38 sensor readings** were stored, while two conflicting `message_id` values were rejected by the backend. The cumulative database checkpoint after that session recorded **69 messages, 138 readings, and 5 stations**. These figures represent historical test results, not a comprehensive assessment of network performance.

### 03 · Embedded Systems & Programming

The **Wemos D1 Mini (ESP8266) v0.6.0** firmware implementation is available in [ESP8266 MQTT Telemetry Integration](03-Projects/IoT-Communication-Gateway/02-ESP8266-MQTT-Telemetry/README.md).

Development includes Wi-Fi connectivity, NTP synchronization, JSON telemetry publishing over MQTT, PUBACK monitoring, and sequence persistence using LittleFS. The physical ESP8266 was used during testing, while the sensor measurements remained **dummy data**.

The **ESP32-S3 Cellular Communication Gateway V0.3** baseline is documented as a [KiCad hardware design project](03-Projects/ESP32-S3-Cellular-Communication-Gateway/README.md), not as completed ESP32-S3 firmware or a physically validated hardware implementation.

> The learning index is updated according to topics that have actually been studied and are suitable for public documentation.

## ⚙️ Project Index

Project documentation is available in [03 — Projects](03-Projects/README.md).

**Total documented main projects: 5.**

| Project | Summary | Status |
| :-- | :-- | :-- |
| [Fixed Station Gateway Backend](03-Projects/Fixed-Station-Gateway-Backend/README.md) | Local IoT backend prototype using Python, MQTT, PostgreSQL, and a 12-panel Grafana dashboard with simulated telemetry | Local backend prototype; not a complete Fixed Station implementation |
| [Fixed Station Gambut Development](03-Projects/Fixed-Station-Gambut-Development/README.md) | Phase 10.9 Development: MQTT Data Contract, PostgreSQL, Application ACK, SQLite offline queue, 24-panel Grafana dashboard, and 7 alert rules | Development checkpoint completed; not production-ready |
| [IoT Communication Gateway](03-Projects/IoT-Communication-Gateway/README.md) | Four stages: dummy-data backend, ESP8266 over Wi-Fi, remote MQTT via PowerShell, and physical SIM800L cellular testing | Dummy SIM800L telemetry received by the backend, stored in PostgreSQL, and visualized in Grafana; not final system validation |
| [SIM800L Gateway Carrier Board V0.2](03-Projects/SIM800L-Gateway-Carrier-Board/README.md) | KiCad schematic and PCB design for a SIM800L EVB module, external ESP, external switch, and test points | Digital prototype; DRC passed, fabrication and hardware testing not yet performed |
| [ESP32-S3 Cellular Communication Gateway V0.3](03-Projects/ESP32-S3-Cellular-Communication-Gateway/README.md) | KiCad 10 two-layer schematic and PCB design measuring 120 × 90 mm, featuring ESP32-S3, SIM800L, power protection, OLED, UART, and diagnostics | Pre-fabrication baseline for design review; final library and ERC/DRC checks remain pending |

**📊 Grafana Monitoring — Fixed Station Gambut Development**

[View Grafana Preview (Legacy V1 vs Phase 10.9)](03-Projects/Fixed-Station-Gambut-Development/docs/grafana-preview.en.md) · [Open Project Documentation](03-Projects/Fixed-Station-Gambut-Development/README.en.md)

**Scope limitations:** Cellular communication testing used a **physical SIM800L modem belonging to a teammate**, not a fabricated Carrier Board V0.2 or Gateway V0.3 PCB. The ESP8266 and SIM800L experiments still used simulated sensor values. Actual sensor integration, finalized ESP32-S3 firmware, physical PCB validation, end-to-end TLS, and full Fixed Station implementation have not been demonstrated within these milestones. The ESP32-S3 V0.3 design still requires final library checks, ERC/DRC verification, and mentor review before fabrication.

*Documentation updated: December 17, 2026.*

## 📆 Activity Logs

The personal learning history is available in [04 — Activity Logs](04-Activity-Logs/README.md). Public documentation must not disclose internal reports, restricted research data, or other individuals' identities without permission.

## ⬇️ Download / Clone Repository

```bash
git clone https://github.com/SonOfLightY/BRIN-Internship-2026-Zidan.git
```

This repository is **public** and can be accessed or cloned without collaborator permissions. Reuse of its contents remains subject to applicable attribution and licensing requirements. Publication on GitHub does not automatically grant permission to reuse all materials.

## 🌐 Language Versions

- [🇮🇩 Bahasa Indonesia — README.md](README.md)
- [🇬🇧 English — README.en.md](README.en.md)

Documentation in other directories may still be available in only one language and will be aligned progressively.

---

<div align="center">

**Learning • Documenting • Building**

<sub>Maintained by Zidan Fadil Yahya · Personal Portfolio · 2026</sub>

</div>
