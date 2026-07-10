/**
 * @file    thread_network.h
 * @brief   Thread mesh networking configuration and role management
 * @req     MAT-REQ-019, MAT-REQ-020, MAT-REQ-021, MAT-REQ-022, MAT-REQ-023
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#ifndef THREAD_NETWORK_H
#define THREAD_NETWORK_H

#include <stdint.h>
#include <stddef.h>
#include "mtt_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define THREAD_NETWORK_NAME_LEN   16U
#define THREAD_EXTENDED_PAN_ID    8U
#define THREAD_NETWORK_KEY_LEN    16U
#define THREAD_IPV6_ADDR_LEN      16U

typedef enum {
    THREAD_ROLE_DISABLED   = 0,
    THREAD_ROLE_LEADER,
    THREAD_ROLE_ROUTER,
    THREAD_ROLE_REED,
    THREAD_ROLE_END_DEVICE
} thread_device_role_t;

typedef struct {
    char     network_name[THREAD_NETWORK_NAME_LEN + 1U];
    uint8_t  extended_pan_id[THREAD_EXTENDED_PAN_ID];
    uint16_t pan_id;
    uint8_t  network_key[THREAD_NETWORK_KEY_LEN];
    uint8_t  channel;
    uint16_t mesh_local_prefix;   /**< IPv6 ULA prefix (simplified) */
} thread_network_config_t;

typedef struct {
    thread_device_role_t role;
    uint8_t              ipv6_addr[THREAD_IPV6_ADDR_LEN];
    int8_t               rssi_dbm;
    uint8_t              link_quality;
    uint16_t             child_count;
} thread_device_status_t;

mtt_status_t thread_network_init(const thread_network_config_t *cfg);
mtt_status_t thread_network_start(void);
mtt_status_t thread_network_stop(void);
mtt_status_t thread_network_set_role(thread_device_role_t role);
mtt_status_t thread_network_get_status(thread_device_status_t *status);
mtt_status_t thread_network_send(const uint8_t *dest_ipv6, const uint8_t *data, size_t len);
mtt_status_t thread_network_diag_ping(const uint8_t *dest_ipv6, uint32_t *rtt_ms);

#ifdef __cplusplus
}
#endif

#endif /* THREAD_NETWORK_H */
