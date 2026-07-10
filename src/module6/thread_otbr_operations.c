/**
 * @file    thread_otbr_operations.c
 * @brief   Border Router operations lab
 * @req     MAT-REQ-024, MAT-REQ-025
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module6/thread_otbr_operations.h"
#include "module6/thread_ipv6_addressing.h"

#include "thread/thread_otbr.h"

#include <stdio.h>
#include <string.h>

mtt_status_t thread_otbr_operations_lab_run(const thread_network_formation_t *form)
{
    thread_otbr_config_t otbr_cfg = {
        .backbone_if    = "eth0",
        .thread_if      = "wpan0",
        .nat64_enabled  = true,
        .dns_sd_enabled = true,
    };
    uint8_t dest[THREAD_IPV6_ADDR_LEN];
    const uint8_t payload[] = "OTBR_BACKBONE_ROUTE";
    static const uint8_t device_eui[8] = { 0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF };
    mtt_status_t st;

    if (form == NULL || !form->running) {
        return MTT_ERR_INVALID_ARG;
    }

    printf("\n=== Border Router Operations Lab ===\n");
    printf("  Platform: Raspberry Pi OTBR (cloud sim) | backbone=%s thread=%s\n",
           otbr_cfg.backbone_if, otbr_cfg.thread_if);

    st = thread_otbr_init(&otbr_cfg);
    if (st != MTT_OK) {
        return st;
    }

    st = thread_otbr_start();
    if (st != MTT_OK) {
        return st;
    }

    st = thread_otbr_attach_device(device_eui);
    if (st != MTT_OK) {
        return st;
    }
    printf("[OK] OTBR started — NAT64=%s DNS-SD=%s\n",
           otbr_cfg.nat64_enabled ? "on" : "off",
           otbr_cfg.dns_sd_enabled ? "on" : "off");

    st = thread_ipv6_build_mesh_local(0x60U, dest);
    if (st != MTT_OK) {
        return st;
    }

    st = thread_otbr_route_to_ipv6(dest, payload, sizeof(payload) - 1U);
    if (st != MTT_OK) {
        return st;
    }
    printf("[OK] OTBR routed backbone packet to Thread mesh (fd00::60)\n");
    printf("[OK] Border Router lab complete — %zu Matter devices reachable\n",
           form->joined_devices);

    return MTT_OK;
}
