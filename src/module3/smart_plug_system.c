/**
 * @file    smart_plug_system.c
 * @brief   Matter Smart Plug implementation
 * @req     MAT-REQ-005, MAT-REQ-006, MAT-REQ-014
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module3/smart_plug_system.h"
#include "matter/matter_cluster_std.h"
#include "matter/matter_interaction.h"

#include <stdio.h>

mtt_status_t smart_plug_system_design(smart_plug_system_t *sys, uint64_t node_id)
{
    mtt_status_t st;

    if (sys == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    for (size_t i = 0U; i < SMART_PLUG_MAX_CLUSTERS; ++i) {
        sys->clusters[i] = (matter_cluster_t){0};
    }
    sys->cluster_count = 0U;
    sys->device_type   = MATTER_DEVICE_TYPE_ON_OFF_PLUG_IN_UNIT;
    sys->commissioned  = false;

    st = matter_node_init(&sys->node, node_id);
    if (st != MTT_OK) {
        return st;
    }

    st = matter_cluster_on_off_create(&sys->clusters[sys->cluster_count]);
    if (st != MTT_OK) {
        return st;
    }
    sys->cluster_count++;

    sys->endpoint.id            = SMART_PLUG_ENDPOINT_ID;
    sys->endpoint.device_type   = sys->device_type;
    sys->endpoint.clusters      = sys->clusters;
    sys->endpoint.cluster_count = sys->cluster_count;

    return matter_node_add_endpoint(&sys->node, &sys->endpoint);
}

mtt_status_t smart_plug_set_on_off(smart_plug_system_t *sys, bool on)
{
    if (sys == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    return matter_interaction_invoke_command(&sys->node, SMART_PLUG_ENDPOINT_ID,
                                           MATTER_CLUSTER_ID_ON_OFF,
                                           on ? MATTER_CMD_ON_OFF_ON : MATTER_CMD_ON_OFF_OFF,
                                           NULL, 0U);
}

mtt_status_t smart_plug_read_on_off(const smart_plug_system_t *sys, bool *on)
{
    if (sys == NULL || on == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    return matter_interaction_read_attribute((matter_node_t *)&sys->node,
                                             SMART_PLUG_ENDPOINT_ID,
                                             MATTER_CLUSTER_ID_ON_OFF,
                                             0x0000U, on);
}

void smart_plug_print_hierarchy(const smart_plug_system_t *sys)
{
    if (sys == NULL) {
        return;
    }

    printf("\n=== Smart Plug Architecture ===\n");
    printf("Node 0x%016llX\n", (unsigned long long)sys->node.node_id);
    printf("  Device Type: On/Off Plug-in Unit (0x%04X)\n", sys->device_type);
    printf("  Commissioned: %s\n", sys->commissioned ? "yes" : "no");
    printf("  Endpoint %u\n", (unsigned)sys->endpoint.id);

    for (size_t c = 0U; c < sys->endpoint.cluster_count; ++c) {
        const matter_cluster_t *cl = &sys->endpoint.clusters[c];
        printf("    Cluster 0x%04X — %s\n", (unsigned)cl->id, cl->name);
        for (size_t a = 0U; a < cl->attr_count; ++a) {
            printf("      Attribute 0x%04X — %s (bool)\n",
                   (unsigned)cl->attributes[a].id, cl->attributes[a].name);
        }
    }
}

size_t smart_plug_identify_components(const smart_plug_system_t *sys)
{
    size_t total = 1U;

    if (sys == NULL) {
        return 0U;
    }

    total += 1U;
    for (size_t c = 0U; c < sys->endpoint.cluster_count; ++c) {
        total += 1U;
        total += sys->endpoint.clusters[c].attr_count;
    }
    total += 2U;

    printf("[M3] Identified %zu Matter components on smart plug.\n", total);
    return total;
}
