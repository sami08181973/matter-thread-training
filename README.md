> **Copyright (c) 2026 Embedded AI Design labs Pvt Ltd.** All rights reserved.  
> **Author:** Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd

# Matter-over-Thread Cloud Virtual Hardware Training

Professional reference application for **Matter & Thread Protocol** training using **cloud-hosted virtual hardware** instead of physical boards. All source modules include full function banners, block comments, and `MAT-REQ-xxx` traceability tags.

## Prerequisites

| # | Requirement |
|---|-------------|
| 1 | Experience in Embedded Systems, IoT, or Firmware Development |
| 2 | Strong proficiency in **C/C++** programming |
| 3 | Working knowledge of **TCP/IP, IPv6**, and networking fundamentals |
| 4 | Familiarity with **RTOS** concepts (e.g., FreeRTOS) is desirable |
| 5 | Basic understanding of **BLE** and **Wi-Fi** communication |
| 6 | Experience with **VS Code**, **ESP-IDF**, or **Nordic SDK** is advantageous |

## Training Objectives

At the end of this training, participants will be able to:

1. Understand the architecture, core components, and communication model of Matter and Thread protocols.
2. Develop and configure Matter-enabled embedded devices (commissioning, clusters, Thread integration).
3. Implement secure communication, OTA firmware updates, and debugging techniques.
4. Design and validate an end-to-end **Matter-over-Thread** solution in a smart home scenario.

## Cloud Virtual Hardware Architecture

Physical ESP32 / nRF52840 boards are replaced by a **cloud simulator** endpoint:

```
┌─────────────────┐     ┌──────────────────────┐     ┌─────────────────┐
│ Matter          │     │ Cloud Virtual HW     │     │ Thread Mesh     │
│ Controller      │────▶│ Simulator (GPIO/      │────▶│ (OTBR on Pi)    │
│ (CHIP Tool)     │     │ Sensors/Actuators)   │     │                 │
└─────────────────┘     └──────────────────────┘     └─────────────────┘
```

## Installation Guides (HTML)

Step-by-step setup for all mandatory tools — open in browser:

```
docs/install/index.html          ← Start here
docs/modules/module1/index.html  ← Module 1: IoT Connectivity & Matter
docs/modules/module2/index.html  ← Module 2: Architecture & Smart Lighting
docs/modules/module3/index.html  ← Module 3: Commissioning & Interaction Model
docs/modules/module4/index.html  ← Module 4: Embedded Development & Custom Clusters
docs/modules/module5/index.html  ← Module 5: Thread Protocol Fundamentals
docs/modules/module6/index.html  ← Module 6: Thread Network Formation & Communication
docs/modules/module7/index.html  ← Module 7: Security, OTA & Debugging
docs/modules/module8/index.html  ← Module 8: Capstone Smart Home Solution
docs/modules/index.html          ← Training module catalog
docs/modules/matter-architecture.html ← Overall Matter stack diagrams (M1–M8)
docs/install/vscode.html         ← VS Code (TOOL-001)
docs/install/esp-idf.html        ← ESP-IDF (TOOL-003)
docs/install/nordic-sdk.html     ← Nordic SDK (TOOL-004, TOOL-017)
docs/install/docker-tools.html   ← Docker, CMake, Git, Wireshark
docs/install/aws-cloud.html      ← AWS EKS/ECS setup
docs/install/gcp-cloud.html       ← GCP GKE/Cloud Run setup
docs/install/azure-cloud.html    ← Azure AKS setup
```

## Kafka + Kubernetes + CI/CD

Hands-on **Apache Kafka** (Java, Go, C/C++) on **Kubernetes** with **Terraform** and **GitHub Actions** auto-deploy to AWS/GCP.

See **[docs/KAFKA_K8S_CI.md](docs/KAFKA_K8S_CI.md)** and **[.github/SECRETS.md](.github/SECRETS.md)**.

```bash
# Local Kafka lab
cd cloud && docker compose -f docker-compose.kafka.yml --profile kafka-clients up --build
```

