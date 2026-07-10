/**
 * @file    matter_commissioning_types.h
 * @brief   Matter commissioning types — BLE, discovery, QR, PASE/CASE sessions
 * @details Training model for MAT-REQ-008..011 commissioning and interaction labs.
 *
 * @req     MAT-REQ-008, MAT-REQ-009, MAT-REQ-010, MAT-REQ-011
 * @module  Module 3 — Matter Commissioning & Interaction Model
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef MATTER_COMMISSIONING_TYPES_H
#define MATTER_COMMISSIONING_TYPES_H

#include <stdint.h>
#include <stdbool.h>

#include "mtt_common.h"
#include "matter/matter_commissioning.h"
#include "security/matter_security.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MATTER_DEVICE_TYPE_ON_OFF_PLUG_IN_UNIT   0x010AU

#define SMART_PLUG_VENDOR_ID_DEFAULT            0xFFF1U
#define SMART_PLUG_PRODUCT_ID_DEFAULT           0x8002U
#define SMART_PLUG_NODE_ID_DEFAULT              0xCCDDEEFF00112233ULL

/**
 * @enum   matter_controller_type_t
 * @brief  Ecosystem controller used to commission the device
 */
typedef enum {
    MATTER_CONTROLLER_CHIP_TOOL   = 0,
    MATTER_CONTROLLER_MOBILE_APP  = 1,
    MATTER_CONTROLLER_CLOUD_SIM   = 2
} matter_controller_type_t;

/**
 * @enum   matter_commission_phase_t
 * @brief  Commissioning workflow phases for lab walkthrough
 */
typedef enum {
    MATTER_PHASE_IDLE            = 0,
    MATTER_PHASE_BLE_DISCOVERY   = 1,
    MATTER_PHASE_QR_OR_MANUAL    = 2,
    MATTER_PHASE_PASE_SESSION    = 3,
    MATTER_PHASE_NETWORK_CONFIG  = 4,
    MATTER_PHASE_CASE_SESSION    = 5,
    MATTER_PHASE_OPERATIONAL     = 6
} matter_commission_phase_t;

/**
 * @enum   matter_interaction_action_desc_t
 * @brief  Interaction Model action categories (training labels)
 */
typedef enum {
    MATTER_INTERACTION_READ       = 0,
    MATTER_INTERACTION_WRITE      = 1,
    MATTER_INTERACTION_INVOKE     = 2,
    MATTER_INTERACTION_SUBSCRIBE  = 3
} matter_interaction_action_desc_t;

/**
 * @struct matter_discovered_device_t
 * @brief  BLE discovery result for commissioning window
 */
typedef struct {
    uint16_t discriminator;
    uint32_t vendor_id;
    uint16_t product_id;
    char     device_name[32];
    bool     commissioning_open;
} matter_discovered_device_t;

/**
 * @struct matter_pairing_config_t
 * @brief  Input configuration for pairing flow orchestration
 */
typedef struct {
    uint32_t                  vendor_id;
    uint16_t                  product_id;
    matter_controller_type_t  controller;
    const char               *controller_addr;
    uint32_t                  timeout_ms;
} matter_pairing_config_t;

/**
 * @struct matter_pairing_result_t
 * @brief  Result of a completed commissioning workflow
 */
typedef struct {
    matter_commission_payload_t payload;
    matter_secure_session_t     pase_session;
    matter_secure_session_t     case_session;
    matter_commission_phase_t   final_phase;
    bool                        commissioned;
} matter_pairing_result_t;

const char *matter_controller_name(matter_controller_type_t controller);
const char *matter_commission_phase_name(matter_commission_phase_t phase);
const char *matter_interaction_action_name(matter_interaction_action_desc_t action);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_COMMISSIONING_TYPES_H */
