/**
 * @file    iot_connectivity_types.h
 * @brief   Data types for Module 1 — IoT connectivity and Matter introduction
 * @details Defines protocol enumerations, vendor device records, and smart-home
 *          ecosystem aggregates used by the hands-on interoperability lab.
 *
 * @req     MAT-REQ-001, MAT-REQ-002, MAT-REQ-003, MAT-REQ-004
 * @module  Module 1 — Introduction to IoT Connectivity & Matter
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef IOT_CONNECTIVITY_TYPES_H
#define IOT_CONNECTIVITY_TYPES_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#include "mtt_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------------------- */
/* Capacity limits for training ecosystem model                               */
/* -------------------------------------------------------------------------- */

#define IOT_MAX_VENDORS         8U
#define IOT_MAX_DEVICES         32U
#define IOT_VENDOR_NAME_LEN     32U
#define IOT_DEVICE_NAME_LEN     48U
#define IOT_PROTOCOL_NAME_LEN   16U

/* -------------------------------------------------------------------------- */
/* iot_protocol_t — Radio / transport protocols in smart home training model  */
/* -------------------------------------------------------------------------- */

/**
 * @enum   iot_protocol_t
 * @brief  Connectivity protocol identifier for lab comparison matrix
 *
 * @note   MAT-REQ-002 — IoT standards and protocol landscape
 */
typedef enum {
    IOT_PROTOCOL_WIFI    = 0, /**< IEEE 802.11 — high bandwidth, hub-dependent   */
    IOT_PROTOCOL_BLE     = 1, /**< Bluetooth LE — commissioning, low power       */
    IOT_PROTOCOL_ZIGBEE  = 2, /**< IEEE 802.15.4 mesh — legacy smart home        */
    IOT_PROTOCOL_THREAD  = 3, /**< IPv6 mesh — Matter-over-Thread transport      */
    IOT_PROTOCOL_MATTER  = 4, /**< Application-layer IP interoperability (CSA)   */
    IOT_PROTOCOL_COUNT   = 5
} iot_protocol_t;

/* -------------------------------------------------------------------------- */
/* iot_device_class_t — Smart home device categories                          */
/* -------------------------------------------------------------------------- */

typedef enum {
    IOT_DEVICE_LIGHT        = 0,
    IOT_DEVICE_THERMOSTAT   = 1,
    IOT_DEVICE_LOCK         = 2,
    IOT_DEVICE_SENSOR       = 3,
    IOT_DEVICE_HUB          = 4,
    IOT_DEVICE_CAMERA       = 5,
    IOT_DEVICE_CLASS_COUNT  = 6
} iot_device_class_t;

/* -------------------------------------------------------------------------- */
/* iot_vendor_device_t — Single device from a specific vendor                 */
/* -------------------------------------------------------------------------- */

/**
 * @struct iot_vendor_device_t
 * @brief  Represents one device in a multi-vendor smart home ecosystem
 *
 * @field vendor_name       Human-readable vendor (e.g. "VendorA")
 * @field device_name       Product name (e.g. "Smart Bulb")
 * @field device_class      Functional category
 * @field native_protocol   Protocol used before Matter bridging
 * @field matter_certified  True if device supports Matter application layer
 * @field requires_hub      True if cloud/hub lock-in without Matter
 * @field vendor_id         16-bit CSA vendor identifier (training value)
 */
typedef struct {
    char              vendor_name[IOT_VENDOR_NAME_LEN];
    char              device_name[IOT_DEVICE_NAME_LEN];
    iot_device_class_t device_class;
    iot_protocol_t    native_protocol;
    bool              matter_certified;
    bool              requires_hub;
    uint16_t          vendor_id;
} iot_vendor_device_t;

/* -------------------------------------------------------------------------- */
/* iot_ecosystem_t — Aggregated multi-vendor smart home                       */
/* -------------------------------------------------------------------------- */

/**
 * @struct iot_ecosystem_t
 * @brief  Training model of a smart home with heterogeneous vendor devices
 *
 * @field name           Ecosystem label for lab reports
 * @field devices        Array of registered devices
 * @field device_count   Number of valid entries in devices[]
 * @field hub_locked     Count of devices requiring proprietary hubs
 * @field matter_ready   Count of Matter-certified devices
 */
typedef struct {
    char                 name[64];
    iot_vendor_device_t  devices[IOT_MAX_DEVICES];
    size_t               device_count;
    size_t               hub_locked;
    size_t               matter_ready;
} iot_ecosystem_t;

/* -------------------------------------------------------------------------- */
/* iot_interop_score_t — Quantified interoperability analysis result          */
/* -------------------------------------------------------------------------- */

typedef struct {
    uint8_t  interoperability_percent; /**< 0–100 score for cross-vendor ops  */
    uint8_t  fragmentation_index;      /**< Higher = more siloed ecosystems   */
    bool     matter_resolves_gaps;       /**< True when Matter bridges vendors  */
    char     summary[256];
} iot_interop_score_t;

#ifdef __cplusplus
}
#endif

#endif /* IOT_CONNECTIVITY_TYPES_H */
