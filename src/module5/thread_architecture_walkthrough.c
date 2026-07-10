/**
 * @file    thread_architecture_walkthrough.c
 * @brief   Thread architecture walkthrough implementation
 * @req     MAT-REQ-019, MAT-REQ-024
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module5/thread_architecture_walkthrough.h"

#include <stdio.h>

void thread_architecture_print_overview(void)
{
    printf("\n=== Thread Protocol Overview ===\n");
    printf("  Thread is an IPv6-based low-power mesh (IEEE 802.15.4, 2.4 GHz)\n");
    printf("  Self-healing mesh — devices route around failed nodes\n");
    printf("  Matter-over-Thread uses Thread as operational IPv6 transport\n");
    printf("  OpenThread — open-source Thread stack (Google/Nordic/Espressif)\n");
}

void thread_architecture_print_ipv6_mesh(void)
{
    printf("\n=== IPv6 Mesh Networking ===\n");
    printf("  Mesh-Local prefix: fd00::/64 (ULA) per Thread network\n");
    printf("  Routing: 6LoWPAN compression + MLE (Mesh Link Establishment)\n");
    printf("  Each device gets mesh-local IPv6 address\n");
    printf("  Border router (OTBR) connects Thread mesh to Wi-Fi/Ethernet WAN\n");
}

void thread_architecture_print_roles(void)
{
    printf("\n=== Thread Device Roles (MAT-REQ-022) ===\n");
    printf("  Leader   — manages partition, assigns router IDs, one per partition\n");
    printf("  Router   — forwards packets, maintains routing table, serves children\n");
    printf("  REED     — Router-Eligible End Device (can promote to Router)\n");
    printf("  End Device — sleepy host, minimal routing, lowest power\n");
}

void thread_architecture_print_otbr(void)
{
    printf("\n=== OpenThread Border Router (OTBR) ===\n");
    printf("  Runs on Raspberry Pi / gateway (eth0 + wpan0)\n");
    printf("  Routes IPv6 between Thread mesh and backbone (Wi-Fi/Ethernet)\n");
    printf("  NAT64 / DNS-SD for Matter commissioner discovery\n");
    printf("  Cloud lab: thread_otbr.c simulates Pi OTBR (TOOL-005, TOOL-018)\n");
}

void thread_architecture_print_openthread_stack(void)
{
    printf("\n=== OpenThread Stack Layers ===\n");
    printf("  Application  — Matter / CoAP / UDP\n");
    printf("  IPv6         — mesh-local and global routing\n");
    printf("  6LoWPAN      — IPv6 over 802.15.4\n");
    printf("  MLE          — mesh link establishment, neighbor discovery\n");
    printf("  MAC / PHY    — IEEE 802.15.4 radio\n");
}
