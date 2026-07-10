/**
 * @file    matter_commissioning_walkthrough.h
 * @brief   Commissioning & Interaction Model walkthrough API
 * @req     MAT-REQ-008, MAT-REQ-009, MAT-REQ-007, MAT-REQ-010, MAT-REQ-011
 * @module  Module 3
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef MATTER_COMMISSIONING_WALKTHROUGH_H
#define MATTER_COMMISSIONING_WALKTHROUGH_H

#include "module3/matter_commissioning_types.h"

#ifdef __cplusplus
extern "C" {
#endif

void matter_commissioning_print_ble_flow(void);
void matter_commissioning_print_qr_flow(void);
void matter_commissioning_print_secure_sessions(void);
void matter_commissioning_print_interaction_model(void);
void matter_commissioning_print_ecosystem_tools(void);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_COMMISSIONING_WALKTHROUGH_H */
