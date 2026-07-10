/**
 * @file    thread_otbr.h
 * @brief   OpenThread Border Router (OTBR) configuration for cloud lab
 * @req     MAT-REQ-024, MAT-REQ-025
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#ifndef THREAD_OTBR_H
#define THREAD_OTBR_H

#include "thread/thread_network.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    const char *backbone_if;      /**< e.g. "eth0" on Raspberry Pi (TOOL-018) */
    const char *thread_if;        /**< e.g. "wpan0" */
    bool        nat64_enabled;
    bool        dns_sd_enabled;
} thread_otbr_config_t;

mtt_status_t thread_otbr_init(const thread_otbr_config_t *cfg);
mtt_status_t thread_otbr_start(void);
mtt_status_t thread_otbr_stop(void);
mtt_status_t thread_otbr_attach_device(const uint8_t *device_eui64);
mtt_status_t thread_otbr_route_to_ipv6(const uint8_t *thread_dest, const uint8_t *payload, size_t len);

#ifdef __cplusplus
}
#endif

#endif /* THREAD_OTBR_H */
