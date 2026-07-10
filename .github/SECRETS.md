> **Copyright (c) 2026 Embedded AI Design labs Pvt Ltd.** All rights reserved.  
> **Author:** Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd

# GitHub Actions — Required Secrets & Variables

Configure these in **Settings → Secrets and variables → Actions**.

## AWS Deployment (`deploy-aws.yml`)

| Name | Type | Description |
|------|------|-------------|
| `AWS_ACCESS_KEY_ID` | Secret | IAM user access key |
| `AWS_SECRET_ACCESS_KEY` | Secret | IAM user secret key |
| `AWS_ACCOUNT_ID` | Secret | 12-digit AWS account ID (for ECR) |
| `AWS_REGION` | Variable | e.g. `us-east-1` |

### IAM Permissions Required

- `AmazonEKSClusterPolicy`, `AmazonEKSWorkerNodePolicy`
- `AmazonEC2FullAccess` (VPC module)
- `AmazonECR-FullAccess`
- `IAMFullAccess` (EKS service roles — use scoped policy in production)

### GitHub Environments

Create environment `aws-production` with optional approval gates.

---

## GCP Deployment (`deploy-gcp.yml`)

| Name | Type | Description |
|------|------|-------------|
| `GCP_PROJECT_ID` | Secret | GCP project ID |
| `GCP_SA_KEY` | Secret | Service account JSON key |
| `GCP_REGION` | Variable | e.g. `us-central1` |

### Service Account Roles

- `roles/container.admin` (GKE)
- `roles/artifactregistry.admin`
- `roles/compute.networkAdmin`

Create environment `gcp-production` with optional approval gates.

---

## Azure Deployment (`deploy-azure.yml`)

| Name | Type | Description |
|------|------|-------------|
| `AZURE_CREDENTIALS` | Secret | Service principal JSON (`az ad sp create-for-rbac --sdk-auth`) |
| `AZURE_SUBSCRIPTION_ID` | Secret | Azure subscription ID |
| `AZURE_RESOURCE_GROUP` | Variable | e.g. `mtt-training-rg` |
| `AZURE_LOCATION` | Variable | e.g. `eastus` |

Create environment `azure-production` with optional approval gates.

---

## Workflow Triggers

| Workflow | Trigger | Purpose |
|----------|---------|---------|
| `ci.yml` | Push/PR to `main` | Build C++, Java, Go, Terraform validate |
| `deploy-aws.yml` | Push to `main` (paths) or manual | EKS + Kafka + K8s deploy |
| `deploy-gcp.yml` | Push to `main` (paths) or manual | GKE + Kafka + K8s deploy |
| `deploy-azure.yml` | Manual | AKS + Kafka + K8s deploy |

### Manual Deploy

```text
Actions → Deploy — AWS EKS + Kafka → Run workflow → apply
Actions → Deploy — GCP GKE + Kafka → Run workflow → apply
Actions → Deploy — Azure AKS + Kafka → Run workflow → apply
```
