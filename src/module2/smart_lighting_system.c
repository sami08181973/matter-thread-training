/**
 * @file    smart_lighting_system.c
 * @brief   Matter Smart Lighting System implementation
 * @req     MAT-REQ-005, MAT-REQ-006, MAT-REQ-014
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module2/smart_lighting_system.h"
#include "module2/matter_transport_select.h"
#include "matter/matter_cluster_std.h"

#include <stdio.h>

/**
 * @brief   Design and initialize a Matter Smart Lighting System
 *
 * @see     smart_lighting_system.h
 */
mtt_status_t smart_lighting_system_design(smart_lighting_system_t *sys,
                                            uint64_t node_id,
                                            matter_transport_layer_t transport)
{
    mtt_status_t st;

    if (sys == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    /* Clear product container — one Node per virtual ESP32 / physical board */
    for (size_t i = 0U; i < SMART_LIGHT_MAX_CLUSTERS; ++i) {
        sys->clusters[i] = (matter_cluster_t){0};
    }
    sys->cluster_count = 0U;
    sys->device_type   = MATTER_DEVICE_TYPE_DIMMABLE_LIGHT;
    sys->transport     = transport;

    st = matter_node_init(&sys->node, node_id);
    if (st != MTT_OK) {
        return st;
    }

    /* Cluster 0: On/Off (mandatory for lighting) */
    st = matter_cluster_on_off_create(&sys->clusters[sys->cluster_count]);
    if (st != MTT_OK) {
        return st;
    }
    sys->cluster_count++;

    /* Cluster 1: Level Control (dimmable light) */
    st = matter_cluster_level_control_create(&sys->clusters[sys->cluster_count]);
    if (st != MTT_OK) {
        return st;
    }
    sys->cluster_count++;

    /* Wire endpoint 1 — primary lighting endpoint */
    sys->endpoint.id            = SMART_LIGHT_ENDPOINT_ID;
    sys->endpoint.device_type   = sys->device_type;
    sys->endpoint.clusters      = sys->clusters;
    sys->endpoint.cluster_count = sys->cluster_count;

    return matter_node_add_endpoint(&sys->node, &sys->endpoint);
}

/**
 * @brief   Set light brightness via Level Control attribute
 */
mtt_status_t smart_lighting_set_level(smart_lighting_system_t *sys, uint8_t level)
{
    matter_cluster_t *level_cluster = NULL;
    mtt_status_t st;

    if (sys == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    st = matter_node_find_cluster(&sys->node, SMART_LIGHT_ENDPOINT_ID,
                                  MATTER_CLUSTER_ID_LEVEL_CONTROL, &level_cluster);
    if (st != MTT_OK || level_cluster == NULL) {
        return MTT_ERR_CLUSTER;
    }

    st = matter_attribute_set(&level_cluster->attributes[0], &level, MATTER_ATTR_TYPE_UINT8);
    if (st != MTT_OK) {
        return st;
    }

    /* Sync On/Off attribute when level hits zero */
    if (level == 0U) {
        return smart_lighting_set_on_off(sys, false);
    }
    return smart_lighting_set_on_off(sys, true);
}

/**
 * @brief   Turn light on/off via On/Off cluster command
 *
 * @caller  smart_lighting_set_level()
 * @callee  matter_interaction_invoke_command() -> matter_cluster_on_off_handle_command()
 */
mtt_status_t smart_lighting_set_on_off(smart_lighting_system_t *sys, bool on)
{
    matter_cluster_t *on_off = NULL;
    mtt_status_t st;

    if (sys == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    st = matter_node_find_cluster(&sys->node, SMART_LIGHT_ENDPOINT_ID,
                                  MATTER_CLUSTER_ID_ON_OFF, &on_off);
    if (st != MTT_OK || on_off == NULL) {
        return MTT_ERR_CLUSTER;
    }

    const matter_command_id_t cmd = on ? MATTER_CMD_ON_OFF_ON : MATTER_CMD_ON_OFF_OFF;

    /* Invoke command handler — updates attribute and virtual actuator relay */
    return matter_cluster_on_off_handle_command(on_off, cmd);
}

/**
 * @brief   Print cluster hierarchy tree
 */
void smart_lighting_print_hierarchy(const smart_lighting_system_t *sys)
{
    if (sys == NULL) {
        return;
    }

    printf("\n=== Smart Lighting Architecture Tree ===\n");
    printf("Node 0x%016llX\n", (unsigned long long)sys->node.node_id);
    printf("  Transport: %s (operational) + BLE (commissioning)\n",
           matter_transport_name(sys->transport));
    printf("  Device Type: %s (0x%04X)\n",
           matter_device_type_name(sys->device_type), sys->device_type);
    printf("  Endpoint %u\n", (unsigned)sys->endpoint.id);

    for (size_t c = 0U; c < sys->endpoint.cluster_count; ++c) {
        const matter_cluster_t *cl = &sys->endpoint.clusters[c];
        printf("    Cluster 0x%04X — %s\n", (unsigned)cl->id, cl->name);
        for (size_t a = 0U; a < cl->attr_count; ++a) {
            printf("      Attribute 0x%04X — %s (%s)\n",
                   (unsigned)cl->attributes[a].id,
                   cl->attributes[a].name,
                   cl->attributes[a].type == MATTER_ATTR_TYPE_BOOL ? "bool" : "uint8");
        }
    }
}

/**
 * @brief   Identify components count for lab scoring
 */
size_t smart_lighting_identify_components(const smart_lighting_system_t *sys)
{
    size_t total = 1U; /* node */

    if (sys == NULL) {
        return 0U;
    }

    total += 1U; /* endpoint */
    for (size_t c = 0U; c < sys->endpoint.cluster_count; ++c) {
        total += 1U; /* cluster */
        total += sys->endpoint.clusters[c].attr_count;
    }
    total += 2U; /* On/Off commands (training count) */

    printf("[M2] Identified %zu Matter components on smart light device.\n", total);
    return total;
}
