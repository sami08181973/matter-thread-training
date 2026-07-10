# =============================================================================
# Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
# =============================================================================

FROM golang:1.21-alpine AS builder
WORKDIR /build
COPY go.mod go.sum ./
RUN go mod download
COPY . .
RUN CGO_ENABLED=0 go build -o kafka-go-client .

FROM alpine:3.19
WORKDIR /app
COPY --from=builder /build/kafka-go-client .
ENV KAFKA_BOOTSTRAP_SERVERS=kafka:29092
ENV KAFKA_TOPIC=matter.commissioning
ENV KAFKA_GROUP_ID=mtt-go-consumer
CMD ["./kafka-go-client"]
