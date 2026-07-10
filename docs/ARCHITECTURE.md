> **Copyright (c) 2026 Embedded AI Design labs Pvt Ltd.** All rights reserved.  
> **Author:** Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd

# Matter & Thread Architecture Reference

## MAT-REQ-001: IoT Connectivity Technologies

| Technology | Band | Range | Power | Typical Use |
|------------|------|-------|-------|-------------|
| **Thread** | 2.4 GHz | Mesh | Low | Matter IP-bearing devices |
| **Zigbee** | 2.4 GHz | Mesh | Low | Legacy smart home |
| **BLE** | 2.4 GHz | Short | Very Low | Commissioning, sensors |
| **Wi-Fi** | 2.4/5 GHz | Long | High | Backbone, OTBR |
| **Matter** | Application | — | — | Unified application layer |

## MAT-REQ-002: Matter Protocol

Matter (Connected Home over IP / CHIP) provides an **application-layer** standard built on IPv6, enabling cross-vendor interoperability. Key objectives:

- IP-native device communication
- Standardized data model (clusters)
- Strong security (PASE + CASE)
- Multi-admin and ecosystem flexibility

## MAT-REQ-003: Protocol Comparison

- **Matter vs Zigbee**: Matter runs over IP (Thread/Wi-Fi/Ethernet); Zigbee uses proprietary APS/ZCL.
- **Matter vs BLE**: BLE is often used for commissioning; Matter operational traffic uses UDP over IP.
- **Matter vs Wi-Fi**: Wi-Fi provides high-bandwidth backbone; Matter defines the application semantics.

## MAT-REQ-004: Matter Architecture

```
┌──────────────────────────────────────────────┐
│              Application Layer               │
│   Clusters (On/Off, Level, Temperature, …)   │
├──────────────────────────────────────────────┤
│           Interaction Model                  │
│   Read │ Write │ Invoke │ Subscribe          │
├──────────────────────────────────────────────┤
│              Data Model                      │
│   Node → Endpoint → Cluster → Attribute      │
├──────────────────────────────────────────────┤
│         Security (PASE / CASE)               │
├──────────────────────────────────────────────┤
│    Transport: UDP / TCP over IPv6            │
├──────────────────────────────────────────────┤
│  Network: Thread │ Wi-Fi │ Ethernet          │
└──────────────────────────────────────────────┘
```

## MAT-REQ-005/006: Data Model Hierarchy

| Element | Description | Training Source |
|---------|-------------|-----------------|
| **Node** | Root device (64-bit Node ID) | `matter_node_t` |
| **Endpoint** | Functional device surface | `matter_endpoint_t` |
| **Cluster** | Feature grouping | `matter_cluster_t` |
| **Attribute** | State variable | `matter_attribute_t` |
| **Command** | Action trigger | `matter_command_id_t` |
| **Event** | Async notification | Custom cluster events |

## MAT-REQ-019: Thread Fundamentals

Thread is an IPv6-based **low-power mesh** protocol (IEEE 802.15.4). Devices form self-healing networks with border routers providing WAN access.

### Device Roles (MAT-REQ-022)

| Role | Function |
|------|----------|
| **Leader** | Manages network partition, assigns router IDs |
| **Router** | Forwards packets, serves children |
| **REED** | Router-eligible end device (can promote) |
| **End Device** | Sleepy host, minimal routing |

## Cloud Virtual Hardware Layer

The `virtual_hw/` module abstracts physical peripherals behind a cloud simulator API, enabling the same application code to run in:

1. **Cloud lab** (Docker + simulator daemon)
2. **ESP-IDF target** (replace `vhw_*` with `gpio_*`)
3. **Nordic target** (replace with `nrfx_*`)

## Security Architecture (MAT-REQ-027)

```
Commissioning Phase          Operational Phase
──────────────────          ──────────────────
   PASE (PIN-based)    →        CASE (cert-based)
   SPAKE2+ session            AES-CCM encryption
   Attestation (opt.)         ACL enforcement
```

## End-to-End Flow (MAT-REQ-037)

1. Initialize virtual hardware + security
2. Build Matter data model (clusters)
3. Start Thread network + OTBR
4. Commission via QR/Manual code (PASE)
5. Establish CASE session
6. Controller invokes commands (On/Off, sensors)
7. OTA update with integrity check
8. Diagnostics dump + Wireshark analysis
