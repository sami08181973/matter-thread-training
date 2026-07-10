/**
 * @file    matter_architecture_types.h
 * @brief   Matter architecture types — Node, Endpoint, Cluster, Device Types, Transport
 * @details Training model for MAT-REQ-005..007 hierarchy exploration and transport
 *          layer selection in Module 2 labs.
 *
 * @req     MAT-REQ-005, MAT-REQ-006, MAT-REQ-007
 * @module  Module 2 — Matter Architecture & Device Model
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef MATTER_ARCHITECTURE_TYPES_H
#define MATTER_ARCHITECTURE_TYPES_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#include "mtt_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------------------- */
/* CSA Matter device types (training subset — Smart Lighting focus)           */
/* -------------------------------------------------------------------------- */

#define MATTER_DEVICE_TYPE_ON_OFF_LIGHT           0x0100U
#define MATTER_DEVICE_TYPE_DIMMABLE_LIGHT         0x0101U
#define MATTER_DEVICE_TYPE_COLOR_TEMP_LIGHT       0x010CU
#define MATTER_DEVICE_TYPE_EXTENDED_COLOR_LIGHT   0x010DU
#define MATTER_DEVICE_TYPE_BRIDGED_NODE            0x0013U

/* -------------------------------------------------------------------------- */
/* matter_transport_layer_t — Operational transport selection                 */
/* -------------------------------------------------------------------------- */

/**
 * @enum   matter_transport_layer_t
 * @brief  Matter-supported operational transports (commissioning uses BLE)
 */
typedef enum {
    MATTER_TRANSPORT_BLE        = 0, /**< Commissioning only (QR / manual code)   */
    MATTER_TRANSPORT_THREAD     = 1, /**< IPv6 mesh — low power, border router  */
    MATTER_TRANSPORT_WIFI       = 2, /**< IPv6 — high bandwidth, mains powered  */
    MATTER_TRANSPORT_ETHERNET   = 3, /**< IPv6 wired — gateways, premium lights */
    MATTER_TRANSPORT_COUNT      = 4
} matter_transport_layer_t;

/* -------------------------------------------------------------------------- */
/* matter_component_kind_t — Identifiable Matter device model components      */
/* -------------------------------------------------------------------------- */

typedef enum {
    MATTER_COMPONENT_NODE      = 0,
    MATTER_COMPONENT_ENDPOINT  = 1,
    MATTER_COMPONENT_CLUSTER   = 2,
    MATTER_COMPONENT_ATTRIBUTE = 3,
    MATTER_COMPONENT_COMMAND   = 4,
    MATTER_COMPONENT_EVENT     = 5
} matter_component_kind_t;

/**
 * @struct matter_component_desc_t
 * @brief  Human-readable component descriptor for architecture walkthrough
 *
 * @field kind        Component category in hierarchy
 * @field id_hex      Numeric ID formatted for lab output (e.g. "0x0006")
 * @field name        CSA / cluster name
 * @field parent      Parent component label (e.g. "Endpoint 1")
 * @field description Training explanation
 */
typedef struct {
    matter_component_kind_t kind;
    const char             *id_hex;
    const char             *name;
    const char             *parent;
    const char             *description;
} matter_component_desc_t;

/**
 * @struct matter_transport_profile_t
 * @brief  Transport recommendation input for smart lighting products
 *
 * @field mains_powered     True for wired / mains bulbs
 * @field needs_mesh_relay  True when device extends Thread coverage
 * @field bandwidth_high    True for color streaming / OTA heavy workloads
 */
typedef struct {
    bool mains_powered;
    bool needs_mesh_relay;
    bool bandwidth_high;
} matter_transport_profile_t;

/**
 * @struct matter_transport_choice_t
 * @brief  Result of transport selection analysis
 */
typedef struct {
    matter_transport_layer_t operational;
    matter_transport_layer_t commissioning;
    const char              *rationale;
} matter_transport_choice_t;

#ifdef __cplusplus
}
#endif

#endif /* MATTER_ARCHITECTURE_TYPES_H */
