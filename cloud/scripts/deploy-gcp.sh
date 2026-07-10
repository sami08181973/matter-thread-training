#!/usr/bin/env bash
# =============================================================================
# Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
# =============================================================================

# =============================================================================
# Deploy Matter/Thread cloud lab to GCP Cloud Run
# No physical hardware required
# =============================================================================
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(cd "$SCRIPT_DIR/../.." && pwd)"

GCP_PROJECT="${GCP_PROJECT_ID:?Set GCP_PROJECT_ID}"
GCP_REGION="${GCP_REGION:-us-central1}"
IMAGE_BASE="${GCP_REGION}-docker.pkg.dev/${GCP_PROJECT}/mtt"

echo "=== Matter/Thread GCP Cloud Deploy ==="

echo "[1/4] Building Docker image..."
docker build -t mtt-simulator:latest -f "$ROOT_DIR/docker/Dockerfile.simulator" "$ROOT_DIR"

echo "[2/4] Pushing to Artifact Registry..."
gcloud auth configure-docker "${GCP_REGION}-docker.pkg.dev" --quiet

gcloud artifacts repositories describe mtt --location="$GCP_REGION" 2>/dev/null \
    || gcloud artifacts repositories create mtt \
        --repository-format=docker --location="$GCP_REGION" --description="MTT lab"

docker tag mtt-simulator:latest "${IMAGE_BASE}/simulator:latest"
docker push "${IMAGE_BASE}/simulator:latest"

echo "[3/4] Deploying Cloud Run service..."
gcloud run deploy mtt-cloud-lab-simulator \
    --image "${IMAGE_BASE}/simulator:latest" \
    --platform managed \
    --region "$GCP_REGION" \
    --port 8080 \
    --allow-unauthenticated \
    --set-env-vars "MTT_CLOUD_PROVIDER=gcp,PORT=8080" \
    --memory 512Mi \
    --min-instances 0 \
    --max-instances 3

SERVICE_URL=$(gcloud run services describe mtt-cloud-lab-simulator \
    --region "$GCP_REGION" --format='value(status.url)')

echo ""
echo "=== GCP Deployment Complete ==="
echo "Simulator URL: ${SERVICE_URL}"
echo "Health check:  ${SERVICE_URL}/health"
echo ""
echo "Run reference app locally against GCP:"
HOST=$(echo "$SERVICE_URL" | sed 's|https://||')
echo "  export MTT_CLOUD_PROVIDER=gcp"
echo "  export MTT_CLOUD_HOST=${HOST}"
echo "  export MTT_CLOUD_PORT=443"
echo "  ./build/src/mtt_reference_app"
