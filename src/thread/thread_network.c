/**
 * @file    thread_network.c
 * @brief   Thread mesh network simulation for cloud virtual hardware lab
 * @req     MAT-REQ-019..023, MAT-REQ-025, MAT-REQ-026
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#include "thread/thread_network.h"
#include "diagnostics/matter_diagnostics.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

static struct {
    bool                    initialized;
    bool                    running;
    thread_network_config_t cfg;
    thread_device_status_t  status;
    thread_joined_device_t  joined[THREAD_MAX_JOINED_DEVICES];
    size_t                  joined_count;
    uint32_t                tx_count;
    uint32_t                rx_count;
    uint32_t                mcast_count;
} s_thread;

/**
 * @brief   Apply Thread device role and update operational parameters
 *
 * @param[in] role  Target Thread role (Leader/Router/REED/End Device)
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-022
 */
static mtt_status_t thread_apply_role(thread_device_role_t role)
{
    s_thread.status.role = role;

    switch (role) {
    case THREAD_ROLE_LEADER:
        s_thread.status.child_count = 4U;
        break;
    case THREAD_ROLE_ROUTER:
    case THREAD_ROLE_REED:
        s_thread.status.child_count = 2U;
        break;
    case THREAD_ROLE_END_DEVICE:
        s_thread.status.child_count = 0U;
        break;
    default:
        s_thread.status.child_count = 0U;
        break;
    }

    MTT_LOG(MTT_LOG_INFO, "MAT-REQ-022", "Thread role set to %d", (int)role);
    return MTT_OK;
}

/**
 * @brief   Initialize Thread network stack with mesh configuration
 *
 * @param[in] cfg  Network name, PAN ID, channel, network key, IPv6 prefix
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-020, MAT-REQ-023
 */
