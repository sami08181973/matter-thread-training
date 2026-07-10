/**
 * @file    matter_extended_app.h
 * @brief   Extended Matter application — standard + custom clusters
 * @details Training firmware model extending a Matter sample with custom
 *          device capability (vendor cluster 0xFFF1FC00).
 *
 * @req     MAT-REQ-012, MAT-REQ-014, MAT-REQ-015
 * @module  Module 4
 * @caller  module4_lab_main.c, test_module4_custom_cluster.c
 * @callee  matter_cluster_std.c, matter_cluster_custom.c
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef MATTER_EXTENDED_APP_H
#define MATTER_EXTENDED_APP_H

#include "matter/matter_data_model.h"
#include "module4/matter_embedded_types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    matter_node_t              node;
    matter_endpoint_t          endpoint;
    matter_cluster_t           clusters[MATTER_EXTENDED_MAX_CLUSTERS];
    size_t                     cluster_count;
    matter_embedded_platform_t platform;
    bool                       custom_capability_enabled;
} matter_extended_app_t;

mtt_status_t matter_extended_app_init(matter_extended_app_t *app,
                                      uint64_t node_id,
                                      matter_embedded_platform_t platform);
mtt_status_t matter_extended_app_enable_custom_capability(matter_extended_app_t *app);
void matter_extended_app_print_firmware_tree(const matter_extended_app_t *app);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_EXTENDED_APP_H */
