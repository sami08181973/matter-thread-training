#!/usr/bin/env bash
# =============================================================================
# Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
# =============================================================================

# =============================================================================
# Deploy full cloud lab on GCP Compute Engine VM (HTTP, no TLS complexity)
# Recommended for C/C++ reference app against cloud simulator
# =============================================================================
set -euo pipefail

GCP_PROJECT="${GCP_PROJECT_ID:?Set GCP_PROJECT_ID}"
GCP_ZONE="${GCP_ZONE:-us-central1-a}"
VM_NAME="${VM_NAME:-mtt-cloud-lab}"

gcloud compute instances create "$VM_NAME" \
    --project="$GCP_PROJECT" \
    --zone="$GCP_ZONE" \
    --machine-type=e2-small \
    --image-family=ubuntu-2204-lts \
    --image-project=ubuntu-os-cloud \
    --boot-disk-size=20GB \
    --tags=http-server \
    --metadata=startup-script='#!/bin/bash
apt-get update
apt-get install -y docker.io docker-compose-plugin git
systemctl enable docker && systemctl start docker'

echo "Waiting for VM to start..."
sleep 30

EXTERNAL_IP=$(gcloud compute instances describe "$VM_NAME" \
    --zone="$GCP_ZONE" --format='get(networkInterfaces[0].accessConfigs[0].natIP)')

echo ""
echo "=== GCP VM Ready ==="
echo "SSH: gcloud compute ssh $VM_NAME --zone=$GCP_ZONE"
echo "Then clone repo and run: cd matter-thread-training/cloud && docker compose up --build"
echo "Simulator will be at: http://${EXTERNAL_IP}:8080/health"
