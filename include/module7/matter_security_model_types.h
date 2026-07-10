/**
 * @file    matter_security_model_types.h
 * @brief   Matter security model types — PASE, CASE, certificates, ACL
 * @req     MAT-REQ-027, MAT-REQ-028, MAT-REQ-029
 * @module  Module 7 — Security, OTA & Debugging
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef MATTER_SECURITY_MODEL_TYPES_H
#define MATTER_SECURITY_MODEL_TYPES_H

#include "security/matter_security.h"
#include "ota/matter_ota.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    MATTER_SECURITY_PHASE_COMMISSIONING = 0,
    MATTER_SECURITY_PHASE_OPERATIONAL   = 1
} matter_security_phase_t;

typedef enum {
    MATTER_FAILURE_COMMISSION  = 0,
    MATTER_FAILURE_SESSION     = 1,
    MATTER_FAILURE_THREAD      = 2,
    MATTER_FAILURE_INTERACTION = 3,
    MATTER_FAILURE_OTA         = 4
} matter_comm_failure_type_t;

const char *matter_security_phase_name(matter_security_phase_t phase);
const char *matter_comm_failure_name(matter_comm_failure_type_t type);
const char *matter_ota_state_name(matter_ota_state_t state);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_SECURITY_MODEL_TYPES_H */
