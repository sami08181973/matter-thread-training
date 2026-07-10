/**
 * @file    matter_security_model_types.c
 * @brief   Security and OTA state name helpers
 * @req     MAT-REQ-027, MAT-REQ-030
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module7/matter_security_model_types.h"

const char *matter_security_phase_name(matter_security_phase_t phase)
{
    switch (phase) {
    case MATTER_SECURITY_PHASE_COMMISSIONING: return "Commissioning (PASE)";
    case MATTER_SECURITY_PHASE_OPERATIONAL:   return "Operational (CASE)";
    default:                                  return "Unknown";
    }
}

const char *matter_comm_failure_name(matter_comm_failure_type_t type)
{
    switch (type) {
    case MATTER_FAILURE_COMMISSION:  return "Commissioning failure";
    case MATTER_FAILURE_SESSION:     return "Secure session failure";
    case MATTER_FAILURE_THREAD:      return "Thread attach/routing failure";
    case MATTER_FAILURE_INTERACTION: return "Interaction model failure";
    case MATTER_FAILURE_OTA:         return "OTA update failure";
    default:                         return "Unknown failure";
    }
}

const char *matter_ota_state_name(matter_ota_state_t state)
{
    switch (state) {
    case MATTER_OTA_STATE_IDLE:         return "Idle";
    case MATTER_OTA_STATE_DOWNLOADING:  return "Downloading";
    case MATTER_OTA_STATE_VERIFYING:    return "Verifying";
    case MATTER_OTA_STATE_APPLYING:     return "Applying";
    case MATTER_OTA_STATE_COMPLETE:     return "Complete";
    case MATTER_OTA_STATE_ERROR:        return "Error";
    default:                            return "Unknown";
    }
}
