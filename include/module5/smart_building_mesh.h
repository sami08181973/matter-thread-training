/**
 * @file    smart_building_mesh.h
 * @brief   Resilient Thread mesh design for smart building devices
 * @req     MAT-REQ-019, MAT-REQ-023, MAT-REQ-035
 * @module  Module 5
 * @caller  module5_lab_main.c, test_module5_thread_mesh.c
 * @callee  thread_network.c, thread_otbr.c
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef SMART_BUILDING_MESH_H
#define SMART_BUILDING_MESH_H

#include "module5/thread_topology_lab.h"
#include "thread/thread_otbr.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    thread_network_config_t  network;
    thread_otbr_config_t     otbr;
    thread_topology_model_t  topology;
    bool                     network_running;
    bool                     otbr_running;
} smart_building_mesh_t;

mtt_status_t smart_building_mesh_design(smart_building_mesh_t *mesh);
mtt_status_t smart_building_mesh_start(smart_building_mesh_t *mesh);
mtt_status_t smart_building_mesh_simulate_failover(smart_building_mesh_t *mesh,
                                                     uint8_t failed_node_id);
void smart_building_mesh_print_design(const smart_building_mesh_t *mesh);

#ifdef __cplusplus
}
#endif

#endif /* SMART_BUILDING_MESH_H */
