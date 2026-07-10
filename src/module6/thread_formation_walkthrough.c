/**
 * @file    thread_formation_walkthrough.c
 * @brief   Network formation walkthrough implementation
 * @req     MAT-REQ-020, MAT-REQ-024, MAT-REQ-025
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module6/thread_formation_walkthrough.h"

#include <stdio.h>

void thread_formation_print_network_creation(void)
{
    printf("\n=== Thread Network Creation ===\n");
    printf("  1. Configure PAN ID, channel, network key, mesh name\n");
    printf("  2. Form network partition (Leader elected via MLE)\n");
    printf("  3. Start OpenThread stack — thread_network_init/start\n");
    printf("  4. OTBR attaches as Router + border to backbone\n");
}

void thread_formation_print_device_joining(void)
{
    printf("\n=== Device Joining (MLE Attach) ===\n");
    printf("  1. Device scans for Thread network (PAN ID + channel)\n");
    printf("  2. MLE Parent Request / Parent Response exchange\n");
    printf("  3. Device receives mesh-local IPv6 address\n");
    printf("  4. Matter device commissions over BLE, operates over Thread\n");
}

void thread_formation_print_communication_model(void)
{
    printf("\n=== Unicast & Multicast Communication ===\n");
    printf("  Unicast   — fd00::/64 mesh-local to specific device\n");
    printf("  Multicast — ff02::fd All Thread Nodes, ff03::fc Realm-Local\n");
    printf("  Matter    — UDP port 5540 over IPv6 (unicast operational)\n");
    printf("  Diagnostics — ICMPv6 ping, OpenThread CLI state/ping\n");
}

void thread_formation_print_cloud_lab_setup(void)
{
    printf("\n=== Cloud / Virtual Hardware Lab (no physical boards) ===\n");
    printf("  Cloud simulator :8080 — virtual ESP32 / nRF Thread devices\n");
    printf("  OTBR sim        — thread_otbr.c (Raspberry Pi training stub)\n");
    printf("  OpenThread CLI  — thread_openthread_cli.c command replay\n");
    printf("  Wireshark       — thread.mle, ipv6 && thread filters\n");
    printf("  NVIDIA / AWS/GCP — optional cloud deploy (see CLOUD_DEPLOYMENT.md)\n");
}
