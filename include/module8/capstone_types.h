/**
 * @file    capstone_types.h
 * @brief   Capstone smart home types and constants
 * @req     MAT-REQ-035, MAT-REQ-037
 * @module  Module 8 — Capstone Project
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef CAPSTONE_TYPES_H
#define CAPSTONE_TYPES_H

#include "mtt_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define CAPSTONE_VENDOR_ID           0xFFF1U
#define CAPSTONE_NODE_ID_LIGHT       0xAABBCCDD00112201ULL
#define CAPSTONE_NODE_ID_PLUG        0xAABBCCDD00112202ULL
#define CAPSTONE_NODE_ID_SENSOR      0xAABBCCDD00112203ULL
#define CAPSTONE_PRODUCT_ID_LIGHT    0x8001U
#define CAPSTONE_PRODUCT_ID_PLUG     0x8002U
#define CAPSTONE_PRODUCT_ID_SENSOR   0x8003U
#define CAPSTONE_DEVICE_COUNT        3U

typedef enum {
    CAPSTONE_DEVICE_LIGHT = 0,
    CAPSTONE_DEVICE_PLUG  = 1,
    CAPSTONE_DEVICE_SENSOR = 2
} capstone_device_type_t;

const char *capstone_device_name(capstone_device_type_t type);

#ifdef __cplusplus
}
#endif

#endif /* CAPSTONE_TYPES_H */
