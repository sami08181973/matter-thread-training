#!/bin/bash
# =============================================================================
# Wait for cloud virtual hardware simulator to become healthy
# Used by Docker entrypoint before starting mtt_reference_app
# =============================================================================

HOST="${MTT_CLOUD_HOST:-simulator}"
PORT="${MTT_CLOUD_PORT:-8080}"
MAX_RETRIES=30

echo "[wait] Waiting for simulator at ${HOST}:${PORT}/health ..."

for i in $(seq 1 $MAX_RETRIES); do
    if curl -sf "http://${HOST}:${PORT}/health" > /dev/null 2>&1; then
        echo "[wait] Simulator is healthy (attempt $i)"
        exit 0
    fi
    echo "[wait] Attempt $i/$MAX_RETRIES — simulator not ready, retrying in 2s ..."
    sleep 2
done

echo "[wait] ERROR: Simulator did not become healthy in time"
exit 1
