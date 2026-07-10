# =============================================================================
# Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
# =============================================================================

FROM ubuntu:22.04 AS builder

ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential cmake ninja-build pkg-config librdkafka-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /build
COPY CMakeLists.txt producer.cpp consumer.cpp ./
RUN cmake -B build -G Ninja && cmake --build build

FROM ubuntu:22.04
RUN apt-get update && apt-get install -y --no-install-recommends librdkafka1 librdkafka++1 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY --from=builder /build/build/mtt_kafka_producer .
COPY --from=builder /build/build/mtt_kafka_consumer .
ENV KAFKA_BOOTSTRAP_SERVERS=kafka:29092
ENV KAFKA_TOPIC=matter.commands
ENV KAFKA_MODE=produce
CMD ["./mtt_kafka_producer"]
