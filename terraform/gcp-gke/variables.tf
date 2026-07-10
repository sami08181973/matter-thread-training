variable "gcp_project_id" {
  description = "GCP project ID"
  type        = string
}

variable "gcp_region" {
  type    = string
  default = "us-central1"
}

variable "cluster_name" {
  type    = string
  default = "mtt-training-gke"
}

variable "node_count" {
  type    = number
  default = 2
}
