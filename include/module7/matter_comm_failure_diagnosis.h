/**
 * @file    matter_comm_failure_diagnosis.h
 * @brief   Diagnose Matter-Thread communication failures
 * @req     MAT-REQ-032, MAT-REQ-034, MAT-REQ-025
 * @module  Module 7
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef MATTER_COMM_FAILURE_DIAGNOSIS_H
#define MATTER_COMM_FAILURE_DIAGNOSIS_H

#include "mtt_common.h"
#include "module7/matter_security_model_types.h"

#ifdef __cplusplus
extern "C" {
#endif

mtt_status_t matter_comm_failure_diagnose(matter_comm_failure_type_t failure);
mtt_status_t matter_comm_failure_lab_run(void);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_COMM_FAILURE_DIAGNOSIS_H */
