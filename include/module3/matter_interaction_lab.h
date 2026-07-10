/**
 * @file    matter_interaction_lab.h
 * @brief   Post-commission Interaction Model hands-on lab API
 * @req     MAT-REQ-007, MAT-REQ-018
 * @module  Module 3
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef MATTER_INTERACTION_LAB_H
#define MATTER_INTERACTION_LAB_H

#include "module3/smart_plug_system.h"

#ifdef __cplusplus
extern "C" {
#endif

mtt_status_t matter_interaction_lab_run(smart_plug_system_t *plug);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_INTERACTION_LAB_H */
