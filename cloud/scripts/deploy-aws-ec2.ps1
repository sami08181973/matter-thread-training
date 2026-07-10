# =============================================================================
# Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
# =============================================================================

# =============================================================================
# AWS EC2 quick-deploy (single VM + Docker Compose) — simplest training path
# =============================================================================
param(
    [string]$Region = "us-east-1",
    [string]$InstanceType = "t3.small",
    [string]$KeyName = ""
)

$ErrorActionPreference = "Stop"

if (-not $KeyName) {
    Write-Host "Usage: .\deploy-aws-ec2.ps1 -KeyName your-ec2-keypair" -ForegroundColor Yellow
    exit 1
}

$UserData = @'
#!/bin/bash
yum update -y
yum install -y docker git
systemctl start docker
systemctl enable docker
usermod -aG docker ec2-user
curl -L "https://github.com/docker/compose/releases/latest/download/docker-compose-$(uname -s)-$(uname -m)" -o /usr/local/bin/docker-compose
chmod +x /usr/local/bin/docker-compose
'@

Write-Host "Launching EC2 instance with Docker (Amazon Linux 2023)..." -ForegroundColor Cyan
Write-Host "After instance starts, SSH in and run:"
Write-Host "  git clone <your-repo> && cd matter-thread-training/cloud"
Write-Host "  docker compose up --build"
Write-Host ""
Write-Host "Or use deploy-aws.sh for ECS Fargate (recommended for production labs)."
