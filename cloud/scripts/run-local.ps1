# =============================================================================
# Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
# =============================================================================

# =============================================================================
# Run full cloud lab locally (Docker) — no AWS/GCP account needed
# =============================================================================
param(
    [switch]$Tools
)

$ErrorActionPreference = "Stop"
# Fix run-local.ps1 path
$Root = Resolve-Path (Join-Path $PSScriptRoot "..\..")

Set-Location "$Root\cloud"

Write-Host "=== Matter/Thread Local Cloud Lab (Docker) ===" -ForegroundColor Cyan

if ($Tools) {
    docker compose --profile tools up --build
} else {
    docker compose up --build
}

Write-Host ""
Write-Host "Simulator: http://localhost:8080/health" -ForegroundColor Green
