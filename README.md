# openLAN93ng — 2003–2011 Saab 9-3 (9440) Master Vehicle Network, GMLAN Protocol & Diagnostic Architecture Specification

<p>
  <a href="https://www.paypal.com/donate/?business=KK8LANY5RT7ZC&no_recurring=0&item_name=to+support+more+3AM+projects&currency_code=USD"><img src="https://img.shields.io/badge/Donate-PayPal-00457C?style=for-the-badge&logo=paypal&logoColor=white" alt="Donate via PayPal" /></a>
  <a href="#table-of-contents"><img src="https://img.shields.io/badge/Docs-Table_of_Contents-1f6feb?style=for-the-badge" alt="Table of Contents" /></a>
  <a href="include/open_lan93ng.h"><img src="https://img.shields.io/badge/C99_Header-open__lan93ng.h-238636?style=for-the-badge" alt="C99 Reference Header" /></a>
  <a href="images/ng93_bus_architecture.jpg"><img src="https://img.shields.io/badge/Bus_Diagram-Click_to_Zoom-8957e5?style=for-the-badge" alt="Zoomable Bus Architecture Diagram" /></a>
  <a href="https://github.com/jbsanderson92/openLAN93ng"><img src="https://img.shields.io/badge/Suite-27_Open_Specs-30363d?style=for-the-badge" alt="openLAN93ng 27-Repo Suite" /></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/License-MIT-d29922?style=for-the-badge" alt="MIT License" /></a>
</p>

