> **Copyright (c) 2026 Embedded AI Design labs Pvt Ltd.** All rights reserved.  
> **Author:** Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd

# Cloud Deployment Guide (AWS / GCP — No Physical Hardware)

This guide explains how to run the Matter-over-Thread training lab entirely in the cloud without ESP32, nRF52840, or Raspberry Pi hardware.

## Architecture

```
┌────────────────────┐      HTTP REST       ┌─────────────────────────┐
│  mtt_reference_app │ ◄──────────────────► │  vhw_cloud_server.py    │
│  (C/C++ firmware)  │   GPIO/Sensor/Actuator │  (FastAPI simulator)    │
└────────────────────┘                        └─────────────────────────┘
         │                                              │
         └──────────── Docker / AWS ECS / GCP ──────────┘
```

## Option 1: Local Docker (No Cloud Account)

Fastest way to validate — runs the full stack on your machine.

### Windows (PowerShell)

```powershell
cd d:\Client_Req\matter-thread-training\cloud\scripts
.\run-local.ps1
```

### Linux / macOS

```bash
cd matter-thread-training/cloud
docker compose up --build
```

**Verify:**

```bash
curl http://localhost:8080/health
```

Expected: `{"status":"ok","service":"vhw-cloud-simulator",...}`

---

## Option 2: AWS (ECS Fargate + ALB)

### Prerequisites

- AWS CLI configured (`aws configure`)
- Docker installed
- Terraform ≥ 1.5

### Deploy

```bash
export AWS_REGION=us-east-1
chmod +x cloud/scripts/deploy-aws.sh
./cloud/scripts/deploy-aws.sh
```

### Run reference app against AWS simulator

After deploy, Terraform outputs the ALB URL:

```bash
export MTT_CLOUD_PROVIDER=aws
export MTT_CLOUD_HOST=<alb-dns-name>    # from terraform output
export MTT_CLOUD_PORT=8080
export MTT_DEVICE_ID=virtual-esp32-001

cmake -B build -G Ninja -DMTT_ENABLE_CLOUD_HTTP=ON
cmake --build build
./build/src/mtt_reference_app
```

### AWS health check

```bash
curl http://<alb-dns-name>:8080/health
```

---

## Option 3: GCP

### 3A. Compute Engine VM + Docker (Recommended for C/C++ app)

Uses HTTP on port 8080 — fully compatible with the C HTTP client.

```bash
export GCP_PROJECT_ID=your-project-id
chmod +x cloud/scripts/deploy-gcp-vm.sh
./cloud/scripts/deploy-gcp-vm.sh
```

SSH into the VM, clone the repo, and run:

```bash
cd matter-thread-training/cloud
docker compose up --build
```

Open firewall for port 8080:

```bash
gcloud compute firewall-rules create mtt-allow-8080 \
  --allow tcp:8080 --target-tags=http-server
```

### 3B. Cloud Run (Simulator API only)

```bash
export GCP_PROJECT_ID=your-project-id
chmod +x cloud/scripts/deploy-gcp.sh
./cloud/scripts/deploy-gcp.sh
```

Test with Python tools (HTTPS):

```bash
curl https://<cloud-run-url>/health
python tools/commission_sim.py --method qr
```

> **Note:** Cloud Run serves HTTPS. For the C reference app, use the GCE VM path (3A) or AWS ECS (Option 2).

---

## Environment Variables

Copy `cloud/.env.example` to `cloud/.env`:

| Variable | Description | Example |
|----------|-------------|---------|
| `MTT_CLOUD_PROVIDER` | `local`, `aws`, or `gcp` | `aws` |
| `MTT_CLOUD_HOST` | Simulator hostname | `mtt-alb-xxx.elb.amazonaws.com` |
| `MTT_CLOUD_PORT` | HTTP port | `8080` |
| `MTT_DEVICE_ID` | Virtual board ID | `virtual-esp32-001` |
| `MTT_CONTROLLER_ADDR` | CHIP Tool endpoint | `chip-tool.cloud-lab.local` |
| `MTT_OTA_URL` | OTA artifact URL | `https://...` |

---

## Cloud Simulator API

| Method | Endpoint | Description |
|--------|----------|-------------|
| GET | `/health` | Health probe (ALB / Cloud Run) |
| GET | `/api/v1/devices/{id}/gpio/{pin}` | Read GPIO |
| POST | `/api/v1/devices/{id}/gpio/{pin}` | Write GPIO |
| GET | `/api/v1/devices/{id}/sensors/{type}` | Read sensor |
| POST | `/api/v1/devices/{id}/actuators` | Execute actuator |

---

## Troubleshooting

| Issue | Fix |
|-------|-----|
| `Cloud HTTP offline — using local stub mode` | Simulator not reachable; check `MTT_CLOUD_HOST` and port |
| Docker compose fails on Windows | Enable WSL2 backend in Docker Desktop |
| AWS ECS task unhealthy | Check CloudWatch logs: `/ecs/mtt-cloud-lab-simulator` |
| GCP firewall blocks 8080 | Add `http-server` tag and firewall rule |

---

## Requirement Mapping

| Req ID | Cloud Component |
|--------|-----------------|
| MAT-REQ-016 | GPIO REST API + `vhw_cloud_client.c` |
| MAT-REQ-017 | Sensor REST API |
| MAT-REQ-018 | Actuator REST API |
| MAT-REQ-037 | `mtt_reference_app` + Docker Compose |
| MAT-REQ-038 | Multi-container cloud stack |
