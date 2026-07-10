> **Copyright (c) 2026 Embedded AI Design labs Pvt Ltd.** All rights reserved.  
> **Author:** Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd

# Kafka, Kubernetes & GitHub Actions CI/CD

Hands-on training for **Apache Kafka** with **Java**, **Go**, and **C/C++** clients deployed on **Kubernetes** via **Terraform** to **AWS EKS** or **GCP GKE** — no physical hardware.

## Architecture

```
┌──────────────┐    ┌─────────────┐    ┌──────────────────────────────────┐
│ GitHub       │───▶│ Terraform   │───▶│ EKS (AWS) or GKE (GCP)           │
│ Actions CI/CD│    │ EKS / GKE   │    │  ├── Kafka (Bitnami Helm)        │
└──────────────┘    └─────────────┘    │  ├── Virtual HW Simulator        │
                                       │  ├── Java Consumer (telemetry)   │
                                       │  ├── Go Consumer (commissioning) │
                                       │  └── C++ Producer (commands)     │
                                       └──────────────────────────────────┘
```

## Kafka Topics

| Topic | Producer | Consumer | Content |
|-------|----------|----------|---------|
| `matter.telemetry` | Simulator, Java | Java | Sensor/GPIO events |
| `matter.commissioning` | Go | Go | QR/Manual pairing events |
| `matter.commands` | C++, Simulator | C++ | Actuator/Matter commands |

## Client Languages

### Java (`kafka/java/`)

```bash
cd kafka/java
mvn package
KAFKA_BOOTSTRAP_SERVERS=localhost:9092 KAFKA_MODE=produce java -jar target/kafka-telemetry-consumer-1.0.0.jar
KAFKA_MODE=consume java -jar target/kafka-telemetry-consumer-1.0.0.jar
```

### Go (`kafka/go/`)

```bash
cd kafka/go
go mod tidy && go build
KAFKA_BOOTSTRAP_SERVERS=localhost:9092 KAFKA_MODE=produce ./kafka-go-client
KAFKA_MODE=consume ./kafka-go-client
```

### C/C++ (`kafka/cpp/`)

```bash
cd kafka/cpp
cmake -B build -G Ninja && cmake --build build
KAFKA_BOOTSTRAP_SERVERS=localhost:9092 KAFKA_MODE=produce ./build/mtt_kafka_producer
KAFKA_MODE=consume ./build/mtt_kafka_consumer
```

## Local Kafka Lab (Docker)

```bash
cd cloud
docker compose -f docker-compose.kafka.yml up --build

# With all Kafka clients
docker compose -f docker-compose.kafka.yml --profile kafka-clients up --build
```

**Windows:** Docker Desktop installs CLI tools outside the default PATH. Run once from the repo root (no manual PATH editing):

```powershell
.\scripts\ensure-docker-path.ps1
cd cloud\scripts
.\run-kafka.ps1 -Detached
```

## Kubernetes

```bash
# AWS overlay (LoadBalancer for simulator)
kubectl apply -k k8s/overlays/aws

# GCP overlay
kubectl apply -k k8s/overlays/gcp

# Check pods
kubectl -n matter-training get pods
```

## Terraform

### AWS EKS

```bash
cd terraform/aws-eks
terraform init
terraform apply
aws eks update-kubeconfig --region us-east-1 --name mtt-training-eks
```

### GCP GKE

```bash
cd terraform/gcp-gke
terraform init
terraform apply -var="gcp_project_id=YOUR_PROJECT"
gcloud container clusters get-credentials mtt-training-gke --region us-central1
```

## GitHub Actions

### CI (every push/PR)

- Builds C/C++ Matter app + Kafka clients
- Maven (Java), Go build
- Terraform validate (AWS + GCP)
- Kustomize manifest build
- Docker image build

### CD — Auto-deploy

| Workflow | Cloud | Resources |
|----------|-------|-----------|
| `deploy-aws.yml` | AWS | EKS + Bitnami Kafka + ECR images + K8s |
| `deploy-gcp.yml` | GCP | GKE + Bitnami Kafka + Artifact Registry + K8s |

Configure secrets per [`.github/SECRETS.md`](../.github/SECRETS.md).

## Learning Objectives

1. **Kafka**: Producers/consumers in Java, Go, C/C++
2. **Kubernetes**: Deployments, Services, Jobs, namespaces
3. **Terraform**: EKS/GKE cluster provisioning, Helm Kafka
4. **CI/CD**: GitHub Actions build, push, deploy pipeline
5. **IoT Integration**: Matter events streamed to Kafka topics
