/**
 * @file    thread_fundamentals_types.h
 * @brief   Thread protocol fundamentals — roles, topology, smart building types
 * @req     MAT-REQ-019, MAT-REQ-020, MAT-REQ-022
 * @module  Module 5 — Thread Protocol Fundamentals
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef THREAD_FUNDAMENTALS_TYPES_H
#define THREAD_FUNDAMENTALS_TYPES_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#include "thread/thread_network.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SMART_BUILDING_MAX_NODES     16U
#define SMART_BUILDING_NETWORK_NAME  "SmartBldg-Mesh"

typedef enum {
    SMART_BUILDING_DEVICE_LIGHT   = 0,
    SMART_BUILDING_DEVICE_SENSOR  = 1,
    SMART_BUILDING_DEVICE_PLUG    = 2,
    SMART_BUILDING_DEVICE_HVAC    = 3,
    SMART_BUILDING_DEVICE_OTBR    = 4
} smart_building_device_type_t;

typedef struct {
    uint8_t                    node_id;
    thread_device_role_t       role;
    smart_building_device_type_t device_type;
    char                       name[24];
    uint8_t                    eui64[8];
    uint8_t                    ipv6[THREAD_IPV6_ADDR_LEN];
    int8_t                     parent_id;
    bool                       online;
} thread_topology_node_t;

const char *thread_role_display_name(thread_device_role_t role);
const char *smart_building_device_name(smart_building_device_type_t type);

#ifdef __cplusplus
}
#endif

#endif /* THREAD_FUNDAMENTALS_TYPES_H */
