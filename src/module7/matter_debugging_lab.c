/**
 * @file    matter_debugging_lab.c
 * @brief   Debugging and diagnostics lab
 * @req     MAT-REQ-032, MAT-REQ-034
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module7/matter_debugging_lab.h"

#include "diagnostics/matter_diagnostics.h"
#include "thread/thread_network.h"

#include <stdio.h>

void matter_debugging_print_techniques(void)
{
    printf("\n=== Matter-Thread Debugging Techniques ===\n");
    printf("  Serial log       — MTT_LOG / matter_diag_log() levels\n");
    printf("  Wireshark        — udp.port==5540, thread.mle, btle (TOOL-013)\n");
    printf("  OpenThread CLI   — state, router table, ping (TOOL-015)\n");
    printf("  OT Sniffer       — 802.15.4 capture via sniffer node / cloud sim\n");
    printf("  Cloud diagnostics— GET /health, Kafka telemetry (MAT-REQ-032)\n");
    printf("  VS Code          — ESP-IDF gdb, Nordic trace\n");
}

mtt_status_t matter_debugging_lab_run(void)
{
    matter_diag_stats_t stats;
    uint32_t tx = 0U;
    uint32_t rx = 0U;

    printf("\n=== Debugging Lab ===\n");

    (void)matter_diag_get_stats(&stats);
    (void)thread_network_get_packet_counts(&tx, &rx);

    matter_diag_dump_network_state();

    printf("[M7] Diagnostic counters — interactions=%u session_errors=%u\n",
           (unsigned)stats.matter_interactions, (unsigned)stats.session_errors);
    printf("[M7] Thread packets — TX=%u RX=%u\n", (unsigned)tx, (unsigned)rx);
    printf("[OK] Debugging lab diagnostics dump complete\n");
    return MTT_OK;
}
