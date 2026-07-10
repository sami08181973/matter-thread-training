/**
 * @file    capstone_walkthrough.c
 * @brief   Capstone project walkthrough
 * @req     MAT-REQ-035, MAT-REQ-037
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module8/capstone_walkthrough.h"

#include <stdio.h>

void capstone_print_project_overview(void)
{
    printf("\n=== Capstone: Matter-over-Thread Smart Home (MAT-REQ-037) ===\n");
    printf("  Goal: Production-ready smart home automation system\n");
    printf("  Devices: Smart Light, Smart Plug, Environmental Sensor\n");
    printf("  Network: Thread mesh + Raspberry Pi OTBR\n");
    printf("  Control: Matter Controller (CHIP Tool / mobile app)\n");
    printf("  Platforms: ESP32 / nRF52 (physical) or cloud virtual hardware\n");
}

void capstone_print_integration_layers(void)
{
    printf("\n=== Integration Layers ===\n");
    printf("  L1 Application   — capstone_smart_home, capstone_controller\n");
    printf("  L2 Matter SDK    — data model, clusters, interaction, commissioning\n");
    printf("  L3 Security      — PASE/CASE, certificates (Module 7)\n");
    printf("  L4 Thread        — mesh, OTBR, IPv6 (Modules 5–6)\n");
    printf("  L5 Virtual HW    — GPIO, sensor, actuator (cloud simulator)\n");
}

void capstone_print_testing_strategy(void)
{
    printf("\n=== Testing & Validation Strategy ===\n");
    printf("  Unit tests     — test_module8_capstone.c (3 cases)\n");
    printf("  E2E validation — capstone_e2e_validate() (MAT-REQ-036)\n");
    printf("  Interop demo   — capstone_interop_validate() (MAT-REQ-038)\n");
    printf("  Packet capture — Wireshark udp.port==5540, thread.mle\n");
    printf("  Reference app  — mtt_reference_app (parallel MAT-REQ-037 path)\n");
}

void capstone_print_cloud_lab_guide(void)
{
    printf("\n=== Cloud / Virtual Hardware Lab (no boards) ===\n");
    printf("  1. cloud/scripts/run-kafka.ps1 -Detached\n");
    printf("  2. curl http://localhost:8080/health\n");
    printf("  3. mtt_module8_lab.exe  (or mtt_reference_app)\n");
    printf("  4. Optional: AWS/GCP/NVIDIA deploy — docs/CLOUD_DEPLOYMENT.md\n");
    printf("  5. CHIP Tool: chip-tool onoff on <node-id> 1 1\n");
}
