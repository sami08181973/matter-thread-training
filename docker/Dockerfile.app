# =============================================================================
# Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
# =============================================================================

# =============================================================================
# Matter-over-Thread Reference App — connects to cloud simulator (no hardware)
# =============================================================================

FROM ubuntu:22.04 AS builder

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential cmake ninja-build \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /src
COPY . .
RUN cmake -B build -G Ninja -DMTT_ENABLE_TESTS=OFF -DMTT_ENABLE_CLOUD_HTTP=ON \
    && cmake --build build

# ---------------------------------------------------------------------------
FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive
ENV MTT_CLOUD_HOST=simulator
ENV MTT_CLOUD_PORT=8080
ENV MTT_DEVICE_ID=virtual-esp32-001
ENV MTT_CLOUD_PROVIDER=local

RUN apt-get update && apt-get install -y --no-install-recommends \
  curl \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY --from=builder /src/build/src/mtt_reference_app .
COPY cloud/scripts/wait-for-simulator.sh /app/wait-for-simulator.sh
RUN chmod +x /app/wait-for-simulator.sh

CMD ["/bin/bash", "-c", "/app/wait-for-simulator.sh && ./mtt_reference_app"]
