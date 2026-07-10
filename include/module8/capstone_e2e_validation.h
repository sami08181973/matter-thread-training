/**
 * @file    capstone_e2e_validation.h
 * @brief   End-to-end testing and validation for capstone project
 * @req     MAT-REQ-036, MAT-REQ-037, MAT-REQ-038
 * @module  Module 8
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef CAPSTONE_E2E_VALIDATION_H
#define CAPSTONE_E2E_VALIDATION_H

#include "module8/capstone_smart_home.h"
#include "module8/capstone_controller.h"

#ifdef __cplusplus
extern "C" {
#endif

mtt_status_t capstone_e2e_validate(capstone_matter_controller_t *ctrl,
                                   capstone_smart_home_t *home);
mtt_status_t capstone_interop_validate(capstone_smart_home_t *home);
mtt_status_t capstone_production_checklist_run(const capstone_smart_home_t *home);

#ifdef __cplusplus
}
#endif

#endif /* CAPSTONE_E2E_VALIDATION_H */
