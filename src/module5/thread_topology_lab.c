/**
 * @file    thread_topology_lab.c
 * @brief   Thread mesh topology lab implementation
 * @req     MAT-REQ-020, MAT-REQ-022
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module5/thread_topology_lab.h"

#include <stdio.h>
#include <string.h>

static void thread_topology_add_node(thread_topology_model_t *model,
                                   uint8_t id, thread_device_role_t role,
                                   smart_building_device_type_t dev_type,
                                   const char *name, int8_t parent_id,
                                   uint8_t ipv6_last_byte)
{
    if (model == NULL || model->node_count >= SMART_BUILDING_MAX_NODES) {
        return;
    }

    thread_topology_node_t *n = &model->nodes[model->node_count];
    memset(n, 0, sizeof(*n));
    n->node_id      = id;
    n->role         = role;
    n->device_type  = dev_type;
    n->parent_id    = parent_id;
    n->online       = true;
    (void)strncpy(n->name, name, sizeof(n->name) - 1U);

    n->ipv6[0] = 0xFDU;
    n->ipv6[1] = 0x00U;
    n->ipv6[15] = ipv6_last_byte;

    n->eui64[7] = id;
    model->node_count++;
}

mtt_status_t thread_topology_lab_build(thread_topology_model_t *model)
{
    if (model == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    memset(model, 0, sizeof(*model));

    thread_topology_add_node(model, 0U, THREAD_ROLE_ROUTER,
                             SMART_BUILDING_DEVICE_OTBR, "OTBR-Gateway", -1, 0x01U);
    thread_topology_add_node(model, 1U, THREAD_ROLE_LEADER,
                             SMART_BUILDING_DEVICE_HVAC, "Floor-Leader", 0, 0x10U);
    thread_topology_add_node(model, 2U, THREAD_ROLE_ROUTER,
                             SMART_BUILDING_DEVICE_PLUG, "Router-Floor2", 1, 0x20U);
    thread_topology_add_node(model, 3U, THREAD_ROLE_ROUTER,
                             SMART_BUILDING_DEVICE_PLUG, "Router-Floor3", 1, 0x30U);
    thread_topology_add_node(model, 4U, THREAD_ROLE_REED,
                             SMART_BUILDING_DEVICE_LIGHT, "REED-Corridor", 2, 0x40U);
    thread_topology_add_node(model, 5U, THREAD_ROLE_END_DEVICE,
                             SMART_BUILDING_DEVICE_LIGHT, "Light-Office-A", 4, 0x50U);
    thread_topology_add_node(model, 6U, THREAD_ROLE_END_DEVICE,
                             SMART_BUILDING_DEVICE_SENSOR, "Sensor-Lobby", 2, 0x60U);
    thread_topology_add_node(model, 7U, THREAD_ROLE_END_DEVICE,
                             SMART_BUILDING_DEVICE_PLUG, "Plug-Kitchen", 3, 0x70U);

    printf("[M5] Built smart building topology — %zu nodes\n", model->node_count);
    return MTT_OK;
}

void thread_topology_lab_print_tree(const thread_topology_model_t *model)
{
    if (model == NULL) {
        return;
    }

    printf("\n=== Thread Mesh Topology (Smart Building) ===\n");
    for (size_t i = 0U; i < model->node_count; ++i) {
        const thread_topology_node_t *n = &model->nodes[i];
        const char *parent = (n->parent_id < 0) ? "—" : model->nodes[(size_t)n->parent_id].name;

        printf("  [%u] %s — %s / %s\n",
               (unsigned)n->node_id, n->name,
               thread_role_display_name(n->role),
               smart_building_device_name(n->device_type));
        printf("       Parent: %s | IPv6: fd00::%02x | %s\n",
               parent, n->ipv6[15], n->online ? "online" : "OFFLINE");
    }
}

size_t thread_topology_lab_count_by_role(const thread_topology_model_t *model,
                                         thread_device_role_t role)
{
    size_t count = 0U;

    if (model == NULL) {
        return 0U;
    }

    for (size_t i = 0U; i < model->node_count; ++i) {
        if (model->nodes[i].role == role && model->nodes[i].online) {
            count++;
        }
    }
    return count;
}
