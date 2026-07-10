/**
 * @file    smart_plug_system.h
 * @brief   Matter Smart Plug — commissioning target device model
 * @details Hands-on lab: commission an On/Off Plug-in Unit into a smart home
 *          ecosystem (CHIP Tool / mobile / cloud virtual ESP32).
 *
 * @req     MAT-REQ-005, MAT-REQ-006, MAT-REQ-008, MAT-REQ-014
 * @module  Module 3
 * @caller  module3_lab_main.c, test_module3_commissioning.c
 * @callee  matter_data_model.c, matter_cluster_std.c, matter_interaction.c
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef SMART_PLUG_SYSTEM_H
#define SMART_PLUG_SYSTEM_H

#include "matter/matter_data_model.h"
#include "module3/matter_commissioning_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SMART_PLUG_ENDPOINT_ID        1U
#define SMART_PLUG_MAX_CLUSTERS       2U

/**
 * @struct smart_plug_system_t
 * @brief  Matter Smart Plug product model (training)
 */
typedef struct {
    matter_node_t     node;
    matter_endpoint_t endpoint;
    matter_cluster_t  clusters[SMART_PLUG_MAX_CLUSTERS];
    size_t            cluster_count;
    uint16_t          device_type;
    bool              commissioned;
} smart_plug_system_t;

mtt_status_t smart_plug_system_design(smart_plug_system_t *sys, uint64_t node_id);
mtt_status_t smart_plug_set_on_off(smart_plug_system_t *sys, bool on);
mtt_status_t smart_plug_read_on_off(const smart_plug_system_t *sys, bool *on);
void smart_plug_print_hierarchy(const smart_plug_system_t *sys);
size_t smart_plug_identify_components(const smart_plug_system_t *sys);

#ifdef __cplusplus
}
#endif

#endif /* SMART_PLUG_SYSTEM_H */
