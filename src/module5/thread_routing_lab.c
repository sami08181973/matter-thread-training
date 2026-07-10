/**
 * @file    thread_routing_lab.c
 * @brief   Thread routing and diagnostics lab
 * @req     MAT-REQ-021, MAT-REQ-025, MAT-REQ-026
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module5/thread_routing_lab.h"

#include "thread/thread_network.h"
#include "thread/thread_otbr.h"
#include "diagnostics/matter_diagnostics.h"

#include <stdio.h>
#include <string.h>

mtt_status_t thread_routing_lab_run(const thread_topology_model_t *topology)
{
    thread_device_status_t status;
    uint32_t rtt_ms = 0U;
    uint8_t dest[THREAD_IPV6_ADDR_LEN];
    const uint8_t payload[] = "Matter-over-Thread ping";
    mtt_status_t st;

    if (topology == NULL || topology->node_count < 2U) {
        return MTT_ERR_INVALID_ARG;
    }

    printf("\n=== Thread Routing Lab ===\n");

    st = thread_network_get_status(&status);
    if (st != MTT_OK) {
        return st;
    }

    printf("[M5] Local role: %s | IPv6: fd00::%02x\n",
           thread_role_display_name(status.role), status.ipv6_addr[15]);

    memcpy(dest, topology->nodes[5].ipv6, sizeof(dest));
    st = thread_network_diag_ping(dest, &rtt_ms);
    if (st != MTT_OK) {
        return st;
    }
    printf("[OK] Ping Light-Office-A (fd00::%02x) RTT=%u ms\n",
           dest[15], (unsigned)rtt_ms);

    st = thread_network_send(dest, payload, sizeof(payload) - 1U);
    if (st != MTT_OK) {
        return st;
    }
    printf("[OK] IPv6 unicast sent over Thread mesh (%zu bytes)\n", sizeof(payload) - 1U);

    if (topology->node_count > 0U) {
        st = thread_otbr_attach_device(topology->nodes[5].eui64);
        if (st == MTT_OK) {
            printf("[OK] End device attached to OTBR for WAN routing\n");
        }
    }

    memcpy(dest, topology->nodes[6].ipv6, sizeof(dest));
    st = thread_otbr_route_to_ipv6(dest, payload, sizeof(payload) - 1U);
    if (st != MTT_OK) {
        return st;
    }
    printf("[OK] OTBR routed packet to Sensor-Lobby via backbone\n");

    printf("[OK] Thread routing lab complete\n");
    return MTT_OK;
}
