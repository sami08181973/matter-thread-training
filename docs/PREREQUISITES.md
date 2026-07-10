> **Copyright (c) 2026 Embedded AI Design labs Pvt Ltd.** All rights reserved.  
> **Author:** Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd

# Prerequisites

## Required Background

### 1. Embedded Systems / IoT / Firmware Development

Participants should have hands-on experience developing firmware for microcontrollers, including boot flow, peripheral drivers, and build/flash workflows.

### 2. C/C++ Programming

All lab exercises are implemented in **C11** with optional **C++17** tooling. You must be comfortable with:

- Pointers, structs, and memory management
- Header/source file organization
- CMake-based cross-compilation concepts

### 3. TCP/IP, IPv6, and Networking

Matter-over-Thread relies on **IPv6** mesh routing. Required knowledge:

- OSI model layers (L2–L7)
- IPv6 addressing (ULA, link-local)
- UDP transport for Matter operational sessions

### 4. RTOS Concepts (Desirable)

Understanding tasks, queues, and timers (e.g., **FreeRTOS** on ESP-IDF) helps when porting this reference to real targets.

### 5. BLE and Wi-Fi Basics

Matter commissioning may use **BLE** for device discovery on some platforms. Wi-Fi is the backbone network for **OTBR** border routing.

### 6. Development Tools (Advantageous)

| Tool | Purpose in Lab |
|------|----------------|
| VS Code (TOOL-001) | Primary IDE |
| ESP-IDF (TOOL-003) | Target porting reference |
| Nordic SDK | nRF52840 porting reference |
| Docker (TOOL-020) | Cloud virtual hardware environment |

## Cloud Lab Environment

No physical hardware is required. The training uses:

- **Virtual ESP32** (`virtual-esp32-001`) — GPIO, sensors, actuators
- **Cloud CHIP Tool** — commissioning controller
- **Simulated OTBR** — Thread border router on Raspberry Pi

## Software Dependencies

- CMake ≥ 3.20, Ninja, GCC/Clang
- Python 3.8+
- OpenSSL development headers (for certificate exercises)
- Wireshark (for packet analysis exercises)
