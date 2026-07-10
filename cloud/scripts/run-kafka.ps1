# =============================================================================
# Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
# =============================================================================

# Run full Kafka + Matter cloud lab locally (Docker) — no AWS/GCP account needed.
param(
    [switch]$Detached,
    [switch]$Down
)

$ErrorActionPreference = "Stop"
$Root = Resolve-Path (Join-Path $PSScriptRoot "..\..")
. (Join-Path $Root "scripts\ensure-docker-path.ps1")
Add-DockerToPath | Out-Null

Set-Location (Join-Path $Root "cloud")

Write-Host "=== Matter/Thread Kafka Lab (Docker) ===" -ForegroundColor Cyan

$composeArgs = @(
    "compose",
    "-f", "docker-compose.kafka.yml",
    "--profile", "kafka-clients"
)

if ($Down) {
    docker @composeArgs down
    Write-Host "[OK] Kafka lab stopped." -ForegroundColor Green
    exit 0
}

if ($Detached) {
    docker @composeArgs up --build -d
} else {
    docker @composeArgs up --build
}

Write-Host ""
Write-Host "Simulator: http://localhost:8080/health" -ForegroundColor Green
Write-Host "Kafka:     localhost:9092" -ForegroundColor Green
