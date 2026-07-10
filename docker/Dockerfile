# =============================================================================
# Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
# =============================================================================

# =============================================================================
# Docker build environment for Matter-over-Thread cloud virtual hardware lab
# Tools: TOOL-019, TOOL-020, TOOL-009, TOOL-010
# Requirements: MAT-REQ-012, MAT-REQ-013
# =============================================================================

FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive
ENV MTT_CLOUD_LAB=1

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    cmake \
    ninja-build \
    git \
    python3 \
    python3-pip \
    libssl-dev \
    wireshark-common \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /workspace/matter-thread-training

COPY . .

RUN cmake -B build -G Ninja -DMTT_ENABLE_TESTS=ON \
    && cmake --build build

CMD ["./build/src/mtt_reference_app"]