mtt_status_t thread_network_init(const thread_network_config_t *cfg)
{
    if (cfg == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    memset(&s_thread, 0, sizeof(s_thread));
    s_thread.cfg         = *cfg;
    s_thread.initialized = true;
    s_thread.status.rssi_dbm     = -55;
    s_thread.status.link_quality = 3U;

    /* Simulated mesh-local IPv6 address (fd00::/64 prefix) */
    s_thread.status.ipv6_addr[0] = 0xFDU;
    s_thread.status.ipv6_addr[1] = 0x00U;
    s_thread.status.ipv6_addr[15] = 0x01U;

    MTT_LOG(MTT_LOG_INFO, "MAT-REQ-023", "Thread network '%s' initialized (ch=%u pan=0x%04X)",
            cfg->network_name, cfg->channel, cfg->pan_id);
    return MTT_OK;
}

/**
 * @brief   Start Thread mesh networking (attach to network)
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-020, MAT-REQ-025
 */
mtt_status_t thread_network_start(void)
{
    if (!s_thread.initialized) {
        return MTT_ERR_NOT_INIT;
    }

    s_thread.running = true;
    (void)thread_apply_role(THREAD_ROLE_END_DEVICE);
    MTT_LOG(MTT_LOG_INFO, "MAT-REQ-025", "Thread network started — IPv6 over Thread active");
    return MTT_OK;
}

/**
 * @brief   Stop Thread mesh networking
 *
 * @return  MTT_OK on success
 */
mtt_status_t thread_network_stop(void)
{
    s_thread.running = false;
    s_thread.status.role = THREAD_ROLE_DISABLED;
    return MTT_OK;
}

/**
 * @brief   Configure local Thread device role
 *
 * @param[in] role  Leader, Router, REED, or End Device
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-022
 */
mtt_status_t thread_network_set_role(thread_device_role_t role)
{
    if (!s_thread.initialized) {
        return MTT_ERR_NOT_INIT;
    }
    return thread_apply_role(role);
}

/**
 * @brief   Get current Thread device status and IPv6 addressing
 *
 * @param[out] status  Device role, IPv6 address, RSSI, link quality
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-021, MAT-REQ-026
 */
mtt_status_t thread_network_get_status(thread_device_status_t *status)
{
    if (!s_thread.initialized || status == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    *status = s_thread.status;
    return MTT_OK;
}

/**
 * @brief   Join a device to the active Thread network partition
 *
 * @param[in] eui64  8-byte IEEE EUI-64 of joining device
 * @param[in] role   Thread role after attach (MLE)
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-020, MAT-REQ-023
 */
mtt_status_t thread_network_join_device(const uint8_t *eui64, thread_device_role_t role)
{
    if (!s_thread.running || eui64 == NULL ||
        s_thread.joined_count >= THREAD_MAX_JOINED_DEVICES) {
        return MTT_ERR_INVALID_ARG;
    }

    thread_joined_device_t *dev = &s_thread.joined[s_thread.joined_count];
    memset(dev, 0, sizeof(*dev));
    memcpy(dev->eui64, eui64, 8U);
    dev->role   = role;
    dev->active = true;

    dev->ipv6[0]  = 0xFDU;
    dev->ipv6[1]  = 0x00U;
    dev->ipv6[15] = (uint8_t)(0x10U + s_thread.joined_count);

    s_thread.joined_count++;

    MTT_LOG(MTT_LOG_INFO, "MAT-REQ-023",
            "Device joined Thread network (role=%d total=%u)",
            (int)role, (unsigned)s_thread.joined_count);
    return MTT_OK;
}

/**
 * @brief   Get count of devices joined to network
 *
 * @return  Number of joined devices
 */
size_t thread_network_get_joined_count(void)
{
    return s_thread.joined_count;
}

/**
 * @brief   Send IPv6 datagram over Thread mesh to destination
 *
 * @param[in] dest_ipv6  16-byte IPv6 destination address
 * @param[in] data       Payload bytes
 * @param[in] len        Payload length
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-021, MAT-REQ-025
 */
mtt_status_t thread_network_send(const uint8_t *dest_ipv6, const uint8_t *data, size_t len)
{
    if (!s_thread.running || dest_ipv6 == NULL || data == NULL || len == 0U) {
        return MTT_ERR_INVALID_ARG;
    }

    ++s_thread.tx_count;
    MTT_LOG(MTT_LOG_DEBUG, "MAT-REQ-025", "Thread TX %u bytes to fd%02x::...%02x",
            (unsigned)len, dest_ipv6[0], dest_ipv6[15]);
    return MTT_OK;
}

/**
 * @brief   Send IPv6 multicast datagram on Thread mesh
 *
 * @param[in] group_ipv6  16-byte multicast group address (e.g. ff02::fd)
 * @param[in] data        Payload bytes
 * @param[in] len         Payload length
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-021, MAT-REQ-025
 */
mtt_status_t thread_network_send_multicast(const uint8_t *group_ipv6,
                                           const uint8_t *data, size_t len)
{
    if (!s_thread.running || group_ipv6 == NULL || data == NULL || len == 0U) {
        return MTT_ERR_INVALID_ARG;
    }

    ++s_thread.mcast_count;
    ++s_thread.tx_count;
    MTT_LOG(MTT_LOG_INFO, "MAT-REQ-025",
            "Thread multicast TX %u bytes to ff%02x::...%02x (receivers=%u)",
            (unsigned)len, group_ipv6[1], group_ipv6[15],
            (unsigned)s_thread.joined_count);
    return MTT_OK;
}

/**
 * @brief   Perform Thread network diagnostic ping (ICMPv6 echo)
 *
 * @param[in]  dest_ipv6  Destination IPv6 address
 * @param[out] rtt_ms     Round-trip time in milliseconds
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-026
 */
mtt_status_t thread_network_diag_ping(const uint8_t *dest_ipv6, uint32_t *rtt_ms)
{
    if (!s_thread.running || dest_ipv6 == NULL || rtt_ms == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    *rtt_ms = 12U + (uint32_t)(time(NULL) % 20U);
    ++s_thread.rx_count;
    MTT_LOG(MTT_LOG_INFO, "MAT-REQ-026", "Thread ping RTT=%u ms", *rtt_ms);
    return MTT_OK;
}

/**
 * @brief   Get Thread TX/RX packet counters for diagnostics
 *
 * @param[out] tx_count  Transmitted packets (unicast + multicast)
 * @param[out] rx_count  Received / ping responses
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-026
 */
mtt_status_t thread_network_get_packet_counts(uint32_t *tx_count, uint32_t *rx_count)
{
    if (tx_count == NULL || rx_count == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    *tx_count = s_thread.tx_count;
    *rx_count = s_thread.rx_count;
    return MTT_OK;
}
