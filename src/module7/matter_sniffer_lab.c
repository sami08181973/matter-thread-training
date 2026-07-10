/**
 * @file    matter_sniffer_lab.c
 * @brief   Wireshark & OpenThread sniffer lab
 * @req     MAT-REQ-033, MAT-REQ-032
 * @tool    TOOL-013, TOOL-015
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module7/matter_sniffer_lab.h"

#include <stdio.h>

void matter_sniffer_print_wireshark_filters(void)
{
    printf("\n=== Wireshark Filters (MAT-REQ-033) ===\n");
    printf("  Matter operational : udp.port == 5540\n");
    printf("  BLE commissioning  : btle\n");
    printf("  Thread MLE         : thread.mle\n");
    printf("  IPv6 + Thread      : ipv6 && thread\n");
    printf("  CASE handshake     : udp.port == 5540 && frame contains \"CASE\"\n");
    printf("  Python demo        : python tools/module1_wireshark_demo.py --demo\n");
}

void matter_sniffer_print_openthread_sniffer(void)
{
    printf("\n=== OpenThread Sniffer (TOOL-015) ===\n");
    printf("  Physical: nRF52840 DK in sniffer mode + Wireshark extcap\n");
    printf("  Cloud lab: capture replay from cloud simulator logs\n");
    printf("  ot-cli> scan — observe beacons and MLE advertisements\n");
    printf("  Filter wpan — 802.15.4 MAC frames in Wireshark\n");
}

void matter_sniffer_print_cloud_capture_guide(void)
{
    printf("\n=== Cloud / Virtual Hardware Capture (no boards) ===\n");
    printf("  1. Start cloud stack: cloud/scripts/run-kafka.ps1 -Detached\n");
    printf("  2. Health check: curl http://localhost:8080/health\n");
    printf("  3. Run lab: mtt_module7_lab.exe\n");
    printf("  4. Analyze with Wireshark display filters above\n");
    printf("  5. Optional: NVIDIA/cloud GPU deploy — docs/CLOUD_DEPLOYMENT.md\n");
}
