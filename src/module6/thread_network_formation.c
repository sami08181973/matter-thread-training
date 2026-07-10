/**
 * @file    thread_network_formation.c
 * @brief   Thread network creation and device joining
 * @req     MAT-REQ-020, MAT-REQ-023
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module6/thread_network_formation.h"
#include "module6/thread_ipv6_addressing.h"

#include "thread/thread_network.h"

#include <stdio.h>
#include <string.h>

mtt_status_t thread_network_formation_create(thread_network_formation_t *form)
{
    if (form == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    memset(form, 0, sizeof(*form));
    (void)strncpy(form->network.network_name, THREAD_IOT_NETWORK_NAME,
                  THREAD_NETWORK_NAME_LEN);
    form->network.pan_id  = THREAD_IOT_PAN_ID;
    form->network.channel = 22U;
    memset(form->network.network_key, 0xCD, THREAD_NETWORK_KEY_LEN);
    form->network.mesh_local_prefix = 0xFD00U;

    return MTT_OK;
}

mtt_status_t thread_network_formation_start(thread_network_formation_t *form)
{
    mtt_status_t st;

    if (form == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    st = thread_network_init(&form->network);
    if (st != MTT_OK) {
        return st;
    }

    st = thread_network_start();
    if (st != MTT_OK) {
        return st;
    }

    (void)thread_network_set_role(THREAD_ROLE_LEADER);
    form->created  = true;
    form->running  = true;

    printf("[M6] Thread network '%s' formed — PAN 0x%04X ch=%u\n",
           form->network.network_name, form->network.pan_id, form->network.channel);
    return MTT_OK;
}

mtt_status_t thread_network_formation_join_device(thread_network_formation_t *form,
                                                  const thread_matter_device_join_t *device)
{
    mtt_status_t st;

    if (form == NULL || device == NULL || !form->running) {
        return MTT_ERR_INVALID_ARG;
    }

    st = thread_network_join_device(device->eui64, device->role);
    if (st != MTT_OK) {
        return st;
    }

    form->joined_devices = thread_network_get_joined_count();
    printf("[M6] Joined '%s' (Matter ep=%u) — total devices=%zu\n",
           device->device_name, (unsigned)device->matter_endpoint,
           form->joined_devices);
    return MTT_OK;
}

void thread_network_formation_print_status(const thread_network_formation_t *form)
{
    thread_device_status_t status;
    char addr[48];

    if (form == NULL) {
        return;
    }

    printf("\n=== Thread Network Status ===\n");
    printf("  Network : %s\n", form->network.network_name);
    printf("  PAN     : 0x%04X | Channel: %u\n",
           form->network.pan_id, form->network.channel);
    printf("  Running : %s | Joined devices: %zu\n",
           form->running ? "yes" : "no", form->joined_devices);

    if (thread_network_get_status(&status) == MTT_OK) {
        thread_ipv6_format(status.ipv6_addr, addr, sizeof(addr));
        printf("  Local   : role=%d IPv6=%s RSSI=%d dBm\n",
               (int)status.role, addr, (int)status.rssi_dbm);
    }
}
