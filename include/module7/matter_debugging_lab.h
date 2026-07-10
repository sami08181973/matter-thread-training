/**
 * @file    matter_debugging_lab.h
 * @brief   Matter-Thread debugging and diagnostics lab
 * @req     MAT-REQ-032, MAT-REQ-034
 * @module  Module 7
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef MATTER_DEBUGGING_LAB_H
#define MATTER_DEBUGGING_LAB_H

#include "mtt_common.h"

#ifdef __cplusplus
extern "C" {
#endif

void matter_debugging_print_techniques(void);
mtt_status_t matter_debugging_lab_run(void);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_DEBUGGING_LAB_H */
