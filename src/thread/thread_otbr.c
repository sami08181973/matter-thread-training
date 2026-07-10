/**
 * @file    thread_otbr.c
 * @brief   OpenThread Border Router configuration (cloud Raspberry Pi simulator)
 * @req     MAT-REQ-024, MAT-REQ-025
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#include "thread/thread_otbr.h"
#include "diagnostics/matter_diagnostics.h"

#include <string.h>

static struct {
    bool                 initialized;
    bool                 running;
    thread_otbr_config_t cfg;
    uint8_t              attached_devices[8][8];
    size_t               attached_count;
} s_otbr;

/**
 * @brief   Initialize OTBR with backbone and Thread interface names
 *
 * @param[in] cfg  OTBR configuration (NAT64, DNS-SD options)
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-024
 */
mtt_status_t thread_otbr_init(const thread_otbr_config_t *cfg)
{
    if (cfg == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    memset(&s_otbr, 0, sizeof(s_otbr));
    s_otbr.cfg          = *cfg;
    s_otbr.initialized  = true;

    MTT_LOG(MTT_LOG_INFO, "MAT-REQ-024",
            "OTBR init backbone=%s thread=%s NAT64=%d",
            cfg->backbone_if, cfg->thread_if, cfg->nat64_enabled);
    return MTT_OK;
}

/**
 * @brief   Start OpenThread Border Router service
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-024
 */
mtt_status_t thread_otbr_start(void)
{
    if (!s_otbr.initialized) {
        return MTT_ERR_NOT_INIT;
    }

    s_otbr.running = true;
    MTT_LOG(MTT_LOG_INFO, "MAT-REQ-024", "OTBR started — Thread/Wi-Fi border routing active");
    return MTT_OK;
}

/**
 * @brief   Stop OpenThread Border Router service
 *
 * @return  MTT_OK on success
 */
mtt_status_t thread_otbr_stop(void)
{
    s_otbr.running = false;
    return MTT_OK;
}

/**
 * @brief   Register a Thread end device with the border router
 *
 * @param[in] device_eui64  8-byte IEEE EUI-64 of Thread device
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-025, MAT-REQ-035
 */
mtt_status_t thread_otbr_attach_device(const uint8_t *device_eui64)
{
    if (!s_otbr.running || device_eui64 == NULL || s_otbr.attached_count >= 8U) {
        return MTT_ERR_INVALID_ARG;
    }

    memcpy(s_otbr.attached_devices[s_otbr.attached_count], device_eui64, 8U);
    ++s_otbr.attached_count;

    MTT_LOG(MTT_LOG_INFO, "MAT-REQ-035", "Device attached to OTBR (total=%u)",
            (unsigned)s_otbr.attached_count);
    return MTT_OK;
}

/**
 * @brief   Route IPv6 packet from backbone to Thread mesh via OTBR
 *
 * @param[in] thread_dest  Thread mesh-local IPv6 destination
 * @param[in] payload      Packet payload
 * @param[in] len          Payload length
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-025, MAT-REQ-036
 */
mtt_status_t thread_otbr_route_to_ipv6(const uint8_t *thread_dest,
                                       const uint8_t *payload, size_t len)
{
    if (!s_otbr.running || thread_dest == NULL || payload == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    return thread_network_send(thread_dest, payload, len);
}