```powershell
# Windows (auto-configures Docker PATH)
cd cloud\scripts
.\run-kafka.ps1 -Detached
```

### Windows one-time setup (Docker PATH)

After installing Docker Desktop, run once — no manual PATH editing:

```powershell
.\scripts\ensure-docker-path.ps1
```

## Quick Start

### Local Cloud Lab (Docker — no hardware, no cloud account)

```powershell
cd cloud\scripts
.\run-local.ps1
```

```bash
# Linux/macOS
cd cloud && docker compose up --build
curl http://localhost:8080/health
```

### AWS / GCP Cloud Deploy

See **[docs/CLOUD_DEPLOYMENT.md](docs/CLOUD_DEPLOYMENT.md)** for full AWS ECS Fargate and GCP deployment.

```bash
# AWS
./cloud/scripts/deploy-aws.sh

# GCP (Compute Engine VM — recommended for C app)
export GCP_PROJECT_ID=your-project
./cloud/scripts/deploy-gcp-vm.sh
```

### Native Build (connect to cloud simulator)

```bash
export MTT_CLOUD_HOST=localhost   # or AWS ALB / GCP VM IP
export MTT_CLOUD_PORT=8080
cmake -B build -G Ninja -DMTT_ENABLE_CLOUD_HTTP=ON -DMTT_ENABLE_TESTS=ON
cmake --build build
./build/src/mtt_reference_app
```

### Python Tools

```bash
python3 tools/commission_sim.py --method qr
python3 tools/wireshark_helpers.py --guide
```

## Project Structure

```
matter-thread-training/
├── kafka/
│   ├── java/             # Kafka consumer (Maven)
│   ├── go/               # Kafka consumer (Go)
│   └── cpp/              # Kafka producer/consumer (librdkafka)
├── k8s/                  # Kubernetes manifests (Kustomize)
│   ├── base/
│   └── overlays/aws|gcp/
├── terraform/
│   ├── aws-eks/          # EKS + Kafka (Helm)
│   └── gcp-gke/          # GKE + Kafka (Helm)
├── .github/workflows/    # CI + AWS/GCP deploy pipelines
├── cloud/
│   ├── simulator/        # FastAPI virtual hardware server (AWS/GCP/Docker)
│   ├── docker-compose.yml
│   ├── aws/terraform/    # ECS Fargate + ALB
│   ├── gcp/terraform/    # Cloud Run + Artifact Registry
│   └── scripts/          # deploy-aws.sh, deploy-gcp.sh, run-local.ps1
├── include/          # Public headers (Matter, Thread, VHW, Security, OTA)
├── src/              # Implementation with function banners & REQ tags
├── tests/            # Unit tests mapped to MAT-REQ IDs
├── tools/            # Python commissioning & Wireshark helpers
├── docker/           # Dockerfile.simulator, Dockerfile.app
└── docs/             # Architecture, cloud deployment, traceability
```

## Requirement Traceability

See [docs/REQUIREMENTS_TRACEABILITY.md](docs/REQUIREMENTS_TRACEABILITY.md) for the full `MAT-REQ-xxx` → source file mapping.

## Tools Reference

| ID | Tool |
|----|------|
| TOOL-001 | Visual Studio Code |
| TOOL-002 | Matter SDK (CHIP SDK) |
| TOOL-003 | ESP-IDF |
| TOOL-004 | OpenThread SDK |
| TOOL-005 | Raspberry Pi OTBR |
| TOOL-006 | CHIP Tool |
| TOOL-007 | Matter Controller Mobile App |
| TOOL-008 | Python 3 |
| TOOL-009 | CMake |
| TOOL-010 | Ninja |
| TOOL-011 | Git |
| TOOL-012 | OpenSSL |
| TOOL-013 | Wireshark |
| TOOL-014 | Serial Terminal |
| TOOL-015 | OpenThread CLI |
| TOOL-016 | ESP32 Dev Board (virtual) |
| TOOL-017 | Nordic nRF52840 DK (virtual) |
| TOOL-018 | Raspberry Pi 4/5 |
| TOOL-019 | Ubuntu Linux |
| TOOL-020 | Docker |
