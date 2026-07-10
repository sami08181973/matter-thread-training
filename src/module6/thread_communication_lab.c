/**
 * @file    thread_communication_lab.c
 * @brief   Unicast and multicast communication lab
 * @req     MAT-REQ-025
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module6/thread_communication_lab.h"
#include "module6/thread_ipv6_addressing.h"

#include "thread/thread_network.h"

#include <stdio.h>
#include <string.h>

mtt_status_t thread_communication_lab_run(const thread_network_formation_t *form)
{
    uint8_t dest[THREAD_IPV6_ADDR_LEN];
    uint8_t mcast[THREAD_IPV6_ADDR_LEN];
    uint32_t rtt = 0U;
    const uint8_t matter_payload[] = "MATTER_UDP_5540_INVOKE_ON";
    const uint8_t mcast_payload[]  = "THREAD_MCAST_DISCOVERY";
    mtt_status_t st;

    if (form == NULL || !form->running) {
        return MTT_ERR_INVALID_ARG;
    }

    printf("\n=== Unicast & Multicast Communication Lab ===\n");

    st = thread_ipv6_build_mesh_local(0x50U, dest);
    if (st != MTT_OK) {
        return st;
    }

    st = thread_network_send(dest, matter_payload, sizeof(matter_payload) - 1U);
    if (st != MTT_OK) {
        return st;
    }
    printf("[OK] Unicast Matter UDP payload to fd00::50 (%zu bytes, port %u)\n",
           sizeof(matter_payload) - 1U, (unsigned)THREAD_MATTER_UDP_PORT);

    st = thread_network_diag_ping(dest, &rtt);
    if (st != MTT_OK) {
        return st;
    }
    printf("[OK] ICMPv6 ping fd00::50 RTT=%u ms\n", (unsigned)rtt);

    st = thread_ipv6_build_multicast_all_nodes(mcast);
    if (st != MTT_OK) {
        return st;
    }

    st = thread_network_send_multicast(mcast, mcast_payload, sizeof(mcast_payload) - 1U);
    if (st != MTT_OK) {
        return st;
    }
    printf("[OK] Multicast ff02::fd to %zu Thread nodes (%zu bytes)\n",
           form->joined_devices, sizeof(mcast_payload) - 1U);

    printf("[OK] Communication lab — unicast + multicast complete\n");
    return MTT_OK;
}
