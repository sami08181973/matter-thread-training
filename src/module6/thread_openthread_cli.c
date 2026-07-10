/**
 * @file    thread_openthread_cli.c
 * @brief   OpenThread CLI simulation for cloud lab
 * @req     MAT-REQ-026
 * @tool    TOOL-015
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module6/thread_openthread_cli.h"

#include "thread/thread_network.h"

#include <stdio.h>

void thread_openthread_cli_print_commands(void)
{
    printf("\n=== OpenThread CLI Reference (TOOL-015) ===\n");
    printf("  networkname %s     — set Thread network name\n", THREAD_IOT_NETWORK_NAME);
    printf("  panid 0x1177              — set PAN ID\n");
    printf("  channel 22                — set 802.15.4 channel\n");
    printf("  ifconfig up               — bring up Thread interface\n");
    printf("  thread start              — attach / form partition\n");
    printf("  state                     — show role (leader/router/child)\n");
    printf("  ipaddr                    — list IPv6 addresses\n");
    printf("  ping fd00::50             — ICMPv6 diagnostic ping\n");
    printf("  networkdiagnostic get     — MLE / routing diagnostics\n");
}

mtt_status_t thread_openthread_cli_simulate_session(const thread_network_formation_t *form)
{
    thread_device_status_t status;

    if (form == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    printf("\n=== OpenThread CLI Session (simulated) ===\n");
    printf("> networkname %s\n", form->network.network_name);
    printf("Done\n");
    printf("> panid 0x%04X\n", form->network.pan_id);
    printf("Done\n");
    printf("> thread start\n");
    printf("Done\n");

    if (thread_network_get_status(&status) == MTT_OK) {
        printf("> state\n");
        printf("%d\n", (int)status.role);
        printf("> ipaddr\n");
        printf("fd00:0:0:0:0:0:0:%x\n", status.ipv6_addr[15]);
    }

    printf("> ping fd00::50\n");
    {
        uint8_t dest[THREAD_IPV6_ADDR_LEN] = { 0xFD, 0 };
        uint32_t rtt = 0U;
        dest[15] = 0x50U;
        if (thread_network_diag_ping(dest, &rtt) == MTT_OK) {
            printf("%u ms\n", (unsigned)rtt);
        }
    }

    printf("[OK] OpenThread CLI simulation complete\n");
    return MTT_OK;
}
