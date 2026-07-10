/**
 * @file    thread_formation_types.h
 * @brief   Thread network formation types — creation, join, addressing
 * @req     MAT-REQ-020, MAT-REQ-021, MAT-REQ-023, MAT-REQ-025
 * @module  Module 6 — Thread Network Formation & Communication
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef THREAD_FORMATION_TYPES_H
#define THREAD_FORMATION_TYPES_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#include "thread/thread_network.h"

#ifdef __cplusplus
extern "C" {
#endif

#define THREAD_IOT_NETWORK_NAME       "MatterIoT-Mesh"
#define THREAD_IOT_PAN_ID             0x1177U
#define THREAD_MATTER_UDP_PORT        5540U
#define THREAD_MAX_IOT_DEVICES        8U

typedef enum {
    THREAD_ADDR_MESH_LOCAL   = 0,
    THREAD_ADDR_LINK_LOCAL   = 1,
    THREAD_ADDR_REALM_LOCAL  = 2,
    THREAD_ADDR_MULTICAST    = 3
} thread_ipv6_scope_t;

typedef struct {
    const char *device_name;
    uint8_t     eui64[8];
    thread_device_role_t role;
    uint16_t    matter_endpoint;
} thread_matter_device_join_t;

#ifdef __cplusplus
}
#endif

#endif /* THREAD_FORMATION_TYPES_H */
