<div align="center">
  <img src="photos/logo.png" alt="VITRISALUS — secure wiper control" width="720">

  # Rain-Sensing Wiper Control System

  **AUTOSAR-oriented · Two-ECU design · Safety-conscious engineering**

  [System Overview](#system-overview) · [Architecture](#architecture) · [Project Files](#project-files) · [Engineering Workflow](#engineering-workflow)
</div>

---

## About VITRISALUS

VITRISALUS develops automotive embedded solutions with a focus on secure, dependable, and standards-aware systems. This rain-sensing wiper project demonstrates how we structure a vehicle function using AUTOSAR-inspired software layers, defined interfaces, diagnostics, and a traceable engineering workflow.

## System Overview

The project models an automatic wiper function that combines rain-sensor input with driver-selected modes. Its software is split across two ECUs:

| ECU | Responsibility | Main elements |
| --- | --- | --- |
| **ECU1 — sensing and control** | Reads rain and driver inputs, calculates wiper speed, reports faults, and sends control data | RainSensor, HumanInput, RainWiperControl and NVBlock SWCs; RTE; CAN, COM, PDU Router, DEM, DCM, NvM, OS and watchdog services |
| **ECU2 — actuation** | Receives control data and operates the wiper actuator and warning output | RainWiperActuator SWC; RTE; CAN interface, PDU Router, OS, PWM and DIO |

The implementation is organized into **software components (SWCs)**, a **runtime environment (RTE)**, **basic software (BSW)** services, **ECU abstraction**, and **microcontroller abstraction (MCAL)**. The `CommunicationDB/WIPER.dbc` file describes the vehicle signals and messages used by the broader wiper/washer communication model.

## Architecture

The diagrams below show the system architecture, component breakdown, system-description views, CAN communication database, and diagnostic extract.

<table>
  <tr>
    <td align="center"><img src="photos/SysArchitecture.png" alt="Wiper system architecture" width="440"><br><em>System architecture</em></td>
    <td align="center"><img src="photos/SystemComponenets.png" alt="Wiper system components" width="440"><br><em>System components</em></td>
  </tr>
  <tr>
    <td align="center"><img src="photos/SystemDescription1.png" alt="System description view 1" width="330"><br><em>System description — view 1</em></td>
    <td align="center"><img src="photos/SystemDescription2.png" alt="System description view 2" width="330"><br><em>System description — view 2</em></td>
  </tr>
  <tr>
    <td align="center"><img src="photos/CommunicationDatabase.png" alt="CAN communication database" width="440"><br><em>CAN communication database</em></td>
    <td align="center"><img src="photos/DiagnosticExtract.png" alt="Diagnostic extract" width="330"><br><em>Diagnostic extract</em></td>
  </tr>
</table>

## Engineering Workflow

The project follows a V-model-inspired workflow, connecting requirements and design decisions to implementation and verification activities:

1. **Requirements and system analysis** — capture the wiper function and define the ECU responsibilities.
2. **System architecture and software design** — describe the system, interfaces, software components, and communication.
3. **Implementation** — organize ECU1 and ECU2 software across SWC, RTE, BSW, ECU abstraction, and MCAL layers.
4. **Unit verification and integration** — inspect component behavior and the communication path between ECUs.
5. **System validation** — consider the complete wiper behavior against the intended requirements.

The [AUTOSAR V-model project explorer](AUTOSAR-Wiper-VModel.html) is a standalone, interactive HTML page—not just a code listing. It presents the V-model phases and architecture explorer alongside implementation details, annotated source-code excerpts, and engineering notes. Open the HTML file in a browser to use the explorer.

## Project Files

| Path | Purpose |
| --- | --- |
| [`Requirements/Wiper_Requirements_AUTOSAR.xlsx`](Requirements/Wiper_Requirements_AUTOSAR.xlsx) | Requirements workbook |
| [`Requirements/Wiper_SWC.arxml`](Requirements/Wiper_SWC.arxml) | AUTOSAR software-component description |
| [`SystemDescription/WiperWasher_SystemDescription.arxml`](SystemDescription/WiperWasher_SystemDescription.arxml) | System description model |
| [`SystemDescription/WiperWasher_SystemDescription_Report.pdf`](SystemDescription/WiperWasher_SystemDescription_Report.pdf) | System description report |
| [`SystemExtract/WiperWasher_SystemExtract.arxml`](SystemExtract/WiperWasher_SystemExtract.arxml) | System extract |
| `CommunicationDB/WIPER.dbc` | CAN messages and signal definitions |
| [`DiagnosticExtract/WiperEcu_DiagnosticExtract.arxml`](DiagnosticExtract/WiperEcu_DiagnosticExtract.arxml) | Diagnostic configuration extract |
| [`DiagnosticExtract/WiperEcu_DiagnosticExtract_Report.pdf`](DiagnosticExtract/WiperEcu_DiagnosticExtract_Report.pdf) | Diagnostic extract report |
| [`Implementation/ECU1/`](Implementation/ECU1/) | Sensing, driver input, wiper control, and ECU1 platform layers |
| [`Implementation/ECU2/`](Implementation/ECU2/) | Actuation and ECU2 platform layers |
| [`Implementation/common/`](Implementation/common/) | Shared compiler and standard type headers |
| [`photos/`](photos/) | Project diagrams and VITRISALUS brand assets |
| [`AUTOSAR-Wiper-VModel.html`](AUTOSAR-Wiper-VModel.html) | Interactive HTML project and architecture explorer |
| [`CompanyDocs/VITRISALUS Company & Product Overview.pdf`](CompanyDocs/VITRISALUS%20Company%20%26%20Product%20Overview.pdf) | Company and product overview |
| [`Teams/VITRISALUS Team Organization and Responsibilities.pdf`](Teams/VITRISALUS%20Team%20Organization%20and%20Responsibilities.pdf) | Team organization and responsibilities |

## Project Team

| Contributor | Position |
| --- | --- |
| Imen Kechiche | Verification, Validation and Safety Engineer |
| Maissa Lajmi | Embedded Software Engineer |
| Syrine Cherni | AUTOSAR Software Architect (Technical Lead) |
| Arwa Wardi | Project and Delivery Manager |
| Hsan Baklouti | Integration, Calibration and Support Engineer |

## Standards and Project Scope

The design uses AUTOSAR concepts and artifacts and is intended to support standards-aware automotive software development. This repository is a development/demo project so some low-level interfaces and hardware interactions are represented by simplified or simulated implementations. Review the source and the engineering notes in the V-model explorer before treating behavior as hardware-validated. The repository currently does not provide a top-level build script or automated test harness.

---

<table>
  <tr>
    <td><img src="photos/smallLogo.png" alt="VITRISALUS icon" width="72"></td>
    <td><strong>VITRISALUS</strong><br><em>Your solution for the most secure Wiper control system</em><br><a>
  </tr>
</table>