> ### A Quick Note From My Workbench
>
> Hey everyone — if you've ever chased a weird electrical gremlin on a 2003–2011 Saab 9-3, stared at a dead module wishing these networks weren't locked inside a black box, or wanted to build your own hardware for this platform, you already know why I started mapping all of this out. Every bitfield, memory table, pinout, and C99 header across these 27 `open*` repositories came out of hundreds of late nights and 3 AM sessions in the garage and at the bench—probing harnesses, logging CAN frames one switch press at a time, and buying spare modules from salvage yards so the Saab community never loses these cars to undocumented electronics.
>
> Everything here is 100% free and open-source—no paywalls, no gatekeeping, just the real numbers. If these specs saved your weekend, helped you rescue a car, or gave your own build a head start, please consider tossing a few bucks into the tip jar below. It goes straight toward coffee, spare bench modules, test leads, and keeping more 3 AM Saab projects coming. Seriously—thank you for reading, tinkering, and helping keep these cars on the road.
>
> [![Donate via PayPal](https://img.shields.io/badge/Donate-PayPal-00457C?style=for-the-badge&logo=paypal&logoColor=white)](https://www.paypal.com/donate/?business=KK8LANY5RT7ZC&no_recurring=0&item_name=to+support+more+3AM+projects&currency_code=USD)

---

Master clean-room technical specification for the **2003–2011 Saab 9-3 (`9440` / GM Epsilon)** four-network electrical architecture (**`500 kbps` P-Bus**, **`33.333 kbps` SWCAN I-Bus**, **`22.5 MHz` MOST25 O-Bus**, and **`115.2 kbps` `SID-HPD` differential UART**), covering all **27 public `open*` module repositories** (`36` GMLAN diagnostic shards + `SID-HPD`). Documents physical bus topologies, Vetronix Tech 2 (`MC68332` `CPU32` + `32 MB` `SAAB 148.000` PCMCIA) & `CANdi` (`MC68331` + `3× SJA1000`) VCI internals, clean-room two-tier Security Access (`TIS2000`/`GlobalTIS` SAS lifecycle & wire-level `$27` Seed/Key protocol), exact GMLAN/ISO-TP & `TH8056` timing parameters, `.gbf` / `00_MOD*` SPS programming architecture, and the complete passive & test-mode P-Bus/I-Bus signal matrix (`0x060`–`0x7E9`).

> [!CAUTION]
> **Safety & Hardware Note:** This specification is provided "as is" without warranty of any kind; use at your own risk. Both P-Bus and I-Bus pass physically in and out of multiple safety-critical control modules (`CIM`, `TCM`, `ECM`, `BCM`, `ACC`, `UEC`, `REC`); unplugging intermediate nodes breaks bus continuity or removes `120 Ω` termination. Always verify wiring diagrams, battery support (`>= 12.2 V` during programming), and safety interlocks on a fused bench harness before vehicle testing.

---

## Vehicle Network Architecture Diagram (Click to Blow Up / Zoom)

<p align="center">
  <a href="images/ng93_bus_architecture.jpg">
    <img src="images/ng93_bus_architecture.jpg" alt="Saab 9-3 (9440) Complete P-Bus, I-Bus, and O-Bus Vehicle Network Architecture Diagram" width="100%" />
  </a>
  <br />
  <sub><b>Saab 9-3 (9440) Master Vehicle Bus Architecture (<code>P-BUS</code> · <code>I-BUS</code> · <code>O-BUS</code>)</b> — <a href="images/ng93_bus_architecture.jpg"><b>Click the diagram (or click here) to open the full-resolution zoomable view</b></a></sub>
</p>

---

## Table of Contents

- [Vehicle Network Architecture Diagram (Click to Blow Up / Zoom)](#vehicle-network-architecture-diagram-click-to-blow-up--zoom)
- [1. Physical Network Topology & Electrical Backbone](#1-physical-network-topology--electrical-backbone)
  - [1.1 Four-Network Overview](#11-four-network-overview)
  - [1.2 P-Bus Topology & Pass-Through Chain (`500 kbps`)](#12-p-bus-topology--pass-through-chain-500-kbps)
  - [1.3 I-Bus Daisy-Chain Ring Topology (`33.333 kbps` SWCAN)](#13-i-bus-daisy-chain-ring-topology-33333-kbps-swcan)
  - [1.4 O-Bus Optical Ring (`22.5 MHz` MOST25) & `SID-HPD` Link](#14-o-bus-optical-ring-225-mhz-most25--sid-hpd-link)
- [2. Master ECU & Node Directory](#2-master-ecu--node-directory)
- [3. Shared Vehicle Communication Protocols](#3-shared-vehicle-communication-protocols)
  - [3.1 Wake-Up (`HVWU`), Master Ignition (`0x060`), `VNMF` (`0x62x`) & Sleep](#31-wake-up-hvwu-master-ignition-0x060-vnmf-0x62x--sleep)
  - [3.2 Cross-Bus Gateway Routing (`CIM` & `ICM2`)](#32-cross-bus-gateway-routing-cim--icm2)
  - [3.3 Dual-Bus CAN ID Collisions (Same Hex ID, Different Bus & Meaning)](#33-dual-bus-can-id-collisions-same-hex-id-different-bus--meaning)
  - [3.4 Node-Alive Supervision (`0x570`–`0x582`) & GMLAN Diagnostics](#34-node-alive-supervision-0x5700x582--gmlan-diagnostics)
- [4. Master CAN Bus Message Reference (Every Non-Security I-Bus & P-Bus Frame)](#4-master-can-bus-message-reference-every-non-security-i-bus--p-bus-frame)
- [5. How to Do This Yourself: Clean-Room Analysis & Cross-Module Memory Map Guide](#5-how-to-do-this-yourself-clean-room-analysis--cross-module-memory-map-guide)
  - [5.1 Legal Ground Rules for Clean-Room Interoperability Research](#51-legal-ground-rules-for-clean-room-interoperability-research)
  - [5.2 Step 1 — Bench & Live Bus Capture Setup](#52-step-1--bench--live-bus-capture-setup)
  - [5.3 Step 2 — Bench Inspection of Your Own Module's Architecture](#53-step-2--bench-inspection-of-your-own-modules-architecture)
  - [5.4 Step 3 — Identifying CAN Descriptor Tables & Encoding Formulas](#54-step-3--identifying-can-descriptor-tables--encoding-formulas)
  - [5.5 Step 4 — Master Cross-Module Memory Address Reference (All 11 ECUs)](#55-step-4--master-cross-module-memory-address-reference-all-11-ecus)
  - [5.6 Step 5 — Verifying Signals & Writing Clean-Room C99 Implementations](#56-step-5--verifying-signals--writing-clean-room-c99-implementations)
- [6. Vetronix Tech 2 (`MC68332` `CPU32`) & CANdi Bridge Architecture](#6-vetronix-tech-2-mc68332-cpu32--candi-bridge-architecture)
  - [6.1 Tech 2 Mainboard & 32 MB `SAAB 148.000` PCMCIA Linear Flash Architecture](#61-tech-2-mainboard--32-mb-saab-148000-pcmcia-linear-flash-architecture)
  - [6.2 CANdi RS-232-to-CAN / SW-CAN Bridge Internals](#62-candi-rs-232-to-can--sw-can-bridge-internals)
- [7. Two-Tier GMLAN Security Architecture & Exact Bus Timing](#7-two-tier-gmlan-security-architecture--exact-bus-timing)
  - [7.1 Clean-Room Two-Tier Security Model (`TIS` SAS + Wire-Level Service `$27`)](#71-clean-room-two-tier-security-model-tis-sas--wire-level-service-27)
  - [7.2 Exact GMLAN / ISO-TP Timing Parameters & `TH8056` SWCAN Mode Table](#72-exact-gmlan--iso-tp-timing-parameters--th8056-swcan-mode-table)
  - [7.3 `$A9 81` UUDT DTC Stream, `.gbf` / `00_MOD*` SPS Containers & Why UDS `$22` Returns `NRC 0x11`](#73-a9-81-uudt-dtc-stream-gbf--00_mod-sps-containers--why-uds-22-returns-nrc-0x11)
  - [7.4 Supplemental Signal Decode Clarifications (`0x070`, `0x210`/`0x310`, `0x301`, `0x530`, `0x535`)](#74-supplemental-signal-decode-clarifications-0x070-0x2100x310-0x301-0x530-0x535)
- [8. Platform-Agnostic C99 Reference Header](#8-platform-agnostic-c99-reference-header)
- [9. Master Saab 9-3 (9440) Open-Source Ecosystem (All 27 Repositories)](#9-master-saab-9-3-9440-open-source-ecosystem-all-27-repositories)
- [10. Support, Legal Notice & Disclaimer](#10-support-legal-notice--disclaimer)

---

## 1. Physical Network Topology & Electrical Backbone

### 1.1 Four-Network Overview

The 2003–2006 Saab 9-3 (`9440`) separates real-time drivetrain control, cabin body electronics, dash-top display rendering, and optical audio transport into four distinct physical links bridged by **two gateways** (**`CIM`** and **`ICM2`**):

| Bus | Physical Layer | Speed | OBD-II (`445`) Pins | Gateway(s) | Domain & Termination |
| :--- | :--- | :---: | :---: | :---: | :--- |
| **P-Bus** | 2-wire differential CAN (`ISO 11898`, `CAN-H` Blue / `CAN-L` White) | `500 kbps` | `Pin 6` (`H`), `Pin 14` (`L`) | `CIM`, `ICM2` | Powertrain & stability; **`120 Ω` in `CIM` + `120 Ω` in `T8 ECM`** (`60 Ω` parallel) |
| **I-Bus** | 1-wire `GMLAN SWCAN` (`SAE J2411`, Green `0.5 mm²`, `0–5V` data / `12V` `HVWU`) | `33.333 kbps` | `Pin 1` | `CIM`, `ICM2` | Cabin, lighting, doors, cluster, climate & locks; distributed ~`9.1 kΩ` transceiver loads |
| **O-Bus** | `MOST25` plastic optical fiber ring (`650 nm` red LED) | `22.5 MHz` | None *(bridged via P-Bus)* | `ICM2` *(sole master)* | Audio/telematics/nav (`EHU`, `CDF`/`CDCF`, `AMP1`, `AMP2`, `CDCR`, `DVD`, `CU`/`PU`, `DAB`) & chime audio |
| **SID-HPD** | Half-duplex differential UART over CAN physical layer (`8N1`) | `115.2 kbps` | None | `ICM2` *(Pins 7–9)* | Dedicated point-to-point link from `ICM2` to dash-top `SID` (`384×64` green + `64×64` amber LCD) |

### 1.2 P-Bus Topology & Pass-Through Chain (`500 kbps`)

![P-Bus Topology Diagram](images/PBusDiagram.png)

- **Physical Chain (`F6I04B-1`):** `445` (OBD-II Pins 6/14) → **`703` (`CIM`, `120 Ω` terminator)** → `736` (`ICM` Pins 6/5 → 4/3) → `J73/J74` (`658` `YRS` stub) → `382/671` (`TCS/ESP` Pins 14/13 → 2/1) → `502a` (`TCM` Pins 36/35 → 25/26, *automatic only*) → `664` (`AHL`, *Xenon only*) → `342` (`UEC` bulkhead pass-through Pins 44/45 & 17 → 1/30; *UEC MCU is not on P-Bus*) → **`589A` (`Trionic 8 ECM` Pins 5/6, `120 Ω` terminator)**.
- **Harness Rule:** Unplugging `ICM` (`Pins 3–6`), `ESP`, or `TCM` breaks the series P-Bus loop unless the in/out pairs are jumpered; unplugging `CIM` or `T8` removes one `120 Ω` terminator.

### 1.3 I-Bus Daisy-Chain Ring Topology (`33.333 kbps` SWCAN)

![I-Bus Topology Diagram](images/IBusDiagram.png)

- **Redundant Closed Loop (`F6I04A`):** Unlike a linear bus, I-Bus leaves **`703` (`CIM` Pin 4)**, threads in/out through `540` (`MIU` 8→7) → `342` (`UEC` 3→2/50F) → `597` (`AHM`) / `J100` (`DDM`/`RLDM` stubs) → `701` (`REC` 5→4/6, `SPA`/`SRM` stubs) → `J105` (`PDM`/`RRDM`/`DSM` stubs) → `707` (`BCM` B41→B40) → `216` (`ACC` 29→28) → `736` (`ICM` 2→1) → `J72` (`ISM` & `726` `SLM` console stubs) → `331` (`ACM` 9→8), and **returns to `703` (`CIM` Pin 20)**, with OBD-II `445` Pin 1 fed from `CIM` Pin 19.
- **Harness Rule:** Unplugging **one** pass-through module opens one side of the ring while both halves remain connected back through `CIM` (`Pins 4 & 20`), whereas unplugging **two** pass-through modules isolates every ECU trapped between them. Always jumper pass-through pins (`ICM 1↔2`, `MIU 7↔8`, `BCM B40↔B41`, `ACC 28↔29`) when removing hardware.

### 1.4 O-Bus Optical Ring (`22.5 MHz` MOST25) & `SID-HPD` Link

![O-Bus Topology Diagram](images/OBusDiagram.png)

- **Optical Ring Isolation:** **No powertrain or body ECU connects to O-Bus.** `ICM` (`736`) is the sole ring master and diagnostic proxy (`P-Bus 0x251–0x25A`). Any break in the optical loop (`ICM → CU/PU → DVD → CDCR → AMP2 → AMP1 → EHU → CDF/CDCF → ICM`, plus optional `DAB`) mutes factory MOST audio and turn-signal click synthesis, but **never** affects engine starting or CAN communication.
- **`SID-HPD` Differential UART:** `ICM2` wakes `SID` (`541`) with `+5V` on `Pin 9` and exchanges `[DLC][Opcode][Args...][Checksum]` packets (`Checksum = (DLC + sum(payload)) & 0xFF`, `0x1C` `ACK` / `0x1B` `NAK`) at `115,200 bps` over `Pins 7–8`.

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 2. Master ECU & Node Directory

Every addressable controller across P-Bus, I-Bus, and O-Bus:

| Ref | Module | Full Name | Bus(es) | MCU & Software Revision | VNMF | Alive | Diag `Req` → `USDT` / `UUDT` |
| :---: | :--- | :--- | :---: | :--- | :---: | :---: | :---: |
| `589A` | **`ECM` (`T8`)** | Trionic 8 Engine Control Module | P-Bus | Dual Motorola `MC68332` (`55569581`) | — | — | `0x7E0` → `0x7E8` / `0x5E8` |
| `502a` | **`TCM`** | Aisin `AW55-50SN` Transmission Control | P-Bus | Renesas `SH7055` (`55560822 AA`) | — | — | `0x7E1` → `0x7E9` / `0x5E9` |
| `382/671` | **`ESP` / `ABS`** | Electronic Stability / Brake Control (+ `658` `YRS`) | P-Bus | Bosch/ATE (`ESP` + Yaw Rate Sensor) | — | — | `0x243` → `0x643` / `0x543` *(P-Bus)* |
| `664` | **`AHL`** | Automatic Headlamp Leveling *(Xenon)* | P-Bus | Xenon range controller | — | — | `0x249` → `0x649` / `0x549` *(P-Bus)* |
| `703` | **`CIM`** | Column Integration Module *(Master Gateway)* | **P + I** | Renesas `M16C/6N4` (`12842079 AA`) | `0x621` | `0x570`* | P: `0x245` → `0x645` / `0x545`; I: `0x241` → `0x641` / `0x541` |
| `736` | **`ICM2`** | Infotainment Control Module *(MOST Gateway)* | **P + I + O** | NEC `V850/SF1` (`12782531 AA`) | `0x627` | — | `0x247` → `0x647` / `0x547` |
| `707` | **`BCM`** | Body Control Module *(Master Clock/Lights)* | I-Bus | Freescale `MC9S12` (`12779988 AA`) | `0x622` | `0x571` | `0x242` → `0x642` / `0x542` |
| `702D` | **`DDM`** | Driver Door Module | I-Bus | Motorola `MC68HC908AZ60A` (`12772005 BA`) | `0x623` | `0x573` | `0x243` → `0x643` / `0x543` |
| `357Dk` | **`DSM`** | Driver Seat Module *(Memory Seats)* | I-Bus | Freescale `MC9S12` (`12765984 CA`) | `0x624` | `0x574` | `0x244` → `0x644` / `0x544` |
| `216` | **`ACC`** | Automatic Climate Control | I-Bus | Freescale `MC9S12DG128` (`12758248 CA`) | `0x625` | `0x575` | `0x245` → `0x645` / `0x545` |
| `540` | **`MIU`** | Main Instrument Unit *(Cluster)* | I-Bus | Freescale `MC9S12DG128` (`12763132 AA`) | `0x626` | `0x576` | `0x246` → `0x646` / `0x546` |
| `702P` | **`PDM`** | Passenger Door Module | I-Bus | Motorola `MC68HC908AZ60A` (`12772004 BA`) | `0x628` | `0x578` | `0x248` → `0x648` / `0x548` |
| `701` | **`REC`** | Rear Electrical Center | I-Bus | NEC `78K0` (`12772126 AE`) | `0x629` | `0x57A` | `0x249` → `0x649` / `0x549` |
| `702RL` | **`RLDM`** | Rear Left Door Module | I-Bus | Motorola `MC68HC908AZ60A` (`12772003 BA`) | `0x62A` | `0x57B` | `0x24A` → `0x64A` / `0x54A` |
| `702RR` | **`RRDM`** | Rear Right Door Module | I-Bus | Motorola `MC68HC908AZ60A` (`12772002 BA`) | `0x62B` | `0x57C` | `0x24B` → `0x64B` / `0x54B` |
| `182` | **`SRM`** | Sunroof Module *(or Convertible `CTM`)* | I-Bus | NEC `78K0` (`12755983 EA`) | `0x62D` | `0x57F` | `0x24D` → `0x64D` / `0x54D` |
| `342` | **`UEC`** | Underhood Electrical Center | I-Bus | NEC `78K0` (`12783250 BE`) | `0x62F` | `0x582` | `0x24F` → `0x64F` / `0x54F` |
| `630` | **`SPA`** | Saab Parking Assistance | I-Bus | `MC68HC08` / `S12` (`12782474 AA`) | `0x63B` | `0x577` | `0x25B` → `0x65B` / `0x55B` |
| `726` | **`SLM`** | Shift Lever Module *(Automatic Gear Selector)* | I-Bus | Floor shifter controller *(Auto only)* | `0x63C` | — | `0x25C` → `0x65C` / `0x55C` |
| `725` | **`ISM`** | Ignition Switch Module *(+ `SCL` on `CIM` LIN)* | I-Bus | Console key switch (`0x090` TX; `SCL` is `CIM` LIN slave) | — | `0x570`* | Via `CIM` (`0x241` / `0x245`) |
| `331` | **`ACM` (`SDM`)** | Airbag / Sensing & Diagnostic Module | I-Bus | SRS controller (`0x070` TX) | `0x637` | `0x57D` | `0x257` → `0x657` / `0x557` |
| `597` | **`PHM` / `AHM`** | Parking / Auxiliary Fuel-Fired Heater | I-Bus | Optional heater controller | `0x63E` | `0x57E` | `0x25E` → `0x65E` / `0x55E` |
| — | **`TPMS`** | Tire Pressure Monitoring System (`0x530` TX) | I-Bus | Optional 4-corner RF receiver | `0x63F` | `0x580` | `0x25F` → `0x65F` / `0x55F` |
| `353–752` | **O-Bus Slaves** | `EHU`, `CDF`/`CDCF`, `AMP1`, `AMP2`, `CDCR`, `DVD`, `CU`/`PU`, `DAB` | O-Bus | Bridged to P-Bus by `ICM2` (`12761497`+) | — | — | `0x251–0x25A` → `0x651–0x65A` / `0x551–0x55A` *(P-Bus)* |

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 3. Shared Vehicle Communication Protocols

### 3.1 Wake-Up (`HVWU`), Master Ignition (`0x060`), `VNMF` (`0x62x`) & Sleep

1. **Sleeping Bus Wake (`0x100` `HVWU`):** A sleeping I-Bus transceiver monitors the line for a **`12V` High-Voltage Wake-Up** pulse. The initiating node (`CIM` on key/remote unlock, `BCM`/`DDM` on door open, or a bench tool) places its SWCAN transceiver into `HVWU` mode, transmits an empty **`0x100` (`DLC = 0`)** frame, waits `~25 ms`, and returns to normal `5V` `33.333 kbps` mode.
2. **GMLAN Virtual Network Management (`0x620`–`0x63F`, `DLC = 8`):**
   - Each I-Bus node owns `0x620 + NodeID`. Upon waking or activating a Virtual Network, it sends one initial frame (`b0 = 0x01`, `b1:b2` = active VN bitmask, `b3..b7 = 0x00`), then repeats a keep-alive (`b0 = 0x00`) every **`3000 ms`**.
3. **Master Ignition Broadcast (`0x060`, `DLC = 3`, `CIM → I-Bus`):**
   - `b0:b1` encodes power mode: **`00 00`** = Off / Sleep Permitted, **`40 00`** = Key-In, **`00 20`** = Lock / Accessory, **`00 60`** = Ignition `+15` ON, **`00 A0`** = Engine Running / Cranking. `b2` encodes battery voltage (`0x8A` ≈ `13.8V`).
4. **The 8-Second Sleep Rule (Critical for Custom Hardware):** When `0x060` drops to `00 00` (or disappears for `> 5000 ms`), **every I-Bus controller must halt all periodic TX (`0x62x` and application frames)**. After **`8000 ms`** of bus silence, all SWCAN transceivers drop into low-microamp sleep. Any node that continues transmitting with key-OFF holds the entire car awake and drains the battery overnight.

### 3.2 Cross-Bus Gateway Routing (`CIM` & `ICM2`)

```mermaid
flowchart LR
    subgraph PBUS["P-Bus (500 kbps High-Speed CAN)"]
        T8["Trionic 8 ECM<br/>0x110, 0x120, 0x300, 0x301,<br/>0x348, 0x410, 0x510"]
        TCM["AW55-50SN TCM<br/>0x128, 0x150, 0x320, 0x518"]
        ESP["ESP / ABS / YRS<br/>0x158, 0x180, 0x280,<br/>0x290, 0x380, 0x381"]
    end

    CIM["CIM (703)<br/>Master P↔I Gateway<br/>SAS 0x130, Ign 0x140,<br/>Stalks 0x290/0x2B0/0x2F0"]
    ICM["ICM2 (736)<br/>Infotainment Gateway<br/>Dimmer 0x460, Btns 0x310,<br/>Clock-Set 0x670, Dual 0x740"]

    subgraph IBUS["I-Bus (33.333 kbps Single-Wire CAN)"]
        MIU["MIU Cluster<br/>Odo 0x450, 0x390"]
        BCM["BCM<br/>Lights 0x300, Blink 0x211,<br/>Doors 0x490, Clock 0x520"]
        UEC_REC["UEC (0x370, 0x144)<br/>REC (0x380, 0x143)"]
        ACC_BODY["ACC (0x400), SPA (0x183),<br/>Doors (0x320–0x350),<br/>SRM (0x470), DSM (0x480)"]
    end

    OBUS["O-Bus (MOST25)<br/>EHU, CDF/CDCF, AMP1/2, CDCR, DVD, CU/PU, DAB"]
    SID["SID-HPD (115.2k UART)<br/>384×64 LCD + Icons"]

    PBUS <--> CIM <--> IBUS
    PBUS <--> ICM <--> IBUS
    ICM <--> OBUS
    ICM <--> SID
```

| Source Signal (Origin Bus) | Gateway | Destination Frame (Target Bus) | Purpose & Transformation |
| :--- | :---: | :--- | :--- |
| `T8 0x110` (RPM/MIL) + `ESP 0x280` (Wheel Speed) | **`CIM`** | `I-Bus 0x108` (`DLC = 6`, `100 ms`) | Packs engine-running (`b0[0]`), 16-bit BE RPM (`b1:b2`), `km/h × 10` (`b3:b4`), `MIL` (`b5[0]`) for `MIU`, `ICM2`, `BCM`, `UEC`, `ACC` |
| `T8 0x300` (`b6` raw fuel) & `0x510` (`b1` coolant) | **`CIM`** | `I-Bus 0x535` & `I-Bus 0x170` | Feeds `MIU` fuel gauge (`0x535` `b1`) and coolant gauge / `ACC` heater warmup (`0x170` `b1 = T_C + 40`) |
| `TCM 0x320` (PRNDM gear & warning) | **`CIM`** | `I-Bus 0x230` (`DLC = 1`) | Drives `MIU` LCD gear indicator (`b0[6:4]`) & `ICM2` shift alert (`b0[7]`) |
| `ESP 0x380` (ABS/EBD/ESP active & brake) | **`CIM`** | `I-Bus 0x091` & `I-Bus 0x210` | Drives `MIU` ABS/EBD fault lamps (`0x091`), `REC` brake lights (`0x091` `b1[7]`), and `MIU` ESP triangle (`0x210` `b0[6:5]`) |
| `ACC 0x400` (`b0[1]` A/C, `b0[2]` fan) | **`CIM`** | `P-Bus 0x330` & `I-Bus 0x160` | Requests `T8` idle/torque bump & fan control (`0x330`) and `UEC` A/C compressor clutch (`0x160`) |
| `ICM2 0x310` (`b1[0]` `ESP OFF` button) | **`CIM`** | `P-Bus` chassis request | Toggles `ESP`/`TCS` intervention mode in `ESP` controller |
| `P-Bus 0x251`–`0x25A` (Tech 2 ISO-TP) | **`ICM2`** | `O-Bus` ↔ `P-Bus 0x651–0x65A` / `0x551–0x55A` | Proxies OBD-II diagnostics to/from optical ring slaves (or emulates them virtually when O-Bus is removed) |
| `I-Bus` warnings + `0x460` (`b4` dimmer) | **`ICM2`** | `SID-HPD` (`115.2 kbps` UART) | Renders text/icons onto dash-top `SID` and scales LCD backlight via UART opcode `0x80` |

### 3.3 Dual-Bus CAN ID Collisions (Same Hex ID, Different Bus & Meaning)

> [!IMPORTANT]
> Saab 9-3 reuses standard 11-bit CAN IDs independently on P-Bus and I-Bus for unrelated signals. Never merge P-Bus and I-Bus logs without tagging the source channel! *(Only `0x101`, `0x740`, and `0x741` share semantics across both buses.)*

| CAN ID | On P-Bus (`500 kbps`) | On I-Bus (`33.333 kbps`) |
| :---: | :--- | :--- |
| **`0x120`** | `T8 → P-Bus` (`DLC = 7`, `10 ms`): Aircharge, throttle & torque bounds | `CIM → I-Bus` (`DLC = 3`): Auxiliary gateway status |
| **`0x140`** | `CIM → T8/TCM` (`DLC = 8`, `20 ms`): Ignition state, crank mode, mod-4 counter & `0xE0` checksum | `CIM → I-Bus` (`DLC = 5`, `500 ms`): Ignition & alternator `D+` charging status |
| **`0x180`** | `ESP → P-Bus` (`DLC = 4`, `30 ms`): Fast 16-bit BE chassis sensor (`b2:b3`) | `CIM/SPA → I-Bus` (`DLC = 5`): Bridged drivetrain / turbo boost telemetry |
| **`0x210`** | `CIM → P-Bus` (`DLC = 2`): Gateway status | `BCM/CIM → I-Bus` (`DLC = 8`): Body locks, `ESP` lamp (`b0[6:5]`), `LHD/RHD` (`b5[7]`) |
| **`0x220`** | `CIM → P-Bus` (`DLC = 8`): Column gateway status | `CIM → I-Bus` (`DLC = 8`): Steering angle & comfort status |
| **`0x242`** | `T8 → P-Bus` (`DLC = 8`): Auxiliary powertrain gateway frame | `Tester → BCM` (I-Bus physical GMLAN diag request) |
| **`0x243` / `0x543` / `0x643`** | `Tester ↔ ESP/ABS` (P-Bus physical GMLAN diag trio) | `Tester ↔ DDM` (I-Bus physical GMLAN diag trio) |
| **`0x245` / `0x545` / `0x645`** | `Tester ↔ CIM` (P-Bus physical GMLAN diag trio) | `Tester ↔ ACC` (I-Bus physical GMLAN diag trio) |
| **`0x249` / `0x549` / `0x649`** | `Tester ↔ AHL` (P-Bus Xenon headlamp leveling diag trio) | `Tester ↔ REC` (I-Bus physical GMLAN diag trio) |
| **`0x257` / `0x557` / `0x657`** | `Tester ↔ ICM2 (CU/PU MOST25 Proxy)` (P-Bus physical diag trio) | `Tester ↔ ACM (Airbag/SDM)` (I-Bus physical diag trio) |
| **`0x290`** | `ESP/YRS → P-Bus` (`DLC = 8`): 4 × 14-bit yaw rate & lateral acceleration | `CIM → I-Bus` (`DLC = 5`, `200 ms`): Turn-signal (`b4[7:6]`) & wiper/washer stalks |
| **`0x300`** | `T8 → P-Bus` (`DLC = 8`, `100 ms`): Powertrain & raw fuel telemetry (`b6`) | `BCM → I-Bus` (`DLC = 2`, `200 ms`): Exterior lighting command & high-beam telltale |
| **`0x301`** | `T8 → P-Bus` (`DLC = 8`, `100 ms`): Secondary boost & powertrain warning (`b0[3]`) | `CIM → P-Bus/Gateway` (`DLC = 1`): Auxiliary status |
| **`0x320`** | `TCM → P-Bus` (`DLC = 8`, `100 ms`): `PRNDM` gear, Park/Neutral & gearbox fault | `DDM/CIM → I-Bus` (`DLC = 6`): Driver door, central locking & trunk command |
| **`0x330`** | `CIM → T8` (`DLC = 1–2`): Bridged `ACC` A/C clutch & fan load request | `PDM → I-Bus` (`DLC = 2`): Passenger Door Module status & customization |
| **`0x380`** | `ESP → P-Bus` (`DLC = 8`): ABS/ESP stability intervention & brake pressure | `REC → I-Bus` (`DLC = 6`, `500 ms`): Brake switch (`b0[5]`) & 8-ch rear bulb-out flags |
| **`0x410`** | `T8 → P-Bus` (`DLC = 7`, `100 ms`): Engine torque limits & cruise feedback | `CIM → I-Bus` (`DLC = 5`): Vehicle configuration broadcast |
| **`0x490`** | `T8 → P-Bus` (`DLC = 8`, Event): Powertrain calibration sync | `BCM → I-Bus` (`DLC = 2`): 5 door/trunk/hood ajar flags & audible chime triggers |

### 3.4 Node-Alive Supervision (`0x570`–`0x582`) & GMLAN Diagnostics

- **1-Byte Node-Alive Monitors (`0x570`–`0x582`, I-Bus, `DLC = 1`):** Supervised by `ICM2` (`RX[07..25]`). Each body ECU packs its 3-bit health state into `b0[7:5]` (`b0 >> 5 == 1` → **`0x20`** nominal healthy).
- **GMLAN Diagnostic Trios (`ISO 15765-2`):**
  - **Functional Broadcast (`0x101` on P-Bus & I-Bus, `0x7DF` OBD-II on P-Bus):** GMLAN functional frames on `0x101` use extended addressing with **`b0 = 0xFE`** target functional address: `FE 01 28` (`DisableNormalComm` — mutes periodic frames during diagnostics), `FE 01 3E` / `FE 02 3E 80` (`TesterPresent`), `FE 01 20` (`ReturnToNormal`). *(OBD-II `0x7DF` uses standard `02 01 0C ...` framing.)*
  - **Physical Request → `USDT` / `UUDT`:** Every GMLAN body/gateway node listens with standard 1-byte ISO-TP PCI on **`0x240 + ID`** (`0x241`–`0x25F`, `0x251–0x25A` on P-Bus for MOST slaves, `0x7E0`/`0x7E1` for `T8`/`TCM`), answers single/multi-frame ISO-TP commands (`0x10`, `0x1A`, `0x3B`, `0x3E`, `0xA5`, `0xAE`) on **`0x640 + ID`** (`0x7E8`/`0x7E9`), and streams `0xA9` DTCs / `0xAA` live DPIDs on **`0x540 + ID`** (`0x5E8`/`0x5E9`), terminating every DTC list with **`81 00 00 00 7E`** (`0 DTCs` when sent alone). For `$A9 81` DTC queries, **`03 A9 81 12`** is sent exclusively to **`ECM` (`0x7E0`)** and **`CU` (`0x257`)**, while **`03 A9 81 10`** is used for all other ECUs.
  - **`0xAE` (`DeviceControl`) Actuation:** Directly commands relays, lamps, steppers, gauges, or Starter Relay `R8` for bench testing; automatically releases if `0x3E` (`TesterPresent`) lapses for **`> 2000 ms`** (or immediately on `CPID 0x00` / `SID 0x20`).

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 4. Master CAN Bus Message Reference (Every Non-Security I-Bus & P-Bus Frame)

Standard 11-bit CAN identifiers across **I-Bus (`33.333 kbps`)** and **P-Bus (`500 kbps`)**, sorted numerically from `0x060` to `0x7E9` (anti-theft and access-control frames intentionally omitted):

| CAN ID | Bus | DLC | Rate / Trigger | TX Node | Primary RX Nodes | Function & Bit-Level Signal Summary | Example Payload (Hex) |
| :--- | :---: | :---: | :--- | :--- | :--- | :--- | :--- |
| **`0x060`** | I-Bus | 3 | `500 ms` + Event | `CIM` | **All I-Bus Nodes** | **Master Ignition, Sleep Gate & Battery:** `b0:b1` = `00 00` Sleep, `40 00` Key-In, `00 20` Acc, `00 60` Ign ON, `00 A0` Run/Crank; `b2` = battery V (`0x8A` ≈ `13.8V`) | `00 A0 8A` |
| **`0x070`** | I-Bus | 2–4 | `500 ms` | `ACM` (`SDM`) | `MIU`, `ICM2`, `ACC` | **Airbag / SRS Status:** `b0[7]` (`0x80`) & `b0[5]` (`0x20`) = SRS warning telltale & SID fault flags | `00 00` |
| **`0x080`** | Dual | 8 | Event / Sync | `CIM` | Gateway / `CIM` | High-priority gateway synchronization frame | `00 00 00 00 00 00 00 00` |
| **`0x090`** | I-Bus | 1 | `500–3000 ms` | `ISM` | `CIM`, `MIU`, `ICM2`, `UEC`, `REC`, `ACC`, `DSM` | **Ignition Switch Module Status:** `b0[7]` (`0x80`) active; `b0[6]` (`0x40`) = switch fault after 1 s settle *(distinct from `726 SLM` Shift Lever Module & `CIM` LIN `SCL`)* | `80` |
| **`0x091`** | I-Bus | 4 | `200–500 ms` | `CIM` *(from ESP)* | `MIU`, `ICM2`, `REC`, `ACC` | **Bridged Brake & ABS/EBD Status:** `b1[7]` (`0x80`) = **Brake pedal active**; `b0 & 0x0C`, `b1 & 0x13` = ABS/EBD warning lamps; `b3` cruise flags | `00 80 00 00` |
| **`0x100`** | I-Bus | 0 | Event (Wake) | Any I-Bus ECU | **All I-Bus Transceivers** | **SWCAN High-Voltage Wake-Up (`HVWU`):** Empty `DLC = 0` frame driven at `12V` (`MODE0=0, MODE1=1`) to wake sleeping transceivers | *(empty, DLC 0)* |
| **`0x101`** | **P + I** | 8 | On Diag (`<2 s`) | Tester | **All GMLAN Nodes** | **Functional GMLAN Broadcast:** Extended target `b0 = 0xFE` + ISO-TP `FE 01 28` (`DisableNormalComm`), `FE 01 3E` (`TesterPresent`), `FE 01 20` (`ReturnToNormal`) | `FE 01 3E 00 00 00 00 00` |
| **`0x102`** | P-Bus | 8 | Event / Sync | `CIM` | `T8`, `TCM` | High-priority P-Bus powertrain gateway synchronization | `00 00 00 00 00 00 00 00` |
| **`0x108`** | I-Bus | 6–7 | `50–100 ms` | `CIM` *(from T8/ESP)* | `MIU`, `ICM2`, `BCM`, `UEC`, `REC`, `ACC`, `SPA`, Doors, `SRM`, `DSM` | **Bridged Powertrain Telemetry:** `b0[0]` = engine running, `b0[2:1]` oil/temp gate, `b1:b2` = 16-bit BE **`RPM`**, `b3:b4` = 16-bit BE **`km/h × 10`**, `b5[0]` = **`MIL`/`CEL`** | `01 03 52 03 E8 00` |
| **`0x110`** | P-Bus | 7–8 | `10 ms` | `T8 ECM` | `TCM`, `ESP`, `CIM`, `ICM2` | **Fast Engine RPM, Torque & Pedal:** `b0[7]` (`0x80`) valid; `b1:b2` = 16-bit BE **`RPM`**; `b3` = pedal (`>0xCC` driving lockout); `b4:b6` = actual engine torque | `80 03 52 00 00 00 00 00` |
| **`0x120`** | P-Bus | 7–8 | `10 ms` | `T8 ECM` | `TCM`, `ESP`, `ICM2` | **Fast Aircharge, Throttle & Torque Bounds:** `b0[7]` valid; `(b1<<4)\|(b2>>4)` = 12-bit air/throttle value; driver requested torque | `80 14 00 00 00 00 00 00` |
| `0x120` | I-Bus | 3 | Periodic | `CIM` | Gateway | Auxiliary column gateway status | `00 00 00` |
| **`0x128`** | P-Bus | 8 | `20 ms` | `TCM` | `T8 ECM` | **TCM Shift Torque Reduction Request:** Commands spark/throttle torque cut during automatic gear shifts (`b0:b1`) | `00 00 00 00 00 00 00 00` |
| **`0x130`** | P-Bus | 8 | `20 ms` | `CIM` (`SAS`) | `ESP` / `TCS` | **Steering Angle Sensor (`SAS`):** `b0` cal flags (`0x01` OK); `b2[7]` valid + `((b2&0x7F)<<8)\|b3` = 15-bit BE angle; `b4[4]` valid + `((b4&0x0F)<<8)\|b5` = 12-bit BE rate | `01 00 80 00 10 00 10 00` |
| **`0x135`** | I-Bus | 1 | `100 ms` | `ICM2` | Body *(variant)* | Fast variant switch broadcast (active when `0x210` `b4[6:3] == 3`; `0x00` idle) | `00` |
| **`0x140`** | P-Bus | 8 | `20 ms` | `CIM` | `T8 ECM`, `TCM` | **P-Bus Ignition & Rolling Counter:** `b0[7:6]=11` Ign ON, `b0[1:0]` mod-4 counter (`0..3`), `b1` crank mode (`0x03` KOEO), `b2=0x20`, `b3=0xFC`, `b4 = 0xE0 - ctr` rolling checksum | `C0 03 20 FC E0 00 00 00` |
| **`0x140`** | I-Bus | 5 | `500 ms` | `CIM` | `MIU`, `ICM2`, `SPA`, `PDM`, `RRDM` | **I-Bus Ignition & Alternator Charging Status:** `b0` ignition/crank state & battery/alternator (`D+`) warning lamp trigger | `01 00 00 00 00` |
| **`0x143`** | I-Bus | 1 | Event / Fast | `REC` / `CIM` | `UEC`, `ACC`, `RRDM` | **Underhood/Rear Power State Synchronization Request:** `b0[4:2]` 3-bit power mode, `b0[6]` flag A, `b0[7]` gate B | `04` |
| **`0x144`** | I-Bus | 1 | On `0x143` | `UEC` | `REC`, `RRDM` | **Underhood Power & Relay Synchronization Feedback:** Mirrors evaluated `0x143` state from `UEC` back to `REC` | `04` |
| **`0x150`** | P-Bus | 8 | `10 ms` | `TCM` | `T8 ECM`, `ESP` | **High-Rate TCM Status:** Torque converter lockup, turbine speed, line pressure & active gear ratio | `00 00 00 00 00 00 00 00` |
| **`0x158`** | P-Bus | 8 | `10–20 ms` | `ESP` / `TCS` | `T8 ECM` | **Fast ESP/TCS Torque Intervention:** Requests immediate engine torque reduction/increase for wheel-slip stability | `00 00 00 00 00 00 00 00` |
| **`0x160`** | I-Bus | 4 | Periodic / Event | `CIM` | `UEC`, `REC`, `MIU`, `ICM2`, `SPA`, `PDM` | **Bridged A/C Clutch, Cooling Fan & Powertrain Alerts:** Relays `ACC 0x400` / `T8` compressor & fan commands to `UEC`; `b0[4,0]` warnings | `00 00 00 00` |
| **`0x170`** | I-Bus | 3 | `500 ms` | `CIM` *(from T8)* | `MIU`, `ICM2`, `BCM`, `ACC` | **Bridged Coolant Temp & Service Ack:** `b0[1:0]` temp/oil alerts; **`b1 = temp_C + 40`** (`90 °C` → `0x82`); `b2 == 0xFF` clears `0x310` `ServiceResetReq` | `00 82 00` |
| **`0x180`** | P-Bus | 4 | `30 ms` | `ESP` / Chassis | `ICM2` | **Fast Chassis Sensor:** `b0[6]` (`0x40`) valid; `b2:b3` = 16-bit BE dynamics value | `40 00 03 E8` |
| **`0x180`** | I-Bus | 5 | `100–500 ms` | `CIM` / `SPA` | `MIU`, `ICM2` | **Bridged Drivetrain & Turbo Boost:** Scaled intake manifold pressure (`0x00` vac, `0x80` `0 bar`, `0xFF` max boost) & status | `00 80 00 00 00` |
| **`0x183`** | I-Bus | 3 | Event / Active | `SPA` | `ICM2`, `BCM`, `CIM` | **Saab Parking Assistance (`SPA`) Status:** `b0[7:6]==1` & `b0[5]` (`0x20`) active; `b0[4:2]` rear obstacle distance / fault warnings for SID | `60 00 00` |
| `0x190` | I-Bus | 1 | `1000 ms` | Body | `ICM2` | Auxiliary warning flags (`b0[7]` & `b0[6]`) | `00` |
| `0x1B0` | P-Bus | 3–5 | Periodic | `CIM` | `ESP` / Chassis | Column / steering status broadcast | `00 00 00` |
| **`0x200`** | I-Bus | 2–5 | Event | `ICM2` / `CIM` | `UEC`, `REC`, `BCM` | **Horn, Washer & Auxiliary Command:** `b0` horn/washer trigger; `b1[5:4]` 2-bit mode, `b2:b3` parameters | `00 10 01 00 00` |
| `0x201` | I-Bus | 2 | Event | Body | `CIM` | Auxiliary body switch feedback | `00 00` |
| **`0x210`** | I-Bus | 8 | `500 ms` + Event | `BCM` / `CIM` | **All Cabin/Door Nodes** | **Body Comfort, ESP Lamp & LHD/RHD Config:** `b0[6:5]` (`1`/`2`) = `MIU` **ESP/TCS lamp**; `b4[6:3]` variant; **`b5[7]` = LHD (`0`) / RHD (`1`)** (swaps door ajar & rear fog!) | `00 00 00 00 00 00 00 00` |
| `0x210` | P-Bus | 2 | Periodic | `CIM` | Powertrain | Bridged body gateway flags | `00 00` |
| **`0x211`** | I-Bus | 4 | `330 ms` (Blink) | `BCM` | `UEC`, `REC`, `MIU`, `ICM2` | **Turn-Signal & Hazard Blink Master:** `b2` = **`0xA8` Left**, **`0x54` Right**, **`0xFC` Hazards**, **`0x00` Off**; `b3 >> 1` = ON duration in `10 ms` ticks (`0x43` → `330 ms` click) | `00 00 A8 43` |
| **`0x220`** | I-Bus | 8 | `500 ms` | `CIM` | `ICM2`, `BCM`, `MIU`, `REC`, `DDM`, `PDM` | **Steering & Comfort Gateway:** `b0[4,3,1]` steering/column flags, `b5:b6` comfort state, `b7[4:0]` status | `10 00 00 00 00 00 00 00` |
| `0x220` | P-Bus | 8 | Periodic | `CIM` | Chassis | P-Bus column comfort gateway frame | `00 00 00 00 00 00 00 00` |
| **`0x230`** | I-Bus | 1 | `500 ms` | `CIM` *(from TCM)* | `MIU`, `ICM2`, `BCM`, `ACC`, `DDM`, `PDM` | **Bridged Automatic Gear Display (`PRNDM`):** `b0[6:4]` = gear display enum (`P/R/N/D/M`); `b0[7]` (`0x80`) = check-gearbox warning | `00` |
| **`0x241`** | I-Bus | 8 | On Diag | Tester | `CIM` | **GMLAN Physical Diag Request → `CIM` (I-Bus)** (ISO-TP; replies on `0x641` / `0x541`) | `01 3E 00 00 00 00 00 00` |
| `0x242` | P-Bus | 8 | Event / Periodic | `T8 ECM` | `CIM` | Auxiliary powertrain gateway status frame (`T8` TX handle) | `00 00 00 00 00 00 00 00` |
| **`0x242`** | I-Bus | 8 | On Diag | Tester | `BCM` | **GMLAN Physical Diag Request → `BCM`** (ISO-TP; replies on `0x642` / `0x542`) | `02 1A 90 00 00 00 00 00` |
| **`0x243`** | P-Bus | 8 | On Diag | Tester | `ESP` / `ABS` | **GMLAN Physical Diag Request → `ESP` / `ABS`** (P-Bus ISO-TP; replies on `0x643` / `0x543`) | `01 3E 00 00 00 00 00 00` |
| **`0x243`** | I-Bus | 8 | On Diag | Tester | `DDM` | **GMLAN Physical Diag Request → `DDM`** (I-Bus ISO-TP; replies on `0x643` / `0x543`) | `01 3E 00 00 00 00 00 00` |
| **`0x244`** | I-Bus | 8 | On Diag | Tester | `DSM` | **GMLAN Physical Diag Request → `DSM`** (ISO-TP; replies on `0x644` / `0x544`) | `01 3E 00 00 00 00 00 00` |
| **`0x245`** | P-Bus | 8 | On Diag | Tester | `CIM` | **GMLAN Physical Diag Request → `CIM` (P-Bus)** (ISO-TP; replies on `0x645` / `0x545`) | `01 3E 00 00 00 00 00 00` |
| **`0x245`** | I-Bus | 8 | On Diag | Tester | `ACC` | **GMLAN Physical Diag Request → `ACC`** (ISO-TP & `0xAE` blower/flap control; replies on `0x645` / `0x545`) | `04 AE 04 02 EE 00 00 00` |
| **`0x246`** | I-Bus | 8 | On Diag | Tester | `MIU` | **GMLAN Physical Diag Request → `MIU`** (ISO-TP & `0xAE` needle/lamp test; replies on `0x646` / `0x546`) | `02 10 03 00 00 00 00 00` |
| **`0x247`** | **P + I** | 8 | On Diag | Tester | `ICM2` | **GMLAN Physical Diag Request → `ICM2`** (ISO-TP; write/IO `0x3B`/`0xAE` allowed on P-Bus only; replies `0x647` / `0x547`) | `03 A9 81 10 00 00 00 00` |
| **`0x248`** | I-Bus | 8 | On Diag | Tester | `PDM` | **GMLAN Physical Diag Request → `PDM`** (ISO-TP; replies on `0x648` / `0x548`) | `01 3E 00 00 00 00 00 00` |
| **`0x249`** | P-Bus | 8 | On Diag | Tester | `AHL` | **GMLAN Physical Diag Request → `AHL` (Xenon Headlamp Leveling)** (ISO-TP; replies on `0x649` / `0x549`) | `01 3E 00 00 00 00 00 00` |
| **`0x249`** | I-Bus | 8 | On Diag | Tester | `REC` | **GMLAN Physical Diag Request → `REC`** (ISO-TP & `0xAE` rear lamp/relay control; replies on `0x649` / `0x549`) | `03 A9 81 10 00 00 00 00` |
| **`0x24A`** | I-Bus | 8 | On Diag | Tester | `RLDM` | **GMLAN Physical Diag Request → `RLDM`** (ISO-TP; replies on `0x64A` / `0x54A`) | `01 3E 00 00 00 00 00 00` |
| **`0x24B`** | I-Bus | 8 | On Diag | Tester | `RRDM` | **GMLAN Physical Diag Request → `RRDM`** (ISO-TP; replies on `0x64B` / `0x54B`) | `01 3E 00 00 00 00 00 00` |
| **`0x24D`** | I-Bus | 8 | On Diag | Tester | `SRM` | **GMLAN Physical Diag Request → `SRM`** (ISO-TP; replies on `0x64D` / `0x54D`) | `01 3E 00 00 00 00 00 00` |
| **`0x24F`** | I-Bus | 8 | On Diag | Tester | `UEC` | **GMLAN Physical Diag Request → `UEC`** (ISO-TP & `0xAE` front lamp/relay control; replies on `0x64F` / `0x54F`) | `01 3E 00 00 00 00 00 00` |
| **`0x251`** | P-Bus | 8 | On Diag | Tester | `ICM2` *(O-Bus Proxy)* | **GMLAN Physical Diag Request → MOST25 Slot `0x11` (`EHU` Entertainment Head Unit)**; replies `0x651` / `0x551` | `01 3E 00 00 00 00 00 00` |
| **`0x252`** | P-Bus | 8 | On Diag | Tester | `ICM2` *(O-Bus Proxy)* | **GMLAN Physical Diag Request → MOST25 Slot `0x12` (`CDF` / `CDCF` Front CD Changer)**; replies `0x652` / `0x552` | `01 3E 00 00 00 00 00 00` |
| **`0x253`** | P-Bus | 8 | On Diag | Tester | `ICM2` *(O-Bus Proxy)* | **GMLAN Physical Diag Request → MOST25 Slot `0x13` (`AMP1` Under-Seat Amplifier)** *(Phase 2 MY07+ uses `0x253` on I-Bus for `SDAR`)*; replies `0x653` / `0x553` | `01 3E 00 00 00 00 00 00` |
| **`0x254`** | P-Bus | 8 | On Diag | Tester | `ICM2` *(O-Bus Proxy)* | **GMLAN Physical Diag Request → MOST25 Slot `0x14` (`AMP2` Trunk Power Amplifier)**; replies `0x654` / `0x554` | `01 3E 00 00 00 00 00 00` |
| **`0x255`** | P-Bus | 8 | On Diag | Tester | `ICM2` *(O-Bus Proxy)* | **GMLAN Physical Diag Request → MOST25 Slot `0x15` (`CDCR` Rear CD Changer)**; replies `0x655` / `0x555` | `01 3E 00 00 00 00 00 00` |
| **`0x256`** | P-Bus | 8 | On Diag | Tester | `ICM2` *(O-Bus Proxy)* | **GMLAN Physical Diag Request → MOST25 Slot `0x16` (`DVD` Navigation Drive)**; replies `0x656` / `0x556` | `01 3E 00 00 00 00 00 00` |
| **`0x257`** | P-Bus | 8 | On Diag | Tester | `ICM2` *(O-Bus Proxy)* | **GMLAN Physical Diag Request → MOST25 Slot `0x17` (`CU` / `PU` Communication / Phone Unit)**; replies `0x657` / `0x557` | `03 A9 81 12 00 00 00 00` |
| **`0x257`** | I-Bus | 8 | On Diag | Tester | `ACM` (`SDM`) | **GMLAN Physical Diag Request → `ACM` (`SDM` Airbag)** (I-Bus ISO-TP; replies on `0x657` / `0x557`) | `01 3E 00 00 00 00 00 00` |
| **`0x258`** | P-Bus | 8 | On Diag | Tester | `ICM2` *(O-Bus Proxy)* | **GMLAN Physical Diag Request → MOST25 Slot `0x18` (`DAB` Digital Audio Broadcast)**; replies `0x658` / `0x558` | `01 3E 00 00 00 00 00 00` |
| **`0x259`** | P-Bus | 8 | On Diag | Tester | `ICM2` *(O-Bus Proxy)* | **GMLAN Physical Diag Request → MOST25 Slot `0x19` (Reserved Proxy Slot #9)**; replies `0x659` / `0x559` | `01 3E 00 00 00 00 00 00` |
| **`0x25A`** | P-Bus | 8 | On Diag | Tester | `ICM2` *(O-Bus Proxy)* | **GMLAN Physical Diag Request → MOST25 Slot `0x1A` (Reserved Proxy Slot #10)**; replies `0x65A` / `0x55A` | `01 3E 00 00 00 00 00 00` |
| **`0x25B`** | I-Bus | 8 | On Diag | Tester | `SPA` | **GMLAN Physical Diag Request → `SPA`** (Parking Assistance; replies on `0x65B` / `0x55B`) | `01 3E 00 00 00 00 00 00` |
| **`0x25C`** | I-Bus | 8 | On Diag | Tester | `SLM` | **GMLAN Physical Diag Request → `SLM` (`726` Shift Lever Module)** (ISO-TP; replies on `0x65C` / `0x55C`) | `01 3E 00 00 00 00 00 00` |
| **`0x25E`** | I-Bus | 8 | On Diag | Tester | `PHM` / `AHM` | **GMLAN Physical Diag Request → `PHM` / `AHM` (`597` Parking Heater)** (ISO-TP; replies on `0x65E` / `0x55E`) | `01 3E 00 00 00 00 00 00` |
| **`0x25F`** | I-Bus | 8 | On Diag | Tester | `TPMS` | **GMLAN Physical Diag Request → `TPMS`** (ISO-TP; replies on `0x65F` / `0x55F`) | `01 3E 00 00 00 00 00 00` |
| **`0x280`** | P-Bus | 8 | `20–50 ms` | `ESP` / `ABS` | `T8`, `TCM`, `CIM`, `ICM2` | **4-Corner Wheel Speeds:** 4 × 15-bit BE wheel speeds (`FL b0:b1`, `FR b2:b3`, `RL b4:b5`, `RR b6:b7`; `hi[7]` = valid, `((hi&0x7F)<<8)\|lo`) | `83 E8 83 E8 83 E8 83 E8` |
| `0x288` | P-Bus | 4–8 | Periodic | `CIM` | `ESP` / Powertrain | Secondary steering column / chassis sync | `00 00 00 00` |
| **`0x290`** | P-Bus | 8 | `20–50 ms` | `ESP` / `YRS` | `T8`, `ICM2` | **Yaw Rate & Lateral Acceleration:** 4 × 14-bit BE chassis dynamics words (`hi[7]` = valid, `((hi&0x3F)<<8)\|lo`) | `80 00 80 00 80 00 80 00` |
| **`0x290`** | I-Bus | 5 | `200 ms` + Event | `CIM` | `UEC`, `REC`, `BCM`, `MIU`, `ICM2`, `ACC`, `RRDM` | **Turn-Signal, High-Beam Flash & Wiper/Washer Stalks:** `b0:b1` wiper/washer/flash; `b3` dimmer input; **`b4[6]` (`0x40`) = Left stalk**, **`b4[7]` (`0x80`) = Right stalk** | `00 00 00 80 40` |
| **`0x2B0`** | P-Bus | 2 | `100 ms` + Event | `CIM` | `T8 ECM` | **Cruise Control Stalk:** `b0[7]` (`0x80`) = Cruise Master ON/OFF; `b0[6:4]` (`0x70`) = 3-bit action (`IDLE`, `SET/+`, `RES/-`, `CANCEL`); `b1[5:4]` aux | `80 00` |
| **`0x2D0`** | I-Bus | 4 | Event / Periodic | `CIM` | `ICM2` | **Steering-Wheel Audio & Phone Buttons:** `VOL+/-`, `SEEK+/-`, `SRC`, `VOICE`/Phone switch ladder state | `00 00 00 00` |
| **`0x2F0`** | P-Bus | 4–8 | `50 ms` (`10 s` pulse) | `CIM` | `T8`, `TCM`, `ICM2` | **Sentronic `+/-` Shift & Column Heartbeat:** **`b0[2]` (`0x04`) = Shift A (`+`)**, **`b0[1]` (`0x02`) = Shift B (`-`)** (mutually exclusive!); `b0[0]`/`b2[4]` lockout; `b2` toggles `0xE0`→`0xE1` every 10 s | `2C 50 E0 40` |
| **`0x300`** | P-Bus | 8 | `100 ms` | `T8 ECM` | `TCM`, `CIM`, `ICM2` | **Powertrain & Raw Fuel Telemetry:** `b1=0x40` KOEO (`b1[7]` driving state); **`b6` = raw fuel level** (bridged to I-Bus `0x535`); `b7=0x20` | `00 40 00 00 00 00 65 20` |
| **`0x300`** | I-Bus | 2 | `200 ms` + Event | `BCM` | `UEC`, `REC`, `MIU`, `ICM2`, `CIM`, `SPA` | **Exterior Lighting Command:** `b0` (`0x01` Park, `0x02` Low, `0x04` High, `0x08` Front Fog, `0x10` Rear Fog, `0xE0` DRL); `b1` (`0x10` Low, **`0x20` High-Beam Telltale**, `b1[3]` fault) | `02 10` |
| **`0x301`** | P-Bus | 8 | `100 ms` | `T8 ECM` | `TCM`, `ICM2` | **Secondary Powertrain / Boost & SID Warning:** `b0[3]` (`0x08`) = SID engine alert flag; barometric/boost load bytes | `00 00 00 00 00 00 00 00` |
| `0x301` | I-Bus | 1 | Periodic | `CIM` | Gateway | Auxiliary column gateway status | `00` |
| **`0x310`** | I-Bus | 8 | `3000 ms` + Event | `ICM2` | `CIM`, `BCM`, `MIU`, `UEC`, `REC`, `ACC`, `SPA`, `SRM` | **ESP Button, Service Reset & User Customizations:** `b0[5:4]` Metric/Imperial units; **`b0[0]` = Service Reset req**; **`b1[0]` = `ESP OFF` button held**; `b3=0x42`, `b4=0x40` factory defaults; `b6[7:4]` lock mask | `00 00 00 42 40 00 00 00` |
| **`0x320`** | P-Bus | 8 | `100 ms` | `TCM` | `T8`, `ESP`, `CIM`, `ICM2` | **Automatic Gear (`PRNDM`), Park/Neutral & Sentronic Status:** `b0` current gear, `b1` manual/winter mode, `b3[0]` (`0x01`) = SID gearbox fault, `b5[7:2]` status | `00 00 00 00 00 00 00 00` |
| **`0x320`** | I-Bus | 6 | `500 ms` + Event | `DDM` / `CIM` | `BCM`, `REC`, `ICM2`, `ACC`, `PDM`, `RLDM`, `RRDM`, `SRM` | **Driver Door, Central Locking & Trunk Command:** `b0[1:0]` lock/deadlock state, power window master commands, trunk pop, `b5[6]` (`0x40`) door fault | `01 00 00 00 00 00` |
| **`0x330`** | P-Bus | 1–2 | Periodic / Event | `CIM` *(from ACC)* | `T8 ECM` | **Bridged A/C Compressor & Fan Load Request:** Relays `ACC 0x400` load demand onto P-Bus for `T8` idle/fan control | `00` |
| **`0x330`** | I-Bus | 2 | `500 ms` + Event | `PDM` | `BCM`, `ICM2`, `ACC`, `DDM`, `RLDM`, `RRDM` | **Passenger Door Module Status:** `b1[5:4]` lock/window/mirror state; `b0[1]` (`0x02`) SID fault flag; `b0[3:0]` mirror/seat-heat flags | `00 10` |
| **`0x340`** | I-Bus | 3–5 | `500 ms` + Event | `RLDM` / `CIM` | `BCM`, `MIU`, `ICM2`, `REC`, `ACC`, Doors, `SRM`, `DSM` | **Rear Left Door & Rear Defrost/Wiper Status:** `b0[1:0]` lock/window state; `b2[5]` (`0x20`) fault flag; `b4` rear defrost/wiper trigger | `01 00 00 00 00` |
| **`0x348`** | P-Bus | 3 | `300 ms` | `T8 ECM` | `CIM`, `ESP` | **Alternator Load, Emission & Thermal Status** | `00 00 00` |
| **`0x350`** | I-Bus | 3 | `500 ms` + Event | `RRDM` | `BCM`, `ICM2`, `CIM`, `ACC`, `DDM`, `PDM`, `RLDM` | **Rear Right Door Module Status:** `b0[1:0]` lock/window state; `b2[5]` (`0x20`) SID fault flag | `01 00 00` |
| **`0x370`** | I-Bus | 3–4 | `500 ms` + Event | `UEC` | `ICM2`, `MIU`, `BCM`, `REC`, `SPA`, `PDM` | **Exterior Lighting Gate & Front Bulb-Out Status:** `b0[3]` (`0x08`) Reverse; **`b1[7]` (`0x80`) = Parking/Headlights ON** (gates `0x460` & `MIU` backlights!); `b1[2]` Front Fog, `b1[1]` Rear Fog; `b2[7:5]` front bulb-out warnings | `00 80 00 00` |
| **`0x375`** | I-Bus | 1 | Event / Periodic | `UEC` | Body / `BCM` | **Auxiliary Front Relay & Headlamp Washer Status** | `00` |
| **`0x380`** | P-Bus | 8 | `20–50 ms` | `ESP` / `ABS` | `T8`, `TCM`, `CIM`, `ICM2` | **Primary ABS/ESP Stability & Brake Dynamics:** Active ABS/TCS/ESP intervention flags, master-cylinder brake pressure, `b7[4]` status | `00 00 00 00 00 00 00 10` |
| **`0x380`** | I-Bus | 6 | `500 ms` + Event | `REC` | `ICM2`, `MIU`, `BCM`, `UEC`, `ACC`, `SPA` | **Rear Lamps, Brake Switch & 8-Channel Bulb-Out:** **`b0[5]` (`0x20`) = Brake/handbrake active**; **`b2[7:0]` + `b3[7]` = 8 rear bulb-out flags** (`b2[2:1]` L/R fog swapped by `0x210` `b5[7]`); `b5[5:2]` trailer/rear alerts | `20 00 00 00 00 00` |
| **`0x381`** | P-Bus | 7–8 | `50 ms` | `ESP` / `ABS` | `T8`, `TCM` | **Secondary ESP/ABS Chassis Dynamics** | `00 00 00 00 00 00 00 00` |
| `0x385` | I-Bus | 4 | Periodic | Body | `CIM` | Auxiliary body / convertible top status | `00 00 00 00` |
| **`0x388`** | P-Bus | 6–8 | `50 ms` | `CIM` | `T8`, `TCM` | **Shifter Gate & Column Mode Status:** `b3[7]` (`0x80`) gate valid; `b5[4:3]` (`0x18`) 2-bit Sentronic M-gate / mode enum | `00 00 00 80 00 08` |
| **`0x390`** | I-Bus | 4 | `500–1000 ms` | `MIU` / `CIM` | `ICM2`, `BCM` | **Cluster Warning & Fuel Sender Status:** `b0[1]` (`0x02`) ignition-gated warning; `b1` status; `b2:b3` cluster data | `00 01 00 00` |
| `0x3B0` | I-Bus | 2 | Event / Periodic | `CIM` | Body | Secondary column lighting / switch status broadcast | `00 00` |
| `0x3D8` | I-Bus | 4 | Event / Periodic | `CIM` | Body | Secondary column comfort status broadcast | `00 00 00 00` |
| **`0x400`** | I-Bus | 3 | `500 ms` + Event | `ACC` | `CIM`, `BCM`, `ICM2`, `SRM`, `DSM` | **A/C Compressor & Cooling Fan Request:** **`b0[1]` (`0x02`) = A/C clutch ON**, **`b0[2]` (`0x04`) = Cooling fan ON**; `b1:b2` evaporator/pressure load | `06 00 00` |
| **`0x410`** | P-Bus | 7 | `100 ms` | `T8 ECM` | `CIM`, `ESP` | **Engine Configuration, Cruise State & Torque Limits** | `00 00 00 00 00 00 00` |
| `0x410` | I-Bus | 5 | Periodic | `CIM` | Body | Vehicle configuration broadcast | `00 00 00 00 00` |
| `0x418` | I-Bus | 2 | Periodic | `CIM` | Body | Column chime / reminder status | `00 00` |
| `0x430` | I-Bus | 1–2 | `1000 ms` | Body | `ICM2`, `ACC` | Powertrain-gated body warning (`b0[3]` / `0x08`) | `00` |
| **`0x440`** | I-Bus | 3 | `1000 ms` + Event | `BCM` | `ICM2`, `CIM`, `ACC`, Doors, `SRM` | **Body & Lighting Fault Alerts (13 SID Alerts):** `b0[6,0]`, `b1[7:5,4,3,1]`, and all 8 bits of `b2[7:0]` (`00 00 00` = no faults) | `00 00 00` |
| **`0x445`** | I-Bus | 4 | `1000 ms` | `BCM` | `ICM2`, `MIU`, `ACC`, `REC`, `SPA`, Doors, `SRM` | **Ambient Outside Temperature:** **`b1` = raw sensor byte** (`temp_C = (b1 / 2.0) - 40.0`; e.g., `0x64` = `10.0 °C`, `0x78` = `20.0 °C`) | `00 78 00 00` |
| **`0x450`** | I-Bus | 5 | `1000 ms` | `MIU` | `ICM2`, `BCM`, `CIM` | **Master Odometer & Trip Counter:** `b0[7]` (`0x80`) = valid; `b1..b4` = 32-bit BE cumulative vehicle distance | `80 00 02 49 F0` |
| `0x452` | I-Bus | 5 | Periodic / Sync | `CIM` | `MIU` | Cluster odometer & distance gateway synchronization | `00 00 00 00 00` |
| **`0x460`** | I-Bus | 5 | `1000 ms` + Event | `ICM2` | `MIU`, `BCM`, `ACC`, Doors | **Illumination, Dimmer & Night Panel:** **`b0[6]` (`0x40`) = Night Panel ON**, `b0[7]` ambient invalid; **`b1` = Cluster PWM**, **`b2` = Switch PWM** (both `0x00` when `0x370` `b1[7]==0`), `b3` ambient sensor, **`b4` = LCD/SID PWM** | `00 FF FF 03 FC` |
| **`0x470`** | I-Bus | 1 | `1000 ms` + Event | `SRM` | `ICM2`, `BCM`, `CIM`, `ACC`, `DDM`, `RLDM` | **Sunroof / Convertible Roof Status:** `(b0 & 0x0F) >> 2` roof state / pinch warning (`0x00` closed/idle) | `00` |
| **`0x480`** | I-Bus | 1–2 | `1000 ms` + Event | `DSM` | `ICM2`, `DDM`, `PDM`, `RLDM` | **Driver Seat Memory & Profile Status:** `b0[0]` (`0x01`) driver memory recall / status flag | `00` |
| `0x481` | I-Bus | 1 | `1000 ms` | Body | `ICM2`, `RLDM` | Body sensor / alarm status | `00` |
| **`0x490`** | I-Bus | 2 | `500 ms` + Event | `BCM` | `ICM2`, `MIU`, `CIM`, `UEC`, `REC`, `ACC`, `RLDM` | **Door / Trunk / Hood Ajar & Chime Requests:** `b0[0..5]` = FL, FR, RL, RR, Trunk, Hood ajar (FL/FR swapped on RHD `0x210` `b5[7]=1`), `b0[7:6]` dome; `b1` = lights-on / seatbelt chimes | `00 00` |
| `0x490` | P-Bus | 8 | Event | `T8 ECM` | `CIM` | Secondary powertrain calibration sync (`0x032A24`) | `00 00 00 00 00 00 00 00` |
| **`0x500`** | I-Bus | 3–4 | Event / Periodic | `SPA` / `BCM` | `ICM2`, `MIU`, `CIM`, `BCM`, `ACC` | **Audible Chime & Audio Mute Request:** `b0[1]` (`0x02`) = mute audio & sound park-assist / warning chime; `b1:b2` cadence | `02 00 00` |
| **`0x510`** | P-Bus | 3 | `1000 ms` | `T8 ECM` | `TCM`, `CIM`, `ICM2` | **Slow Engine Telemetry:** `b1` = engine coolant / thermal byte (`T_C + 40`), engine variant & oil status | `00 82 00` |
| **`0x518`** | P-Bus | 3–8 | `1000 ms` | `TCM` | `T8`, `ICM2` | **Slow Transmission Telemetry:** `b1` = ATF temperature (`T_C + 40`) & adaptive shift status | `00 78 00` |
| **`0x520`** | I-Bus | 6 | `1000 ms` | `BCM` *(sole TX)* | `ICM2`, `MIU`, `CIM`, `UEC`, `REC`, `ACC`, Doors, `SRM`, `DSM` | **Master Vehicle Clock & Date:** `b0`=Yr(`+2000`), `b1[3:0]`=Mo, `b2[4:0]`=Day, `b3[4:0]`=Hr, `b4[5:0]`=Min, `b5[5:0]`=Sec, **`b5[7]` (`0x80`) = Unset/Invalid** | `1A 0C 06 0E 1E 2D` |
| **`0x530`** | I-Bus | 7 | `1000 ms` | `TPMS` | `ICM2`, `MIU` | **TPMS 4-Corner Tire Pressure Status:** `b0` & `b1` corner nibbles (`1` = OK, `2` = Low, `3` = Flat); `b6[7]` (`0x80`) system fault | `01 01 00 00 00 00 00` |
| **`0x532`** | I-Bus | 3 | `1000 ms` | `BCM` | `ICM2` | **BCM Subsystem Warnings:** `b0[7:5]` mode (`1`/`3` active); `b0[4,3,2]` = SID body/lamp warning flags | `20 00 00` |
| **`0x535`** | I-Bus | 3 | `1000 ms` | `CIM` / `BCM` | `MIU`, `ICM2` | **Fuel Tank Level & Low-Fuel Flag:** `b0[5]` (`0x20`) active; **`b1` = fuel level** (`0x00` Empty + low-fuel lamp, `0x80` 50%, `0xFF` Full) | `20 C0 00` |
| **`0x541`** | I-Bus | 5–8 | On `0x241` `0xA9` | `CIM` | Tester | **GMLAN UUDT DTC / DPID Stream ← `CIM` (I-Bus)** (`81 00 00 00 7E` = 0 DTCs) | `81 00 00 00 7E` |
| **`0x542`** | I-Bus | 5–8 | On `0x242` `0xA9` | `BCM` | Tester | **GMLAN UUDT DTC / DPID Stream ← `BCM`** | `81 00 00 00 7E` |
| **`0x543`** | P-Bus | 5–8 | On `0x243` `0xA9` | `ESP` / `ABS` | Tester | **GMLAN UUDT DTC / DPID Stream ← `ESP` / `ABS`** | `81 00 00 00 7E` |
| **`0x543`** | I-Bus | 5–8 | On `0x243` `0xA9` | `DDM` | Tester | **GMLAN UUDT DTC / DPID Stream ← `DDM`** | `81 00 00 00 7E` |
| **`0x544`** | I-Bus | 5–8 | On `0x244` `0xA9` | `DSM` | Tester | **GMLAN UUDT DTC / DPID Stream ← `DSM`** | `81 00 00 00 7E` |
| **`0x545`** | P-Bus | 5–8 | On `0x245` `0xA9` | `CIM` | Tester | **GMLAN UUDT DTC / DPID Stream ← `CIM` (P-Bus)** | `81 00 00 00 7E` |
| **`0x545`** | I-Bus | 8 | Periodic / `0xA9` | `ACC` | Tester / Bus | **GMLAN UUDT DTC Stream & Climate Telemetry ← `ACC`** | `81 00 00 00 7E 00 00 00` |
| **`0x546`** | I-Bus | 5–8 | On `0x246` `0xA9` | `MIU` | Tester | **GMLAN UUDT DTC / DPID Stream ← `MIU`** | `81 00 00 00 7E` |
| **`0x547`** | **P + I** | 5–8 | On `0x247` `0xA9` | `ICM2` | Tester | **GMLAN UUDT DTC / DPID Stream ← `ICM2`** (`81 <Hi> <Lo> <Sym> <Stat>`, end `81 00 00 00 7E`; count `82 00 <N>`) | `81 00 00 00 7E 00 00 00` |
| **`0x548`** | I-Bus | 5–8 | On `0x248` `0xA9` | `PDM` | Tester | **GMLAN UUDT DTC / DPID Stream ← `PDM`** | `81 00 00 00 7E` |
| **`0x549`** | P-Bus | 5–8 | On `0x249` `0xA9` | `AHL` | Tester | **GMLAN UUDT DTC / DPID Stream ← `AHL`** | `81 00 00 00 7E` |
| **`0x549`** | I-Bus | 5–8 | On `0x249` `0xA9` | `REC` | Tester | **GMLAN UUDT DTC / DPID Stream ← `REC`** | `81 00 00 00 7E` |
| **`0x54A`** | I-Bus | 5–8 | On `0x24A` `0xA9` | `RLDM` | Tester | **GMLAN UUDT DTC / DPID Stream ← `RLDM`** | `81 00 00 00 7E` |
| **`0x54B`** | I-Bus | 5–8 | On `0x24B` `0xA9` | `RRDM` | Tester | **GMLAN UUDT DTC / DPID Stream ← `RRDM`** | `81 00 00 00 7E` |
| **`0x54D`** | I-Bus | 5–8 | On `0x24D` `0xA9` | `SRM` | Tester | **GMLAN UUDT DTC / DPID Stream ← `SRM`** | `81 00 00 00 7E` |
| **`0x54F`** | I-Bus | 5–8 | On `0x24F` `0xA9` | `UEC` | Tester | **GMLAN UUDT DTC / DPID Stream ← `UEC`** | `81 00 00 00 7E` |
| **`0x551`** | P-Bus | 8 | On `0x251` `0xA9` | `ICM2` *(O-Bus Proxy)* | Tester | **GMLAN UUDT DTC / DPID Stream ← MOST25 Slot `0x11` (`EHU`)** | `81 00 00 00 7E 00 00 00` |
| **`0x552`** | P-Bus | 8 | On `0x252` `0xA9` | `ICM2` *(O-Bus Proxy)* | Tester | **GMLAN UUDT DTC / DPID Stream ← MOST25 Slot `0x12` (`CDF` / `CDCF`)** | `81 00 00 00 7E 00 00 00` |
| **`0x553`** | P-Bus | 8 | On `0x253` `0xA9` | `ICM2` *(O-Bus Proxy)* | Tester | **GMLAN UUDT DTC / DPID Stream ← MOST25 Slot `0x13` (`AMP1`)** | `81 00 00 00 7E 00 00 00` |
| **`0x554`** | P-Bus | 8 | On `0x254` `0xA9` | `ICM2` *(O-Bus Proxy)* | Tester | **GMLAN UUDT DTC / DPID Stream ← MOST25 Slot `0x14` (`AMP2`)** | `81 00 00 00 7E 00 00 00` |
| **`0x555`** | P-Bus | 8 | On `0x255` `0xA9` | `ICM2` *(O-Bus Proxy)* | Tester | **GMLAN UUDT DTC / DPID Stream ← MOST25 Slot `0x15` (`CDCR`)** | `81 00 00 00 7E 00 00 00` |
| **`0x556`** | P-Bus | 8 | On `0x256` `0xA9` | `ICM2` *(O-Bus Proxy)* | Tester | **GMLAN UUDT DTC / DPID Stream ← MOST25 Slot `0x16` (`DVD`)** | `81 00 00 00 7E 00 00 00` |
| **`0x557`** | P-Bus | 8 | On `0x257` `0xA9` | `ICM2` *(O-Bus Proxy)* | Tester | **GMLAN UUDT DTC / DPID Stream ← MOST25 Slot `0x17` (`CU` / `PU`)** | `81 00 00 00 7E 00 00 00` |
| **`0x557`** | I-Bus | 5–8 | On `0x257` `0xA9` | `ACM` (`SDM`) | Tester | **GMLAN UUDT DTC / DPID Stream ← `ACM` (Airbag)** | `81 00 00 00 7E` |
| **`0x558`** | P-Bus | 8 | On `0x258` `0xA9` | `ICM2` *(O-Bus Proxy)* | Tester | **GMLAN UUDT DTC / DPID Stream ← MOST25 Slot `0x18` (`DAB`)** | `81 00 00 00 7E 00 00 00` |
| **`0x559`** | P-Bus | 8 | On `0x259` `0xA9` | `ICM2` *(O-Bus Proxy)* | Tester | **GMLAN UUDT DTC / DPID Stream ← MOST25 Slot `0x19` (Reserved #9)** | `81 00 00 00 7E 00 00 00` |
| **`0x55A`** | P-Bus | 8 | On `0x25A` `0xA9` | `ICM2` *(O-Bus Proxy)* | Tester | **GMLAN UUDT DTC / DPID Stream ← MOST25 Slot `0x1A` (Reserved #10)** | `81 00 00 00 7E 00 00 00` |
| **`0x55B`** | I-Bus | 5–8 | On `0x25B` `0xA9` | `SPA` | Tester | **GMLAN UUDT DTC / DPID Stream ← `SPA`** | `81 00 00 00 7E` |
| **`0x55C`** | I-Bus | 5–8 | On `0x25C` `0xA9` | `SLM` | Tester | **GMLAN UUDT DTC / DPID Stream ← `SLM` (`726` Shift Lever Module)** | `81 00 00 00 7E` |
| **`0x55E`** | I-Bus | 5–8 | On `0x25E` `0xA9` | `PHM` / `AHM` | Tester | **GMLAN UUDT DTC / DPID Stream ← `PHM` / `AHM`** | `81 00 00 00 7E` |
| **`0x55F`** | I-Bus | 5–8 | On `0x25F` `0xA9` | `TPMS` | Tester | **GMLAN UUDT DTC / DPID Stream ← `TPMS`** | `81 00 00 00 7E` |
| **`0x570`** | I-Bus | 1 | `1000 ms` | `CIM` / `ISM` | `ICM2` | **Node-Alive Monitor (`0x570`):** `b0 >> 5 == 1` (`0x20` healthy) | `20` |
| **`0x571`** | I-Bus | 1 | `1000 ms` | `BCM` | `ICM2` | **Node-Alive Monitor ← `BCM`** (`0x20` healthy) | `20` |
| `0x572` | I-Bus | 1 | `1000 ms` | Optional Body | `ICM2` | **Node-Alive Monitor (`0x572`)** (`0x20` healthy) | `20` |
| **`0x573`** | I-Bus | 1 | `1000 ms` | `DDM` | `ICM2` | **Node-Alive Monitor ← `DDM`** (`0x20` healthy) | `20` |
| **`0x574`** | I-Bus | 1 | `1000 ms` | `DSM` | `ICM2` | **Node-Alive Monitor ← `DSM`** (`0x20` healthy) | `20` |
| **`0x575`** | I-Bus | 1 | `1000 ms` | `ACC` | `ICM2` | **Node-Alive Monitor & Mode ← `ACC`** (`b0[7:5]=1` → `0x20` healthy) | `20` |
| **`0x576`** | I-Bus | 1 | `1000 ms` | `MIU` | `ICM2` | **Node-Alive Monitor ← `MIU`** (`0x20` healthy) | `20` |
| **`0x577`** | I-Bus | 1 | `1000 ms` | `SPA` | `ICM2` | **Node-Alive Monitor ← `SPA`** (`0x20` healthy) | `20` |
| **`0x578`** | I-Bus | 1 | `1000 ms` | `PDM` | `ICM2` | **Node-Alive Monitor ← `PDM`** (`0x20` healthy) | `20` |
| `0x579` | I-Bus | 1 | `1000 ms` | Optional Body | `ICM2` | **Node-Alive Monitor (`0x579`)** (`0x20` healthy) | `20` |
| **`0x57A`** | I-Bus | 1 | `1000 ms` | `REC` | `ICM2` | **Node-Alive Monitor ← `REC`** (`0x20` healthy) | `20` |
| **`0x57B`** | I-Bus | 1 | `1000 ms` | `RLDM` | `ICM2` | **Node-Alive Monitor ← `RLDM`** (`0x20` healthy) | `20` |
| **`0x57C`** | I-Bus | 1 | `1000 ms` | `RRDM` | `ICM2` | **Node-Alive Monitor ← `RRDM`** (`0x20` healthy) | `20` |
| `0x57D` | I-Bus | 1 | `1000 ms` | `ACM` / Opt Body | `ICM2` | **Node-Alive Monitor (`0x57D`)** (`0x20` healthy) | `20` |
| `0x57E` | I-Bus | 1 | `1000 ms` | `AHM` / Opt Body | `ICM2` | **Node-Alive Monitor (`0x57E`)** (`0x20` healthy) | `20` |
| **`0x57F`** | I-Bus | 1 | `1000 ms` | `SRM` | `ICM2` | **Node-Alive Monitor ← `SRM`** (`0x20` healthy) | `20` |
| `0x580` | I-Bus | 1 | `1000 ms` | `TPMS` / Opt Body | `ICM2` | **Node-Alive Monitor (`0x580`)** (`0x20` healthy) | `20` |
| `0x581` | I-Bus | 1 | `1000 ms` | `CTM` / Opt Body | `ICM2` | **Node-Alive Monitor (`0x581`)** (`0x20` healthy) | `20` |
| **`0x582`** | I-Bus | 1 | `1000 ms` | `UEC` | `ICM2` | **Node-Alive Monitor ← `UEC`** (`0x20` healthy) | `20` |
| **`0x5E8`** | P-Bus | 8 | On `0x7E0` `0xA9` | `T8 ECM` | Tester | **GMLAN UUDT DTC / Live DPID Stream ← `Trionic 8`** | `81 00 00 00 7E 00 00 00` |
| **`0x5E9`** | P-Bus | 8 | On `0x7E1` `0xA9` | `TCM` | Tester | **GMLAN UUDT DTC / Live DPID Stream ← `TCM`** | `81 00 00 00 7E 00 00 00` |
| `0x600` | I-Bus | 3 | Event | `CIM` | Gateway | Auxiliary network coordination frame | `00 00 00` |
| **`0x621`** | I-Bus | 8 | `3000 ms` (Awake) | `CIM` | **All I-Bus VNMF** | **VNMF Heartbeat — Node `0x01` (`CIM`):** `01 FF...` init, `00 FF...` cont; halted on sleep | `00 FF 00 00 00 00 00 00` |
| **`0x622`** | I-Bus | 8 | `3000 ms` (Awake) | `BCM` | **All I-Bus VNMF** | **VNMF Heartbeat — Node `0x02` (`BCM`)** | `00 00 00 00 00 00 00 00` |
| **`0x623`** | I-Bus | 8 | `3000 ms` (Awake) | `DDM` | **All I-Bus VNMF** | **VNMF Heartbeat — Node `0x03` (`DDM`)** | `00 00 00 00 00 00 00 00` |
| **`0x624`** | I-Bus | 8 | `3000 ms` (Awake) | `DSM` | **All I-Bus VNMF** | **VNMF Heartbeat — Node `0x04` (`DSM`)** | `00 00 00 00 00 00 00 00` |
| **`0x625`** | I-Bus | 8 | `3000 ms` (Awake) | `ACC` | **All I-Bus VNMF** | **VNMF Heartbeat — Node `0x05` (`ACC`)** | `00 00 00 00 00 00 00 00` |
| **`0x626`** | I-Bus | 8 | `3000 ms` (Awake) | `MIU` | **All I-Bus VNMF** | **VNMF Heartbeat — Node `0x06` (`MIU`)** | `00 00 00 00 00 00 00 00` |
| **`0x627`** | I-Bus | 8 | `3000 ms` (Awake) | `ICM2` | **All I-Bus VNMF** | **VNMF Heartbeat — Node `0x07` (`ICM2`)** | `00 00 00 00 00 00 00 00` |
| **`0x628`** | I-Bus | 8 | `3000 ms` (Awake) | `PDM` | **All I-Bus VNMF** | **VNMF Heartbeat — Node `0x08` (`PDM`)** | `00 00 00 00 00 00 00 00` |
| **`0x629`** | I-Bus | 8 | `3000 ms` (Awake) | `REC` | **All I-Bus VNMF** | **VNMF Heartbeat — Node `0x09` (`REC`)** | `00 00 00 00 00 00 00 00` |
| **`0x62A`** | I-Bus | 8 | `3000 ms` (Awake) | `RLDM` | **All I-Bus VNMF** | **VNMF Heartbeat — Node `0x0A` (`RLDM`)** | `00 00 00 00 00 00 00 00` |
| **`0x62B`** | I-Bus | 8 | `3000 ms` (Awake) | `RRDM` | **All I-Bus VNMF** | **VNMF Heartbeat — Node `0x0B` (`RRDM`)** | `00 00 00 00 00 00 00 00` |
| **`0x62D`** | I-Bus | 8 | `3000 ms` (Awake) | `SRM` | **All I-Bus VNMF** | **VNMF Heartbeat — Node `0x0D` (`SRM`)** | `00 00 00 00 00 00 00 00` |
| **`0x62F`** | I-Bus | 8 | `3000 ms` (Awake) | `UEC` | **All I-Bus VNMF** | **VNMF Heartbeat — Node `0x0F` (`UEC`)** | `00 00 00 00 00 00 00 00` |
| **`0x63B`** | I-Bus | 8 | `3000 ms` (Awake) | `SPA` | **All I-Bus VNMF** | **VNMF Heartbeat — Node `0x1B` (`SPA`)** | `00 00 00 00 00 00 00 00` |
| **`0x641`** | I-Bus | 8 | On `0x241` | `CIM` | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← `CIM` (I-Bus)** | `01 7E 00 00 00 00 00 00` |
| **`0x642`** | I-Bus | 8 | On `0x242` | `BCM` | Tester / `CIM` | **GMLAN USDT ISO-TP Diagnostic Response ← `BCM`** | `01 7E 00 00 00 00 00 00` |
| **`0x643`** | P-Bus | 8 | On `0x243` | `ESP` / `ABS` | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← `ESP` / `ABS`** | `01 7E 00 00 00 00 00 00` |
| **`0x643`** | I-Bus | 8 | On `0x243` | `DDM` | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← `DDM`** | `01 7E 00 00 00 00 00 00` |
| **`0x644`** | I-Bus | 8 | On `0x244` | `DSM` | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← `DSM`** | `01 7E 00 00 00 00 00 00` |
| **`0x645`** | P-Bus | 8 | On `0x245` | `CIM` | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← `CIM` (P-Bus)** | `01 7E 00 00 00 00 00 00` |
| **`0x645`** | I-Bus | 8 | On `0x245` | `ACC` | Tester / `CIM` | **GMLAN USDT ISO-TP Diagnostic Response ← `ACC`** (e.g., `02 EE 04` blower ack) | `02 EE 04 00 00 00 00 00` |
| **`0x646`** | I-Bus | 8 | On `0x246` | `MIU` | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← `MIU`** | `01 7E 00 00 00 00 00 00` |
| **`0x647`** | **P + I** | 8 | On `0x247` | `ICM2` | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← `ICM2`** | `01 7E 00 00 00 00 00 00` |
| **`0x648`** | I-Bus | 8 | On `0x248` | `PDM` | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← `PDM`** | `01 7E 00 00 00 00 00 00` |
| **`0x649`** | P-Bus | 8 | On `0x249` | `AHL` | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← `AHL`** | `01 7E 00 00 00 00 00 00` |
| **`0x649`** | I-Bus | 8 | On `0x249` | `REC` | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← `REC`** | `01 7E 00 00 00 00 00 00` |
| **`0x64A`** | I-Bus | 8 | On `0x24A` | `RLDM` | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← `RLDM`** | `01 7E 00 00 00 00 00 00` |
| **`0x64B`** | I-Bus | 8 | On `0x24B` | `RRDM` | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← `RRDM`** | `01 7E 00 00 00 00 00 00` |
| **`0x64D`** | I-Bus | 8 | On `0x24D` | `SRM` | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← `SRM`** | `01 7E 00 00 00 00 00 00` |
| **`0x64F`** | I-Bus | 8 | On `0x24F` | `UEC` | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← `UEC`** | `01 7E 00 00 00 00 00 00` |
| **`0x651`** | P-Bus | 8 | On `0x251` | `ICM2` *(O-Bus Proxy)* | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← MOST25 Slot `0x11` (`EHU`)** | `01 7E 00 00 00 00 00 00` |
| **`0x652`** | P-Bus | 8 | On `0x252` | `ICM2` *(O-Bus Proxy)* | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← MOST25 Slot `0x12` (`CDF` / `CDCF`)** | `01 7E 00 00 00 00 00 00` |
| **`0x653`** | P-Bus | 8 | On `0x253` | `ICM2` *(O-Bus Proxy)* | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← MOST25 Slot `0x13` (`AMP1`)** | `01 7E 00 00 00 00 00 00` |
| **`0x654`** | P-Bus | 8 | On `0x254` | `ICM2` *(O-Bus Proxy)* | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← MOST25 Slot `0x14` (`AMP2`)** | `01 7E 00 00 00 00 00 00` |
| **`0x655`** | P-Bus | 8 | On `0x255` | `ICM2` *(O-Bus Proxy)* | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← MOST25 Slot `0x15` (`CDCR`)** | `01 7E 00 00 00 00 00 00` |
| **`0x656`** | P-Bus | 8 | On `0x256` | `ICM2` *(O-Bus Proxy)* | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← MOST25 Slot `0x16` (`DVD`)** | `01 7E 00 00 00 00 00 00` |
| **`0x657`** | P-Bus | 8 | On `0x257` | `ICM2` *(O-Bus Proxy)* | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← MOST25 Slot `0x17` (`CU` / `PU`)** | `01 7E 00 00 00 00 00 00` |
| **`0x657`** | I-Bus | 8 | On `0x257` | `ACM` (`SDM`) | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← `ACM` (Airbag)** | `01 7E 00 00 00 00 00 00` |
| **`0x658`** | P-Bus | 8 | On `0x258` | `ICM2` *(O-Bus Proxy)* | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← MOST25 Slot `0x18` (`DAB`)** | `01 7E 00 00 00 00 00 00` |
| **`0x659`** | P-Bus | 8 | On `0x259` | `ICM2` *(O-Bus Proxy)* | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← MOST25 Slot `0x19` (Reserved #9)** | `01 7E 00 00 00 00 00 00` |
| **`0x65A`** | P-Bus | 8 | On `0x25A` | `ICM2` *(O-Bus Proxy)* | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← MOST25 Slot `0x1A` (Reserved #10)** | `01 7E 00 00 00 00 00 00` |
| **`0x65B`** | I-Bus | 8 | On `0x25B` | `SPA` | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← `SPA`** | `01 7E 00 00 00 00 00 00` |
| **`0x65C`** | I-Bus | 8 | On `0x25C` | `SLM` | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← `SLM` (`726`)** | `01 7E 00 00 00 00 00 00` |
| **`0x65E`** | I-Bus | 8 | On `0x25E` | `PHM` / `AHM` | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← `PHM` / `AHM`** | `01 7E 00 00 00 00 00 00` |
| **`0x65F`** | I-Bus | 8 | On `0x25F` | `TPMS` | Tester | **GMLAN USDT ISO-TP Diagnostic Response ← `TPMS`** | `01 7E 00 00 00 00 00 00` |
| `0x661` | I-Bus | 8 | Event | `CIM` | Gateway | Auxiliary gateway network management frame | `00 00 00 00 00 00 00 00` |
| **`0x670`** | I-Bus | 8 | Event | `ICM2` | `BCM` | **Master Clock & Date Write Command:** `b0[7:5]=1` (`0x20`), `b2`=Yr-2000, `b3[7:4]`=Mo, `b4[7:3]`=Day, `b5[7:3]`=Hr, `b6[7:2]`=Min, `b7[7:2]`=Sec, `b7[1]`=Invalid | `20 00 1A C0 30 70 78 00` |
| **`0x680`** | I-Bus | 8 | Periodic / Sync | `BCM` | `ICM2` | **Extended Calendar & Power Mode Sync:** `b0[7:5]` mode, `b2` Yr, `b3[7:4]` Mo, `b4[7:3]` Day, `b5[7:3]` Hr, `b6` Min, `b7[7:2]` Sec | `C1 08 1A C0 30 70 1E 04` |
| **`0x690`** | I-Bus | 8 | Periodic / Wake | `CIM` / `BCM` | `ICM2`, `ACC` | **ASCII VIN (Part 1 — Characters 2–9):** placeholder `"S3FH49Y0"` (`YS3FH49Y061000000`) | `53 33 46 48 34 39 59 30` |
| `0x6B0` | Dual | 2–8 | Event | `CIM` | Gateway | Gateway network status frame | `00 00` |
| **`0x700`** | I-Bus | 8 | Periodic / Wake | `CIM` / `BCM` | `ICM2`, `ACC` | **ASCII VIN (Part 2 — Characters 10–17):** placeholder `"61000000"` (`YS3FH49Y061000000`) | `36 31 30 30 30 30 30 30` |
| `0x705` | I-Bus | 8 | Event | Body / `CIM` | `SPA` | Configuration / trailer hitch detection status for `SPA` | `00 00 00 00 00 00 00 00` |
| `0x710` | Dual | 8 | Event | `CIM` | Gateway | Gateway calibration / engineering frame | `00 00 00 00 00 00 00 00` |
| **`0x740`** | **P + I** | 6 | `3000 ms` + Event | `ICM2` | `T8`, `BCM`, `MIU`, `ACC` | **Dual-Bus Infotainment & Menu Status Broadcast** (transmitted identically on P-Bus & I-Bus) | `00 00 00 00 00 00` |
| `0x741` | **P + I** | 8 | Event | `T8` / `CIM` | `ICM2` | Extended 8-byte data transport frame | `00 00 00 00 00 00 00 00` |
| `0x742` | **P + I** | 8 | Event / Cal | `BCM` | `ICM2` / Tester | Extended 8-byte engineering & data transport frame ← `BCM` | `00 00 00 00 00 00 00 00` |
| `0x743` | I-Bus | 8 | Event / Cal | `DDM` | Tester | Extended engineering & calibration status ← `DDM` | `00 00 00 00 00 00 00 00` |
| `0x744` | I-Bus | 8 | Event / Cal | `DSM` | Tester | Extended engineering & calibration status ← `DSM` | `00 00 00 00 00 00 00 00` |
| `0x745` | **P + I** | 8 | Event / Cal | `CIM` (P) / `ACC` (I) | `ICM2` / Tester | Extended engineering & climate calibration status (`CIM` P-Bus `0x0D01E4`; `ACC` I-Bus) | `00 00 00 00 00 00 00 00` |
| `0x746` | I-Bus | 8 | Event / Cal | `MIU` | Tester | Extended cluster engineering & calibration status ← `MIU` | `00 00 00 00 00 00 00 00` |
| `0x748` | I-Bus | 8 | Event / Cal | `PDM` | Tester | Extended engineering & calibration status ← `PDM` | `00 00 00 00 00 00 00 00` |
| `0x749` | I-Bus | 8 | Event / Cal | `REC` | Tester | Extended engineering & calibration status ← `REC` | `00 00 00 00 00 00 00 00` |
| `0x74A` | I-Bus | 8 | Event / Cal | `RLDM` | Tester | Extended engineering & calibration status ← `RLDM` | `00 00 00 00 00 00 00 00` |
| `0x74B` | I-Bus | 8 | Event / Cal | `RRDM` | Tester | Extended engineering & calibration status ← `RRDM` | `00 00 00 00 00 00 00 00` |
| `0x74D` | I-Bus | 8 | Event / Cal | `SRM` | Tester | Extended engineering & calibration status ← `SRM` | `00 00 00 00 00 00 00 00` |
| `0x74E` | I-Bus | 8 | Event / Cal | Body / Aux | `ICM2` | Extended module data transport frame (`ICM2` I-Bus `RX[01]`) | `00 00 00 00 00 00 00 00` |
| `0x74F` | I-Bus | 8 | Event / Cal | `UEC` | Tester | Extended engineering & calibration status ← `UEC` | `00 00 00 00 00 00 00 00` |
| `0x75B` | I-Bus | 8 | Event / Cal | `SPA` | `ICM2` / Tester | Extended parking assistance status & calibration ← `SPA` | `00 00 00 00 00 00 00 00` |
| `0x770` | I-Bus | 2 | On Cal | Tester | `CIM` | Factory column / steering angle production calibration command | `00 00` |
| `0x781` | I-Bus | 8 | On Cal | `UEC` | Tester | Factory underhood production-line calibration response | `00 00 00 00 00 00 00 00` |
| **`0x7DF`** | P-Bus | 8 | On OBD-II Req | Tester | `T8 ECM`, `TCM` | **Functional OBD-II Broadcast Request** (`ISO 15031-5` / `SAE J1979` Modes `01`–`0A`) | `02 01 0C 00 00 00 00 00` |
| **`0x7E0`** | P-Bus | 8 | On Diag | Tester | `T8 ECM` | **Physical ISO-TP / GMLAN / OBD-II Request → `Trionic 8`** (`0x10`, `0x1A`, `0x3E`, `0xA9`, `0xAE` Starter `R8`/fans; replies `0x7E8` / `0x5E8`) | `01 3E 00 00 00 00 00 00` |
| **`0x7E1`** | P-Bus | 8 | On Diag | Tester | `TCM` | **Physical ISO-TP / GMLAN / OBD-II Request → `TCM`** (replies `0x7E9` / `0x5E9`) | `01 3E 00 00 00 00 00 00` |
| **`0x7E8`** | P-Bus | 8 | On `0x7E0`/`0x7DF` | `T8 ECM` | Tester | **Physical ISO-TP / GMLAN / OBD-II USDT Response ← `Trionic 8`** | `04 41 0C 0D 48 00 00 00` |
| **`0x7E9`** | P-Bus | 8 | On `0x7E1`/`0x7DF` | `TCM` | Tester | **Physical ISO-TP / GMLAN / OBD-II USDT Response ← `TCM`** | `01 7E 00 00 00 00 00 00` |

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 5. How to Do This Yourself: Clean-Room Analysis & Cross-Module Memory Map Guide

If you want to verify these tables on your own bench modules, map additional software revisions, or build custom replacements for the Saab 9-3 (`9440`), follow this clean-room workflow.

### 5.1 Legal Ground Rules for Clean-Room Interoperability Research
- **Work Only on Hardware You Own:** Perform bus captures and bench readouts strictly on physical control modules or vehicles you own.
- **Document Facts & Interfaces, Not Proprietary Code:** Publish wire-protocol specifications, bitfields, timing rules, physical pinouts, and structural memory addresses (`CAN` descriptor tables, `RAM` buffers, `CPID` tables, `SFR` registers) rather than distributing manufacturer software images, calibration archives, or copyrighted source/object code.
- **Exclude Anti-Theft & Access Controls:** Never document or publish anti-theft, key-authentication, or access-control mechanisms.

### 5.2 Step 1 — Bench & Live Bus Capture Setup
1. **Hardware Interfaces:**
   - **I-Bus (`33.333 kbps` SWCAN):** Pair a 3.3 V CAN 2.0B controller (`33,333 bps`, e.g. `80 MHz / 120 / (1 + 15 + 4)`) or J2534/USB-CAN adapter with a `TH8056` / `NCV7356` / `TLE6255G` SWCAN transceiver, a **`9.1 kΩ`** bench bus load resistor to `GND`, and `+12 V` `HVWU` (`0x100`) wake-up support.
   - **P-Bus (`500 kbps` HS-CAN):** Use a standard differential CAN transceiver (`SN65HVD230` / `TJA1050`) with a **`120 Ω`** termination resistor on a standalone bench harness (or `60 Ω` when `CIM` + `T8` are both present).
   - **SID-HPD (`115.2 kbps` UART):** Tap the differential pair (`ICM2` `Pins 7–8`) through a CAN physical-layer transceiver into a `115,200 bps 8N1` UART RX/TX analyzer (`Pin 9` = `+5V` wake).
2. **Software & Differential Capture Workflow:**
   - Log frames separately per bus (`P-Bus` vs. `I-Bus` — never merge IDs without channel tags!) using `SavvyCAN`, `python-can`, or a custom serial logger.
   - Establish a **baseline idle log** with ignition ON (`0x060 == 00 60 8A`), then actuate **one single physical control at a time** (e.g., left blinker, high beam, driver window up, `ESP OFF` button) while recording delta bits.
   - Probe diagnostic endpoints (`0x241`–`0x25F`, `0x7E0`, `0x7E1`) with read-only GMLAN requests (`0x1A` `ReadDID`, `0xA9` `ReadDTC` with `$A9 81 12` on `0x7E0`/`0x257` and `$A9 81 10` elsewhere, `0xAA` `ReadDPID`) and `0x3E` (`TesterPresent`).

### 5.3 Step 2 — Bench Inspection of Your Own Module's Architecture
When analyzing a physical spare module on the bench via its MCU debug interface (such as Freescale `BDM`, Renesas `E8a`/UART, NEC `78K0`/`V850` debug port, or `SH7055` `AUD`/`JTAG`) to locate CAN descriptor tables and verify bitmasks, load your own bench readout into **Ghidra** using the exact CPU core and endianness for each module:

| Target Module(s) | MCU Family | Word Size & Endianness | Ghidra Processor / Notes |
| :--- | :--- | :---: | :--- |
| **`ECM` (`T8`)** | Dual Motorola `MC68332` | 32-bit **Big-Endian** | `68000` (`MC68332` CPU32), `1 MB` external flash + `256 KB` MCP |
| **`TCM`** | Renesas `SH7055` (`SH-2`) | 32-bit **Big-Endian** | `SuperH` (`SH-2`), base `0x010000`, RAM `0xFFFF6000`–`0xFFFFDFFF` |
| **`CIM`** | Renesas `M16C/6N4` | 16-bit **Little-Endian** | `M16C`, flash window `0xC0000`–`0xFFFFF` |
| **`ICM2`** | NEC `V850/SF1` | 32-bit **Little-Endian** | `V850`, internal flash `0x000000`–`0x03FFFF`, external `0x00100000`+ |
| **`MIU`, `ACC`, `BCM`, `DSM`** | Freescale `MC9S12` (`HCS-12`) | 16-bit **Big-Endian** | `HCS12`, linear offset `(PPAGE << 16) + cpu_addr` |
| **`DDM`, `PDM`, `RLDM`, `RRDM`** | Motorola `MC68HC908AZ60A` | 8-bit **Big-Endian** | `6808` / `HC08`, integrated `MSCAN08` |
| **`UEC`, `REC`, `SRM`** | NEC `78K0` (`uPD78F08xx`) | 8-bit **Little-Endian** | `78K0`, unbanked `64 KB` address space (`0x0000`–`0xFFFF`) |

### 5.4 Step 3 — Identifying CAN Descriptor Tables & Encoding Formulas
Instead of hunting blindly through machine code, search your module's flash image for the exact bit-packed CAN ID encoding used by its CAN peripheral driver:

| MCU / Driver Family | Modules | How 11-Bit Standard CAN IDs Are Stored in Tables | Example (`0x108` / `0x626`) |
| :--- | :--- | :--- | :--- |
| **`MC9S12` MSCAN (`sh5BE`)** | `MIU`, `ACC`, `BCM` | 16-bit Big-Endian: `stored_u16 = can_id << 5` (`can_id = stored_u16 >> 5`) | `0x108 << 5 = 0x2100`, `0x626 << 5 = 0xC4C0` |
| **`MC68HC908` `MSCAN08`** | `DDM`, `PDM` | Split `HI[]` & `LO[]` arrays: `can_id = (HI[i] << 3) \| (LO[i] >> 5)` | `0x320` → `HI = 0x64`, `LO = 0x00` |
| **NEC `78K0` Split Arrays** | `UEC`, `REC` | Split `hi[]` & `lo[]` arrays: `can_id = ((hi << 8) \| lo) >> 5` | `0x370 << 5 = 0x6E00` (`hi=0x6E`, `lo=0x00`) |
| **Renesas `M16C` (`Vector`)** | `CIM` | Little-Endian 2-byte mailbox words: `can_id = ((b[1] & 0x1F) << 6) \| (b[0] & 0x3F)` | `0x245` → `05 09`, `0x241` → `01 09` |
| **NEC `V850/SF1` `FCAN`** | `ICM2` | 32-bit Little-Endian word: `can_id = (word32 >> 18) & 0x7FF` | `0x460` → `word32` upper half `0x1180` |
| **`MC68332` & `SH7055`** | `ECM`, `TCM` | Direct Big-Endian `u16` (`T8`) or `u32` (`TCM`) standard 11-bit CAN ID | `0x0110`, `0x00000150` |

**Quick Search Technique:** Search the memory dump for known sequential diagnostic/VNMF IDs encoded with the module's formula (e.g., `0x57x`, `0x62x`, `0x64x`, `0x24x`, `0x101`, `0x060`). Once you find the TX and RX ID arrays, the parallel arrays immediately adjacent in memory give you the **DLCs**, **periods/timeouts**, **RAM frame buffers**, and **unpack/pack callback function pointers**!

### 5.5 Step 4 — Master Cross-Module Memory Address Reference (All 11 ECUs)

Consolidated reference of verified, non-security memory addresses across all 11 documented Saab 9-3 (`9440`) controllers:

| Module (`SW Rev`) | MCU | Code / Flash Range | CAN TX Table | CAN RX Table | Key Diagnostic, CPID & RAM Buffer Addresses |
| :--- | :--- | :---: | :---: | :---: | :--- |
| **`ECM` (`55569581`)** | Dual `MC68332` | `1 MB` Ext + `256 KB` MCP | `0x15284` | `0x15354` | Unpacked RX RAM `0x00102300`–`0x00102334`; `0x740` RAM `0x001062E0`; RX handlers `0x0328C0`–`0x035088` |
| **`TCM` (`55560822 AA`)** | `SH7055` | `0x010000`–`0x04FFFF` | `0x04DC04` | `0x04DD30` | TX packers `0x011E96`–`0x012463`; RX struct `0xFFFF8732`; Diag table `0x04DE48`; Sentronic mutex `0x04A56E` |
| **`CIM` (`12842079 AA`)** | `M16C/6N4` | `0x0D0000`–`0x0FBDFF` | P `0x0D01E4` & I `0x0D059D` | P `0x0D02A3` & I `0x0D078B` | TX RAM `0x07F9`–`0x084C`; CAN callbacks `0x0D1F1D`; SAS `0x130` packer `0x0D53B2`–`0x0D54A0` |
| **`ICM2` (`12782531 AA`)** | `V850/SF1` | `0x004EF0`–`0x03F64F` & `0x110000`–`0x1B80C3` | `0x116944` *(FCAN)* | `0x116944` *(FCAN)* | `FCAN` base `0xFF3FF800`; `SID-HPD` `UART1` `0xFFFFF210` & stack `0x38000`–`0x3B900`; Font LUTs `0x148706`/`0x148F06` |
| **`BCM` (`12779988 AA`)** | `MC9S12` | `0x0E0000`–`0x0FDEFF` | `0x0FA120` | `0x0FA246` | TX DLCs `0x0FA13E`; Handler ptrs `0x0FA16C`; RX DLCs `0x0FA284` |
| **`MIU` (`12763132 AA`)** | `MC9S12DG128` | `0x004000`–`0x005F62` & `PPAGE 0x38`–`0x3F` | `0x004BCA` | `0x004C79` | TX DLCs `0x4BD8`; RX DLCs `0x4CB1`; Stepper sine LUT `0x5040`; LCD font `0x5140`; `MSCAN0` `0x3B9756`; Diag `0x3C8000` |
| **`UEC` (`12783250 BE`)** | `NEC 78K0` | `0x2900`–`0xEC5F` | `0xD6D0` (`hi`) / `0xD6D8` (`lo`) | `0xD753` (`hi`) / `0xD763` (`lo`) | Power gate `0xA8A0` (`0xFB3C`); `0xAE` drivers `0xADEC`–`0xAF09`; Output mux `0xAF33`; Shadows `0xFEC2`–`0xFEC4`; PWM SFRs `0xFFC3`–`0xFFC6` |
| **`REC` (`12772126 AE`)** | `NEC 78K0` | `0x2900`–`0xEC5F` | `0xBFBF`–`0xC0B0` | `0xBFBF`–`0xC0B0` | TX dispatcher `0x70A4`; TX RAM `0xFBE1`–`0xFBF8`; RX RAM `0xFBF9`–`0xFC3E`; `0xAE` CPIDs `0x5615` (`0xFCD0`–`0xFCE5`); Shadows `0xFEBB`–`0xFEC5` |
| **`ACC` (`12758248 CA`)** | `MC9S12DG128` | `PPAGE 0x00`–`0x07` | `0x7940D` | `0x79486` | TX/RX RAM `0x2379`–`0x2410`; Service table `0x1BC4A`; `0xAE` dispatcher `0x38051`; 63-entry CPID table `0x3BDE0`; Bounds `0x3BEDB` |
| **`DDM` (`12772005 BA`)** | `MC68HC908AZ60A` | `0x0E00`–`0xE54A` | `0x32FF` | `0x337C`–`0x3445` | `0x320` TX RAM `$00C6`–`$00CB`; Virtual switch latches `$039D`–`$03A8`; `0xAE` table `0x31E5` (`0x87BF`–`0x8C6A`); `0x3E` check `0x8104` |
| **`PDM` (`12772004 BA`)** | `MC68HC908AZ60A` | `0x0E00`–`0xDC05` | `0x32FF` | `0x3376` | `0x320` RX callback `0x99EF` (`$00A5`–`$00AA`); Switch latches `$0393`–`$0395`; `0xAE` table `0x31E5` (`0x81BE`–`0x8446`); `0x3E` check `0x8104` |

### 5.6 Step 5 — Verifying Signals & Writing Clean-Room C99 Implementations
1. **Bench-Test Before In-Car Use:** Verify every CAN ID, scaling formula, and timeout on a powered bench setup (`12V` PSU + `1A` fuse + `9.1 kΩ` SWCAN load + `120 Ω` P-Bus termination).
2. **Validate GMLAN `0xAE` Safely:** Always pair `DeviceControl` (`0xAE`) tests with periodic `0x3E` (`TesterPresent`, `< 2000 ms`) and an immediate `CPID 0x00` (`ReturnControlToECU`) release on button-up or deadman timeout.
3. **Verify the 8-Second Sleep Rule:** Log the bus for `15 seconds` after setting `0x060` to `00 00 8A` and confirm your custom hardware drops to **zero transmitted frames** so the vehicle's transceivers sleep cleanly.
4. **Publish Clean-Room Specs:** Express your findings as portable C99 structs/functions, bitfield tables, and protocol timing diagrams—keeping OEM software artifacts strictly local and private.

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 6. Vetronix Tech 2 (`MC68332` `CPU32`) & CANdi Bridge Architecture

### 6.1 Tech 2 Mainboard & 32 MB `SAAB 148.000` PCMCIA Linear Flash Architecture
- **Host Processor:** Motorola **`MC68332`** (`CPU32` 32-bit Big-Endian core, 24-bit external address bus) driving a `240 × 320` 1-bpp `SED1335` monochrome LCD, keypad matrix, `16550` RS-232 VCI UART, and DLC pin crosspoint switch.
- **32 MB Banked PCMCIA Card (`33,554,432 B`):** Starts with magic `"T2  "` at `0x00000000` followed at `0x00000018` by `75` fixed-stride `38-byte` (`0x26`) file directory records (`char name[14]`, `uint16_t bank_1mb`, `uint32_t virt_addr`, `uint32_t size_bytes`, `uint16_t crc16`).
- **Hardware 1 MB Window Translation:** The `32` logical `1 MB` flash banks (`0..31`) map dynamically into the CPU32 window `0x00200000`–`0x002FFFFF`. Far pointers encode the bank index in bits `31..24` (`0xBB2XXXXX`):
  `phys_offset = ((virt_ptr >> 24) * 0x100000) + ((virt_ptr & 0x00FFFFFF) - 0x00200000)`
- **Major Clean-Room Partition Roles (`SAAB 148.000`):**
  - `opsys.dwn` / `api.dwn`: Embedded RTOS kernel permanently mapped unbanked at `0x001C0000`–`0x001F7FE7` for cross-bank `BSR.L`/`JSR` syscalls.
  - `candiapp.blk`: Downloadable 68k firmware payload sent over RS-232 into the external `CANdi` interface on boot.
  - `t3apps.dwn` + `scenconv.dwn` + `scens.dwn`: Saab `9440`/`9600` GMLAN & KWP2000 diagnostic engine, `ecu_channel_t[]` bus/CAN-ID routing descriptors, and bitfield/linear PID extractors (`ddepid.ext`, `devschp.ext`, `dtc95.ext`).
  - `sps.dwn`: Service Programming System (`interpreter_type = 3` Type-C GMLAN bytecode VM).
  - `saabeoln.ext` (`"thalis"`): Relational 9-table End-of-Line `$1A` → bitmask → `$3B` variant coding database (`292` verified NG9-3 configuration bitfields).

### 6.2 CANdi RS-232-to-CAN / SW-CAN Bridge Internals
Because the original Tech 2 VCI predated GMLAN CAN, GM introduced the inline **CANdi (Controller Area Network diagnostic interface)** module between the Tech 2 RS-232 port and the 16-pin OBD-II DLC:
- **CANdi Hardware:** Motorola **`MC68331`** (`CPU32` co-processor, `64 KB` downloadable application RAM/ROM window @ `0x00010000`, entry `0x00010040`, `256 KB` packet SRAM @ `0x00100000`) coupled to **three standalone Philips `SJA1000` (`Pelican` mode) CAN controllers**:
  1. **HS-CAN (`500 kbps` P-Bus):** OBD-II `Pin 6` (`CAN-H`) / `Pin 14` (`CAN-L`).
  2. **SW-CAN (`33.333 kbps` / `83.333 kbps` I-Bus):** OBD-II `Pin 1` through a mode-controlled SWCAN transceiver capable of `10–12.5 V` `0x100` High-Voltage Wake-Up (`HVWU`).
  3. **MS-CAN (`95.2 / 125 kbps`):** Auxiliary GM mid-speed chassis bus (unused on `9440`).
- **Host-to-CANdi RS-232 Bottleneck:** All ISO-TP Consecutive Frames (`CF`) traverse the serialized Tech 2 ↔ CANdi UART packet link, establishing the physical **`1.5 ms` (P-Bus) / `5.0 ms` (I-Bus)** minimum inter-`CF` floor expected by OEM bootloaders.

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 7. Two-Tier GMLAN Security Architecture & Exact Bus Timing

### 7.1 Clean-Room Two-Tier Security Model (`TIS` SAS + Wire-Level Service `$27`)
Saab `9440` separates diagnostic authorization into two strictly independent layers:
1. **Tier 1 — Host Tool Security Access (`TIS2000` / `GlobalTIS` SAS Lifecycle):**
   - Protected vehicle-level workflows (immobilizer/module marriage, key learning, VIN/configuration programming, and SPS flashing) require the diagnostic tester to hold an authorized **Security Access (`SAS`)** grant issued by `TIS2000` or `GlobalTIS` for the target vehicle's VIN before unlocking restricted diagnostic menus.
2. **Tier 2 — ECU Wire-Level Challenge-Response (`GMLAN Service $27`):**
   - On the CAN wire, the tester requests a challenge seed and returns a computed key using standard ISO-TP frames:
     - **Step 1 (`RequestSeed`):** Tester sends `02 27 <level_odd>` (typically `0x01`, or `0xFB`/`0xFD` for domain-specific levels). The ECU replies `04 67 <level_odd> <SeedHi> <SeedLo>` (a seed of `00 00` indicates security is already unlocked in the active session).
     - **Step 2 (`SendKey`):** Tester computes the 16-bit response via the module's designated GM algorithm ID and sends `04 27 <level_even> <KeyHi> <KeyLo>` (`level_even = level_odd + 1`). Positive unlock returns `02 67 <level_even>`.
   - **Standard `$27` Negative Response Codes (`0x7F 27 <NRC>`):**
     - **`0x35`** (`invalidKey`): Key mismatch; increments module retry fault counter.
     - **`0x36`** (`exceededNumberOfAttempts`): Maximum failed attempts reached; locks out `$27` and starts security penalty delay.
     - **`0x37`** (`requiredTimeDelayNotExpired`): Lockout penalty timer (~`10 s`) still active after power-up or prior failed key; tester must maintain session power and retry `$27 01` only after timer expiry (SPS scripts loop `5×` with `2 s` delays).

| Opaque GM `$27` Algo ID | SPS `utility_sec_byte` | Saab 9-3 (`9440`) Modules Using This Algorithm Family |
| :---: | :---: | :--- |
| **`0x032F`** | `0x2F` | `TCM` (`SH7055` `55560822 AA` — `$AE 08 33` adaptation reset & SPS flash) |
| **`0x0339`** | `0x39` | `ECM` (`Trionic 8` `55569581` / `55560558`), `DDM`, `PDM`, `RLDM`, `RRDM` |
| **`0x0361`** | `0x61` | `BCM` (`12779988 AA` / `12779987 AA` / `12779986 AA` / `12773077 AA`) |
| **`0x0365`** | `0x65` | `CIM` (`M16C/6N4` `12842079 AA`) |
| **`0x0374`** | `0x74` | `MIU` (`12763132 AA` / `12759341 AA`), `DSM` (`12765984 CA`) |
| **`0xFF00`** | `0x00` / `0x01` | `ACC` (`12758248 CA`), `UEC` (`12783250 BE`), `REC` (`12772126 AE`), `SPA`, `SRM`, `DSM` (`12802128 AA`) |

*(Per clean-room IP policy, proprietary seed-to-key cipher mathematics, constants, and SAS authorization token internals are intentionally omitted.)*

### 7.2 Exact GMLAN / ISO-TP Timing Parameters & `TH8056` SWCAN Mode Table

| Timing Parameter | P-Bus (`500 kbps` HS-CAN) | I-Bus (`33.333 kbps` SW-CAN) | Protocol Role |
| :--- | :---: | :---: | :--- |
| **`P3_client` Turnaround Gap** | **`12 ms`** | **`20 ms`** | Mandatory minimum idle gap between an ECU response and the next tester request |
| **`P2` Response Window** | **`250 ms`** | **`350 ms`** | Initial single/first-frame reply timeout (`P2*` `0x7F <SID> 0x78` `responsePending` extends by **`+5,000 ms`** per heartbeat up to `15,000–85,000 ms` flash erase cap) |
| **Tester FlowControl (`0x30`)** | `BS = 0`, **`STmin = 2 ms`** | `BS = 0`, **`STmin = 5 ms`** | FlowControl advertised by tester during multi-frame `$1A` / `$23` reads |
| **Inter-`CF` Transmit Floor** | **`1.5 ms`** (`1,500 µs`) | **`5.0 ms`** (`5,000 µs`) | Minimum spacing between tester `0x2x` Consecutive Frames (`max(ECU_STmin, floor)`) so `M16C` / `HCS12` / `78K0` RX FIFOs never overrun |
| **`HVWU` (`0x100`) & `$A5 03` Settle** | `150 ms` (`$A5 03` boot jump) | **`150 ms`** (`0x100` wake & `$A5 03`) | Mandatory settle delay after `10–12.5 V` `HVWU` pulse or functional `0x101 [FE 02 A5 03]` boot handoff |
| **`TesterPresent` (`0x3E`)** | `< 2,000 ms` (`1,500–1,800 ms`) | `< 2,000 ms` (`1,500–1,800 ms`) | Maintains `$10`/`$28`/`$AE` diagnostic & bus-silence state (`0x101 [FE 01 3E]`) |

| `TH8056` / `NCV7356` `MODE1` | `MODE0` | Operating Mode | Bus Voltage / Rate | Usage on Saab 9-3 (`9440`) I-Bus |
| :---: | :---: | :--- | :---: | :--- |
| `0` | `0` | **Sleep** | Passive (`~30–60 µA`) | Zero TX; internal `> 6.6–7.9 V` high-voltage wake detector active |
| `1` | `0` | **High-Voltage Wake-Up (`HVWU`)** | **`10.0–12.5 V`** dominant | Transmit empty `0x100` (`DLC = 0`), wait **`150 ms`**, then switch to `(1, 1)` |
| `0` | `1` | **High-Speed Programming** | `5 V`, **`83.333 kbps`** | Slew-rate wave-shaping bypassed (only if explicitly negotiated via `$A5 02`; most `9440` SWCAN SPS scripts stay at `33.333 kbps`) |
| `1` | `1` | **Normal Operation** | `5 V`, **`33.333 kbps`** | Standard runtime & diagnostic SWCAN communication |

### 7.3 `$A9 81` UUDT DTC Stream, `.gbf` / `00_MOD*` SPS Containers & Why UDS `$22` Returns `NRC 0x11`
- **Why ISO 14229 UDS `$22` Fails with `NRC 0x11` (`serviceNotSupported`):** Every controller on the `2003–2011` Saab 9-3 (`9440`) implements **GMW3110 GMLAN** (1-byte DID `$1A` `ReadDataByIdentifier`, `$3B` `WriteDataByIdentifier`, `$A9` `ReadDiagnosticInformation`, `$AA` `ReadDataByPacketIdentifier`, `$AE` `DeviceControl`, `$A5` `ProgrammingMode`), **not** ISO 14229 UDS (`$22`, `$2E`, `$19`, `$2F`). Sending `03 22 F1 90` returns `03 7F 22 11`; VIN is read via **`02 1A 90`**.
- **UUDT `$A9 81` Unacknowledged DTC Stream:** Sending `03 A9 81 <status_mask>` (`0x12` on `ECM`/`ACM`, `0x10` or `0x1A` on body/chassis nodes) triggers back-to-back raw 8-byte UUDT frames on **`rx_id - 0x100`** (`0x541..0x55F` or `0x5E8`/`0x5E9`, no ISO-TP PCI byte): `[0x81, DTC_Hi, DTC_Lo, FailureType_or_Status, ...]` ending with the mandatory zero-sentinel terminator **`[0x81, 0x00, 0x00, 0x00, 0x7E, ...]`**.
- **SPS `00_MOD*` Utility & `.gbf` Container Architecture:**
  - **`00_MOD*` (`GM_UTILITY`):** `24-byte` header (`interpreter_type = 0x0003`, `addr_mode`, `max_msg_bytes` → `chunk_size = max_msg_bytes - 2 - addr_bytes`) followed by `16-byte` Type-C steps (`0x01` setup `diag_addr`/`0xF1`, `0x27` post-`$A5` security unlock, `0xF1` base, `0xF2` download size, `0xF3` GBF header bytes, `0x34` `RequestDownload`, `0xB0` stream `.gbf` via `$36 00`/`$36 80`, `0x3B` write `$98` tester serial & `$99` BCD programming date, and optional post-flash `0xAE` module reset: **`$AE 16`** on `Trionic 8 ECM`, **`$AE F0`** on `UEC` & `REC`).
  - **`.gbf` (`GM Binary File`):** Big-Endian header `[2B csum][2B mod_id][0x21][4B part_num][2B alpha][1B num_regions]` followed by `num_regions × [4B target_addr, 4B payload_size]` (`20 B` for 1-region files, `28 B` for 2-region files, `84 B` for 9-region banked `ACC`).

### 7.4 Supplemental Signal Decode Clarifications (`0x070`, `0x210`/`0x310`, `0x301`, `0x530`, `0x535`)
- **`0x070` (`ACM` → I-Bus, `DLC = 4`):** Byte 0 bit 5 (`0x20`) = **Front Passenger Seat Occupied** (gates `ACC` `12758248 CA` automatic passenger heated seat @ `r00:0x00B8EF`).
- **`0x310` ↔ `0x210` (`ICM2` ↔ `CIM`/`ESP`):** `0x310` `b1[0]` (`0x01`) momentary `>= 250 ms` `ESP` toggle pulse is confirmed by `0x210` `b0[5]` (`0x20` `ESP OFF` latched) and `b0[6]` (`0x40` `ESP` fault); `0x310` `b4[6]` (`0x40`) = `0` enables `ACC` OEM Automatic Heated Seats (`1` = Manual/OFF).
- **`0x301` (`Trionic 8` → P-Bus, `DLC = 8`):** `Byte 1` encodes calibrated piecewise manifold boost/vacuum gauge pressure (`0..48` = `-2.9..0.0 PSI`, `48..199` = `0.0..+14.5 PSI`, `199..255` = `+14.5..+20.3 PSI`).
- **`0x530` (`TPMM` → I-Bus, `DLC = 8`):** `b0` warning/load status + `b1..b4` 4-corner tire pressures (`4 kPa/LSB`).
- **`0x535` (`CIM`/`MIU` Fuel Integration, `DLC = 8`):** `d[1..2]` 16-bit Big-Endian cumulative fuel consumption counter (**`2.6 mL / tick`** roll-over accumulator) + `d[3]` tank level (`%`).

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 8. Platform-Agnostic C99 Reference Header

See [`include/open_lan93ng.h`](include/open_lan93ng.h) for shared GMLAN timing constants, `TH8056` transceiver modes, UUDT `$A9 81` parsers, and `.gbf` container header structures.

```c
#include <stdbool.h>
#include <stdint.h>

#define GMLAN_PBUS_BITRATE_BPS      500000u
#define GMLAN_IBUS_BITRATE_BPS      33333u
#define GMLAN_P3_CLIENT_PBUS_MS     12u
#define GMLAN_P3_CLIENT_IBUS_MS     20u
#define GMLAN_P2_TIMEOUT_PBUS_MS    250u
#define GMLAN_P2_TIMEOUT_IBUS_MS    350u
#define GMLAN_CF_FLOOR_PBUS_US      1500u
#define GMLAN_CF_FLOOR_IBUS_US      5000u
#define GMLAN_HVWU_SETTLE_MS        150u

static inline bool gmlan_is_uudt_dtc_terminator(const uint8_t d[8], uint8_t dlc) {
    return (dlc >= 4u) && (d[0] == 0x81u) && (d[1] == 0x00u) && (d[2] == 0x00u) && (d[3] == 0x00u);
}
```

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 9. Master Saab 9-3 (9440) Open-Source Ecosystem (All 27 Repositories)

This specification is part of the **openLAN93ng** clean-room vehicle network documentation suite (27 public repositories):

| Repository | Target Module / Specification | Bus(es) | Focus |
| :--- | :--- | :---: | :--- |
| **[`openLAN93ng`](https://github.com/jbsanderson92/openLAN93ng)** | Master Vehicle Network & Diagnostic Guide | P + I + O + HPD | *(This repository)* Topology, Tech 2 / CANdi architecture, GMLAN timing, `$27` flow & full CAN signal matrix |
| **[`openICM2`](https://github.com/jbsanderson92/openICM2)** | Infotainment Control Module 2 (`12782531 AA`) | P + I + O + HPD | Dual-bus gateway, `0x310` customization, `0x535` fuel & Virtual O-Bus coexistence |
| **[`openSID`](https://github.com/jbsanderson92/openSID)** | Saab Information Display (`SID` / `SID-HPD`) | I-Bus + HPD | Pre-MOST `0x241` I-Bus SID & `115.2 kbps` differential UART `SID-HPD` display protocol |
| **[`openCIM`](https://github.com/jbsanderson92/openCIM)** | Column Integration Module (`12842079 AA`) | P + I | P/I gateway, `M16C` 3-bank CRC, `93LC66A` NVM architecture, SAS `0x130` & stalks |
| **[`openECU`](https://github.com/jbsanderson92/openECU)** | Trionic 8 Engine Control Module (`55569581`) | P-Bus | Dual-`MC68332` T8 telemetry, `0x301` boost, `$23` SRAM / Mode `$01` polling & `$AE` CPIDs |
| **[`openTCM`](https://github.com/jbsanderson92/openTCM)** | Aisin `AW55-50SN` / `AF40` TCM (`55560822 AA`) | P-Bus | `SH7055` 512 KB map, `0x070000` shift/TCC calibration spec, `0x020B60` checksum & Module-03 flash |
| **[`openTCS`](https://github.com/jbsanderson92/openTCS)** | ABS / TCS / ESP Stability Module (`0x243`) | P-Bus | `0x280` wheel speeds, `0x380`/`0x091` brake/ESP telemetry & `0x210`/`0x310` ESP-OFF handshake |
| **[`openEHPS`](https://github.com/jbsanderson92/openEHPS)** | Electro-Hydraulic Power Steering (`0x244`) | P-Bus | Vehicle-speed & steering-angle pump current/RPM regulation & 15 `$1A` DIDs |
| **[`openAHL`](https://github.com/jbsanderson92/openAHL)** | Automatic Headlamp Leveling / AFL (`0x249`) | P-Bus | Bi-Xenon axle height & steering swivel telemetry, `CPID 0x01` (`0x0102` release) & `$3B` coding |
| **[`openRDCM`](https://github.com/jbsanderson92/openRDCM)** | Haldex XWD Rear Diff & `SCM` (`0x24F` / `0x7E3`) | P-Bus | XWD clutch / eLSD hydraulic pressure telemetry, 17+17 `$1A` DIDs & `$3B` coding |
| **[`openBCM`](https://github.com/jbsanderson92/openBCM)** | Body Control Module (`12779988 AA`) | I + P | Exterior lamps `0x300`, blink master `0x211`, RTC `0x520`, active-low `0xFF` `$AE` release & 20 `$3B` |
| **[`openMIU`](https://github.com/jbsanderson92/openMIU)** | Main Instrument Unit (`12763132 AA`) | I-Bus | Cluster gauges, odometer `0x450`, `0x535` `2.6 mL/tick` fuel integration, 8 `$AE` & 67 `$3B` |
| **[`openUEC`](https://github.com/jbsanderson92/openEUC)** | Underhood Electrical Center (`12783250 BE`) | I-Bus | Front lamps `0x370`, 4-stage `78K0` output pipeline, 20 `$AE` (`$AE F0` reset) & 13 `$3B` |
| **[`openREC`](https://github.com/jbsanderson92/openREC)** | Rear Electrical Center (`12772126 AE`) | I-Bus | Rear lamps/brake `0x380`, `PROFET` PWM banks, 22 `$AE` (`$AE F0` reset) & 4 `$3B` |
| **[`openACC`](https://github.com/jbsanderson92/openACC)** | Automatic Climate Control (`12758248 CA`) | I-Bus | `0x310` `DLC=7` getters, auto heated-seat engine (`0x070` SRS), `0x400`/`0x545` & 63-entry `$AE` table |
| **[`openDDM`](https://github.com/jbsanderson92/openDDM)** | Driver Door Module (`12772005 BA`) | I-Bus | Master window/mirror/lock arbitration `0x320`, 30 `$1A` DIDs, 15 `$AE` CPIDs & SPS map |
| **[`openPDM`](https://github.com/jbsanderson92/openPDM)** | Passenger Door Module (`12772004 BA`) | I-Bus | Passenger window/curb-mirror/lock status `0x330`, 30 `$1A` DIDs, 15 `$AE` CPIDs & SPS map |
| **[`openRDM`](https://github.com/jbsanderson92/openRDM)** | Rear Left & Right Door Modules (`0x24A` / `0x24B`) | I-Bus | `RLDM` (`0x340`) & `RRDM` (`0x350`) anti-pinch window/lock nodes, 31/30 DIDs & 6 `$AE` CPIDs |
| **[`openDSM`](https://github.com/jbsanderson92/openDSM)** | Driver & Passenger Seat Modules (`0x244` / `0x25A`) | I-Bus | Memory/power seat hall positioning, `AC3=0x20` 2-byte `$34` SPS quirk & 10 `$AE` motor CPIDs |
| **[`openSPA`](https://github.com/jbsanderson92/openSPA)** | Saab Parking Assistance (`12782474 AA`) | I-Bus | HCS12 `rd34_size=0`/`td36_sub=0x00` GBF stream, `0x500`/`0x183` distance/chime & `$AE` actuators |
| **[`openACM`](https://github.com/jbsanderson92/openACM)** | Airbag / Sensing & Diagnostic Module (`0x257`) | I-Bus | `0x070` SRS telltale & `b0[5]` passenger occupancy, 36 squib/sensor DIDs & 52 `$3B` `THALIS` configs |
| **[`openSRM`](https://github.com/jbsanderson92/openSRM)** | Sunroof Module (`12755983 EA`, `0x24D`) | I-Bus | `0x470` roof position/comfort-close broadcast, 28 `$1A` DIDs, 5 `$AE` CPIDs & HCS12 SPS map |
| **[`openSTC`](https://github.com/jbsanderson92/openSTC)** | Convertible Soft-Top Controller (`0x24E`) | I-Bus | Hydraulic pump/tonneau/bow latch state machine, 20 `$1A` DIDs, 2 `$AE` CPIDs & 7 `$3B` configs |
| **[`openTPMM`](https://github.com/jbsanderson92/openTPMM)** | Tire Pressure Monitoring Module (`0x25F`) | I-Bus | `0x530` 4-corner RF sensor ID/pressure/temp/battery telemetry, 24 `$1A` DIDs & 9 `$3B` placard configs |
| **[`openSLM`](https://github.com/jbsanderson92/openSLM)** | Shift Lock / Selector Lever Module (`0x25C`) | I-Bus | `0x230` PRNDM & Sentronic `M`/`+`/`-` gate broadcast, key/shift-lock solenoids & 2 `$AE` CPIDs |
| **[`openEHU`](https://github.com/jbsanderson92/openEHU)** | Entertainment Head Unit & Telematics (`0x258`+) | I-Bus + O-Bus | MY07+ `EHU` (`0x258`), `UHP` (`0x259`), `SDAR` (`0x253`), `OnStar` (`0x24D`/`0x25D`) & MOST coexistence |
| **[`openAHM`](https://github.com/jbsanderson92/openAHM)** | Additional / Parking Heater Module (`0x25E`) | I-Bus | Fuel-fired combustion fan/glow-pin/metering-pump/coolant-pump telemetry, ACC wake & 15 `$1A` DIDs |

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 10. Support, Legal Notice & Disclaimer

If you find this specification useful and want to fuel more 3AM clean-room builds, consider donating via PayPal:

[![Donate via PayPal](https://img.shields.io/badge/Donate-PayPal-00457C?style=for-the-badge&logo=paypal&logoColor=white)](https://www.paypal.com/donate/?business=KK8LANY5RT7ZC&no_recurring=0&item_name=to+support+more+3AM+projects&currency_code=USD)

### Legal Notice & Trademark Disclaimer
- **License:** Released under the **[MIT License](LICENSE)** — free to use, study, modify, and redistribute with attribution.
- **Independent Clean-Room Interoperability Specification:** Created solely for vehicle diagnostics, repair, education, bench testing, and aftermarket hardware interoperability (consistent with lawful interoperability analysis principles such as 17 U.S.C. § 1201(f) and right-to-repair).
- **No OEM Assets Distributed:** No OEM firmware images, calibration archives, copyrighted code, or proprietary diagnostic software tools are hosted, distributed, or linked in this repository.
- **Security Exclusion:** Anti-theft, vehicle security, key-authentication, seed-to-key algorithms, and immobilizer access-control secrets are intentionally excluded from this documentation.
- **Trademarks:** `Saab`, `General Motors`, `GMLAN`, `Tech 2`, `TIS2000`, `GlobalTIS`, `Trionic`, `Aisin`, `Haldex`, `Valeo`, `Delphi`, `Bosch`, `Lear`, `Continental`, `Hella`, `Webasto`, `Eberspächer`, `Freescale`/`NXP`, `Renesas`, `NEC`, `Motorola`, and all referenced part numbers are trademarks or property of their respective owners and are used nominatively solely for compatibility identification. This project is independent and not affiliated with or endorsed by any manufacturer.
- **Warranty & Safety Disclaimer:** Provided strictly **"AS IS"** without warranty of any kind, express or implied. Users are solely responsible for verifying vehicle wiring, bus termination, fusing, safety interlocks, emissions compliance, lighting/restraint/brake regulations, and off-road or bench validation before operation. Always verify wiring diagrams, bus termination, and safety interlocks on your specific model-year vehicle.
