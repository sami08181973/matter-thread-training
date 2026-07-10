# =============================================================================
# Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
# =============================================================================

# Ensures Docker Desktop CLI tools are on PATH (session + permanent user PATH).

$DockerBin = "C:\Program Files\Docker\Docker\resources\bin"

function Add-DockerToPath {
    param(
        [switch]$Permanent
    )

    if (-not (Test-Path $DockerBin)) {
        throw "Docker Desktop not found at: $DockerBin. Install Docker Desktop first."
    }

    $pathParts = $env:Path -split ';' | Where-Object { $_ -and $_ -ne $DockerBin }
    if ($env:Path -notlike "*$DockerBin*") {
        $env:Path = "$DockerBin;" + ($pathParts -join ';')
    }

    if ($Permanent) {
        $userPath = [Environment]::GetEnvironmentVariable('Path', 'User')
        if ([string]::IsNullOrWhiteSpace($userPath)) {
            $userPath = ''
        }
        if ($userPath -notlike "*$DockerBin*") {
            $updated = if ($userPath) { "$DockerBin;$userPath" } else { $DockerBin }
            [Environment]::SetEnvironmentVariable('Path', $updated, 'User')
            Write-Host "[OK] Added Docker to user PATH permanently: $DockerBin" -ForegroundColor Green
        } else {
            Write-Host "[OK] Docker already in user PATH: $DockerBin" -ForegroundColor Green
        }
    }

    return $true
}

function Test-DockerCli {
    $docker = Get-Command docker -ErrorAction SilentlyContinue
    if (-not $docker) {
        throw "docker command not available after PATH update."
    }
    & docker --version | Out-Host
    return $true
}

# When dot-sourced, callers invoke Add-DockerToPath themselves.
# When executed directly, apply permanent PATH fix and verify docker.
if ($MyInvocation.InvocationName -ne '.') {
    Add-DockerToPath -Permanent | Out-Null
    Test-DockerCli | Out-Null
    Write-Host "[OK] Docker CLI is ready. Open a new terminal if another app still cannot find docker." -ForegroundColor Green
}
