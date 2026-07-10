/**
 * @file    thread_packet_analyzer.c
 * @brief   Thread packet analyzer — Wireshark filter guide
 * @req     MAT-REQ-020, MAT-REQ-026, MAT-REQ-033
 * @tool    TOOL-013, TOOL-015
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module5/thread_packet_analyzer.h"

#include <stdio.h>

static const thread_packet_filter_t s_thread_filters[] = {
    { "Thread MLE attach", "thread.mle.type == 2",
      "Mesh Link Establishment — attach request/response" },
    { "Thread MLE advertisement", "thread.mle.type == 4",
      "Router advertisement and neighbor discovery" },
    { "IPv6 over Thread", "ipv6 && thread",
      "IPv6 datagrams routed on Thread mesh" },
    { "Thread 802.15.4", "wpan",
      "802.15.4 MAC frames (OpenThread radio)" },
    { "CoAP on Thread", "coap && thread",
      "CoAP application payloads over Thread" },
    { "Matter over Thread", "udp.port == 5540 && thread",
      "Matter operational UDP on Thread IPv6" },
    { "ICMPv6 ping", "icmpv6.type == 128 || icmpv6.type == 129",
      "Thread network diagnostic ping (MAT-REQ-026)" },
    { "OTBR backbone", "eth.addr && ipv6",
      "Border router Wi-Fi/Ethernet backbone traffic" },
};

const thread_packet_filter_t *thread_packet_analyzer_get_filters(size_t *count)
{
    if (count != NULL) {
        *count = sizeof(s_thread_filters) / sizeof(s_thread_filters[0]);
    }
    return s_thread_filters;
}

void thread_packet_analyzer_print_guide(void)
{
    size_t n = 0U;
    const thread_packet_filter_t *filters = thread_packet_analyzer_get_filters(&n);

    printf("\n=== Thread Packet Analyzer (Wireshark Filters) ===\n");
    printf("  Tool: Wireshark (TOOL-013) + OpenThread CLI (TOOL-015)\n");
    printf("  Python: python tools/module1_wireshark_demo.py --demo\n\n");

    for (size_t i = 0U; i < n; ++i) {
        printf("  [%zu] %s\n", i + 1U, filters[i].name);
        printf("       Filter: %s\n", filters[i].filter_expr);
        printf("       Purpose: %s\n", filters[i].purpose);
    }
}

void thread_packet_analyzer_print_sample_capture(void)
{
    printf("\n=== Sample Thread Capture Walkthrough ===\n");
    printf("  Frame 12  | wpan > thread.mle  | MLE Parent Request (attach)\n");
    printf("  Frame 28  | thread > ipv6      | Mesh-local IPv6 unicast\n");
    printf("  Frame 45  | ipv6 > udp:5540    | Matter CASE Sigma1\n");
    printf("  Frame 67  | icmpv6             | Ping reply RTT=14 ms\n");
    printf("  Frame 89  | eth0 > ipv6        | OTBR backbone routing\n");
}
