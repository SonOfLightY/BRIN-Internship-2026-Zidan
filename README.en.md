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

The complete KiCad learning index is available at [KiCad — Schematic & PCB](02-Learning-Notes/KiCad-PCB/README.en.md).

### 02 · IoT & Data Processing

**IoT Communication Gateway** development progressed in stages. The first stage used a Python publisher and dummy data; the next used a physical ESP8266 with simulated sensor values; the remote stage tested MQTT through a public tunnel to a local broker.

| Stage | Documentation | Focus |
| :-- | :-- | :-- |
| 01 — IoT Backend Development (Dummy Data) | [View documentation](03-Projects/IoT-Communication-Gateway/01-IoT-Backend-Development/README.en.md) | MQTT, Python subscriber, PostgreSQL, and Grafana |
| 02 — ESP8266 MQTT Telemetry Integration | [View documentation](03-Projects/IoT-Communication-Gateway/02-ESP8266-MQTT-Telemetry/README.en.md) | Wemos D1 Mini, Wi-Fi, MQTT QoS 1, and LittleFS sequence persistence |
| 03 — Remote MQTT Server Development (Dummy Data) | [View documentation](03-Projects/IoT-Communication-Gateway/03-Remote-MQTT-Server/README.en.md) | Mosquitto, authentication/ACL, and Pinggy reverse TCP tunnel |

The architecture and relationships between stages are documented in [IoT Communication Gateway](03-Projects/IoT-Communication-Gateway/README.en.md). The shared backend implementation remains in [Fixed Station Gateway Backend](03-Projects/Fixed-Station-Gateway-Backend/README.en.md), without duplicating the source code.

### 03 · Embedded Systems & Programming

The **Wemos D1 Mini (ESP8266) v0.6.0** firmware is documented in [ESP8266 MQTT Telemetry Integration](03-Projects/IoT-Communication-Gateway/02-ESP8266-MQTT-Telemetry/README.en.md). Development includes Wi-Fi connectivity, NTP time synchronization, MQTT JSON publishing, PUBACK monitoring, and sequence persistence using LittleFS. The ESP8266 hardware was used in testing, while sensor measurements remained **dummy data**.

> The learning index is updated as work is completed and deemed appropriate for public documentation.

## ⚙️ Project Index

Project documentation is organized under [03 — Projects](03-Projects/README.en.md).

| Project | Summary | Status |
| :-- | :-- | :-- |
| [Fixed Station Gateway Backend](03-Projects/Fixed-Station-Gateway-Backend/README.en.md) | Local IoT backend prototype using Python, MQTT, PostgreSQL, and a 12-panel Grafana dashboard with simulated telemetry | Local backend prototype; not a complete Fixed Station implementation |
| [IoT Communication Gateway](03-Projects/IoT-Communication-Gateway/README.en.md) | Three development stages: dummy-data backend, ESP8266 integration, and a laptop-based remote MQTT server | Prototype validated in documented test scenarios; no physical SIM800L integration |
| [SIM800L Gateway Carrier Board V0.2](03-Projects/SIM800L-Gateway-Carrier-Board/README.en.md) | KiCad schematic and PCB for a SIM800L EVB module, external ESP, external power switch, and test points | Digital prototype; DRC passed, fabrication and physical testing pending |

**Scope limitations:** Real sensor integration, an ESP32 connected to a physical SIM800L modem, cellular connectivity using SIM800L, and full Fixed Station deployment have not been demonstrated *end-to-end*. Remote MQTT tests used a PowerShell publisher and public tunnel; ESP8266 tests used simulated sensor data. The SIM800L PCB has not been fabricated or tested physically.

*Documentation updated: December 3, 2026.*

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
