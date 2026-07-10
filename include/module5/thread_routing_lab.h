/**
 * @file    thread_routing_lab.h
 * @brief   Thread routing & diagnostics hands-on lab
 * @req     MAT-REQ-021, MAT-REQ-025, MAT-REQ-026
 * @module  Module 5
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef THREAD_ROUTING_LAB_H
#define THREAD_ROUTING_LAB_H

#include "module5/thread_topology_lab.h"

#ifdef __cplusplus
extern "C" {
#endif

mtt_status_t thread_routing_lab_run(const thread_topology_model_t *topology);

#ifdef __cplusplus
}
#endif

#endif /* THREAD_ROUTING_LAB_H */
