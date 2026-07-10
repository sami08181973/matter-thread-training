/**
 * @file    matter_custom_capability.h
 * @brief   Custom device capability lab — extend Matter app with vendor cluster
 * @req     MAT-REQ-015, MAT-REQ-007
 * @module  Module 4
 * @caller  module4_lab_main.c, test_module4_custom_cluster.c
 * @callee  matter_cluster_custom.c, matter_interaction.c
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef MATTER_CUSTOM_CAPABILITY_H
#define MATTER_CUSTOM_CAPABILITY_H

#include "module4/matter_extended_app.h"

#ifdef __cplusplus
extern "C" {
#endif

mtt_status_t matter_custom_capability_increment(matter_extended_app_t *app);
mtt_status_t matter_custom_capability_reset(matter_extended_app_t *app);
mtt_status_t matter_custom_capability_read_counter(const matter_extended_app_t *app,
                                                   uint32_t *counter);
mtt_status_t matter_custom_capability_lab_run(matter_extended_app_t *app);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_CUSTOM_CAPABILITY_H */
