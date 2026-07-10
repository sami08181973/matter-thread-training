/**
 * @file    thread_topology_lab.h
 * @brief   Thread mesh topology exploration lab
 * @req     MAT-REQ-020, MAT-REQ-022
 * @module  Module 5
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef THREAD_TOPOLOGY_LAB_H
#define THREAD_TOPOLOGY_LAB_H

#include "module5/thread_fundamentals_types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    thread_topology_node_t nodes[SMART_BUILDING_MAX_NODES];
    size_t                 node_count;
} thread_topology_model_t;

mtt_status_t thread_topology_lab_build(thread_topology_model_t *model);
void thread_topology_lab_print_tree(const thread_topology_model_t *model);
size_t thread_topology_lab_count_by_role(const thread_topology_model_t *model,
                                         thread_device_role_t role);

#ifdef __cplusplus
}
#endif

#endif /* THREAD_TOPOLOGY_LAB_H */
