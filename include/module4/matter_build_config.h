/**
 * @file    matter_build_config.h
 * @brief   Matter firmware build process simulation (CMake / idf.py / west)
 * @req     MAT-REQ-013
 * @module  Module 4
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef MATTER_BUILD_CONFIG_H
#define MATTER_BUILD_CONFIG_H

#include "module4/matter_embedded_types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    MATTER_BUILD_STEP_CONFIGURE = 0,
    MATTER_BUILD_STEP_COMPILE,
    MATTER_BUILD_STEP_LINK,
    MATTER_BUILD_STEP_FLASH,
    MATTER_BUILD_STEP_MONITOR,
    MATTER_BUILD_STEP_DONE
} matter_build_step_t;

mtt_status_t matter_build_run_pipeline(const matter_build_profile_t *profile);
void matter_build_print_steps(const matter_build_profile_t *profile);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_BUILD_CONFIG_H */
