/**
 * @file    matter_commissioning_types.c
 * @brief   Commissioning type name helpers
 * @req     MAT-REQ-008
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module3/matter_commissioning_types.h"

const char *matter_controller_name(matter_controller_type_t controller)
{
    switch (controller) {
    case MATTER_CONTROLLER_CHIP_TOOL:  return "CHIP Tool (CLI)";
    case MATTER_CONTROLLER_MOBILE_APP: return "Mobile Controller (iOS/Android)";
    case MATTER_CONTROLLER_CLOUD_SIM:  return "Cloud Virtual Controller";
    default:                           return "Unknown Controller";
    }
}

const char *matter_commission_phase_name(matter_commission_phase_t phase)
{
    switch (phase) {
    case MATTER_PHASE_IDLE:           return "Idle";
    case MATTER_PHASE_BLE_DISCOVERY:    return "BLE Device Discovery";
    case MATTER_PHASE_QR_OR_MANUAL:   return "QR / Manual Pairing";
    case MATTER_PHASE_PASE_SESSION:   return "PASE Secure Session";
    case MATTER_PHASE_NETWORK_CONFIG: return "Network Provisioning";
    case MATTER_PHASE_CASE_SESSION:   return "CASE Operational Session";
    case MATTER_PHASE_OPERATIONAL:    return "Operational (Commissioned)";
    default:                          return "Unknown Phase";
    }
}

const char *matter_interaction_action_name(matter_interaction_action_desc_t action)
{
    switch (action) {
    case MATTER_INTERACTION_READ:      return "Read Attribute";
    case MATTER_INTERACTION_WRITE:     return "Write Attribute";
    case MATTER_INTERACTION_INVOKE:    return "Invoke Command";
    case MATTER_INTERACTION_SUBSCRIBE: return "Subscribe (Reports)";
    default:                           return "Unknown Action";
    }
}
