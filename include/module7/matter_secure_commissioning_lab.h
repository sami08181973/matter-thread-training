/**
 * @file    matter_secure_commissioning_lab.h
 * @brief   Secure commissioning lab — PASE + CASE workflow
 * @req     MAT-REQ-010, MAT-REQ-011, MAT-REQ-034
 * @module  Module 7
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef MATTER_SECURE_COMMISSIONING_LAB_H
#define MATTER_SECURE_COMMISSIONING_LAB_H

#include "security/matter_security.h"
#include "matter/matter_commissioning.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    matter_secure_session_t     pase;
    matter_secure_session_t     case_session;
    matter_commission_payload_t payload;
    bool                        commissioned;
} matter_secure_commission_result_t;

mtt_status_t matter_secure_commissioning_lab_run(matter_secure_commission_result_t *result);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_SECURE_COMMISSIONING_LAB_H */
