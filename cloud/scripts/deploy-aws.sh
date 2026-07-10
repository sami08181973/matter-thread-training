#!/usr/bin/env bash
# =============================================================================
# Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
# =============================================================================

# =============================================================================
# Deploy Matter/Thread cloud lab to AWS ECS Fargate
# No physical hardware required
# =============================================================================
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(cd "$SCRIPT_DIR/../.." && pwd)"
AWS_REGION="${AWS_REGION:-us-east-1}"
ECR_REPO="${ECR_REPO:-mtt-cloud-lab}"

echo "=== Matter/Thread AWS Cloud Deploy ==="

# Build Docker images
echo "[1/5] Building Docker images..."
docker build -t mtt-simulator:latest -f "$ROOT_DIR/docker/Dockerfile.simulator" "$ROOT_DIR"
docker build -t mtt-reference-app:latest -f "$ROOT_DIR/docker/Dockerfile.app" "$ROOT_DIR"

# Push to ECR (if AWS account configured)
if command -v aws &>/dev/null && aws sts get-caller-identity &>/dev/null; then
    ACCOUNT_ID=$(aws sts get-caller-identity --query Account --output text)
    ECR_URI="${ACCOUNT_ID}.dkr.ecr.${AWS_REGION}.amazonaws.com/${ECR_REPO}"

    echo "[2/5] Creating ECR repository and pushing images..."
    aws ecr describe-repositories --repository-names "$ECR_REPO" --region "$AWS_REGION" 2>/dev/null \
        || aws ecr create-repository --repository-name "$ECR_REPO" --region "$AWS_REGION"

    aws ecr get-login-password --region "$AWS_REGION" \
        | docker login --username AWS --password-stdin "${ACCOUNT_ID}.dkr.ecr.${AWS_REGION}.amazonaws.com"

    docker tag mtt-simulator:latest "${ECR_URI}:simulator"
    docker tag mtt-reference-app:latest "${ECR_URI}:app"
    docker push "${ECR_URI}:simulator"
    docker push "${ECR_URI}:app"

    SIM_IMAGE="${ECR_URI}:simulator"
else
    echo "[2/5] AWS CLI not configured — using local images for Terraform"
    SIM_IMAGE="mtt-simulator:latest"
fi

# Terraform apply
echo "[3/5] Deploying ECS Fargate infrastructure..."
cd "$ROOT_DIR/cloud/aws/terraform"
terraform init -input=false
terraform apply -auto-approve \
    -var="aws_region=${AWS_REGION}" \
    -var="simulator_image=${SIM_IMAGE}"

ALB_URL=$(terraform output -raw simulator_url)
echo ""
echo "=== AWS Deployment Complete ==="
echo "Simulator URL: ${ALB_URL}"
echo "Health check:  ${ALB_URL}/health"
echo ""
echo "Run reference app locally against AWS:"
echo "  export MTT_CLOUD_PROVIDER=aws"
echo "  export MTT_CLOUD_HOST=$(terraform output -raw simulator_url | sed 's|http://||' | cut -d: -f1)"
echo "  export MTT_CLOUD_PORT=8080"
echo "  ./build/src/mtt_reference_app"
