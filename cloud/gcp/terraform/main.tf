# =============================================================================
# Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
# =============================================================================

# =============================================================================
# GCP Cloud Run — Matter/Thread Cloud Lab (no physical hardware)
# =============================================================================
# Prerequisites: gcloud auth login, enable run.googleapis.com
# Deploy: cd cloud/gcp/terraform && terraform init && terraform apply
# =============================================================================

terraform {
  required_version = ">= 1.5.0"
  required_providers {
    google = {
      source  = "hashicorp/google"
      version = "~> 5.0"
    }
  }
}

provider "google" {
  project = var.gcp_project_id
  region  = var.gcp_region
}

variable "gcp_project_id" {
  description = "GCP project ID"
  type        = string
}

variable "gcp_region" {
  type    = string
  default = "us-central1"
}

variable "project_name" {
  type    = string
  default = "mtt-cloud-lab"
}

variable "simulator_image" {
  description = "Container image in Artifact Registry or gcr.io"
  type        = string
  default     = "us-central1-docker.pkg.dev/PROJECT/mtt/simulator:latest"
}

# ---------------------------------------------------------------------------
# Artifact Registry (optional — push images here before apply)
# ---------------------------------------------------------------------------

resource "google_artifact_registry_repository" "mtt" {
  location      = var.gcp_region
  repository_id = "mtt"
  description   = "Matter/Thread training lab containers"
  format        = "DOCKER"
}

# ---------------------------------------------------------------------------
# Cloud Run — Virtual Hardware Simulator
# ---------------------------------------------------------------------------

resource "google_cloud_run_v2_service" "simulator" {
  name     = "${var.project_name}-simulator"
  location = var.gcp_region
  ingress  = "INGRESS_TRAFFIC_ALL"

  template {
    containers {
      image = var.simulator_image
      ports {
        container_port = 8080
      }
      env {
        name  = "MTT_CLOUD_PROVIDER"
        value = "gcp"
      }
      env {
        name  = "PORT"
        value = "8080"
      }
      resources {
        limits = {
          cpu    = "1"
          memory = "512Mi"
        }
      }
      startup_probe {
        http_get {
          path = "/health"
          port = 8080
        }
        initial_delay_seconds = 5
        period_seconds        = 10
        failure_threshold     = 3
      }
    }
    scaling {
      min_instance_count = 0
      max_instance_count = 3
    }
  }
}

resource "google_cloud_run_v2_service_iam_member" "simulator_public" {
  name     = google_cloud_run_v2_service.simulator.name
  location = var.gcp_region
  role     = "roles/run.invoker"
  member   = "allUsers"
}

# ---------------------------------------------------------------------------
# Outputs
# ---------------------------------------------------------------------------

output "simulator_url" {
  description = "GCP Cloud Run URL for virtual hardware simulator"
  value       = google_cloud_run_v2_service.simulator.uri
}

output "health_check_url" {
  value = "${google_cloud_run_v2_service.simulator.uri}/health"
}

output "env_config" {
  value = <<-EOT
    MTT_CLOUD_PROVIDER=gcp
    MTT_CLOUD_HOST=${replace(google_cloud_run_v2_service.simulator.uri, "https://", "")}
    MTT_CLOUD_PORT=443
    MTT_DEVICE_ID=virtual-esp32-001
  EOT
}
