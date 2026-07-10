/**
 * @file    thread_mesh_troubleshoot.c
 * @brief   Thread mesh troubleshooting lab
 * @req     MAT-REQ-026, MAT-REQ-034
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module6/thread_mesh_troubleshoot.h"

#include "thread/thread_network.h"
#include "diagnostics/matter_diagnostics.h"

#include <stdio.h>

void thread_mesh_troubleshoot_print_checklist(void)
{
    printf("\n=== Thread Mesh Troubleshooting Checklist ===\n");
    printf("  [ ] Verify PAN ID and channel match across devices\n");
    printf("  [ ] Confirm network key is identical (commissioning data)\n");
    printf("  [ ] Check Leader/Router attach — ot state / leaderrouter\n");
    printf("  [ ] Ping mesh-local IPv6 — ot ping fd00::...\n");
    printf("  [ ] Inspect MLE in Wireshark — filter: thread.mle\n");
    printf("  [ ] Verify OTBR backbone connectivity (eth0/wlan0)\n");
    printf("  [ ] Cloud VHW health — GET http://localhost:8080/health\n");
}

mtt_status_t thread_mesh_troubleshoot_analyze(const thread_network_formation_t *form)
{
    thread_device_status_t status;
    uint32_t tx = 0U;
    uint32_t rx = 0U;

    if (form == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    printf("\n=== Thread Network Diagnostics ===\n");

    if (!form->running) {
        printf("[FAIL] Network not running — run thread_network_formation_start()\n");
        matter_diag_troubleshoot_commission();
        return MTT_ERR_NOT_INIT;
    }

    if (thread_network_get_status(&status) == MTT_OK) {
        printf("  Role         : %d\n", (int)status.role);
        printf("  Link quality : %u/3\n", (unsigned)status.link_quality);
        printf("  RSSI         : %d dBm\n", (int)status.rssi_dbm);
        printf("  Child count  : %u\n", (unsigned)status.child_count);
    }

    if (thread_network_get_packet_counts(&tx, &rx) == MTT_OK) {
        printf("  TX packets   : %u\n", (unsigned)tx);
        printf("  RX packets   : %u\n", (unsigned)rx);
    }

    printf("  Joined devices: %zu\n", form->joined_devices);

    if (form->joined_devices == 0U) {
        printf("[WARN] No devices joined — run matter_thread_network_connect_devices()\n");
    } else {
        printf("[OK] Thread mesh health check passed\n");
    }

    return MTT_OK;
}
