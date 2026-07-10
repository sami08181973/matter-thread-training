/**
 * @file    smart_building_mesh.c
 * @brief   Resilient smart building Thread mesh design
 * @req     MAT-REQ-019, MAT-REQ-023, MAT-REQ-035
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module5/smart_building_mesh.h"

#include "thread/thread_network.h"
#include "thread/thread_otbr.h"

#include <stdio.h>
#include <string.h>

mtt_status_t smart_building_mesh_design(smart_building_mesh_t *mesh)
{
    if (mesh == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    memset(mesh, 0, sizeof(*mesh));

    (void)strncpy(mesh->network.network_name, SMART_BUILDING_NETWORK_NAME,
                  THREAD_NETWORK_NAME_LEN);
    mesh->network.pan_id  = 0xB1D0U;
    mesh->network.channel = 15U;
    memset(mesh->network.network_key, 0xAB, THREAD_NETWORK_KEY_LEN);
    mesh->network.mesh_local_prefix = 0xFD00U;

    mesh->otbr.backbone_if    = "eth0";
    mesh->otbr.thread_if      = "wpan0";
    mesh->otbr.nat64_enabled  = true;
    mesh->otbr.dns_sd_enabled = true;

    return thread_topology_lab_build(&mesh->topology);
}

mtt_status_t smart_building_mesh_start(smart_building_mesh_t *mesh)
{
    mtt_status_t st;

    if (mesh == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    st = thread_network_init(&mesh->network);
    if (st != MTT_OK) {
        return st;
    }

    st = thread_network_start();
    if (st != MTT_OK) {
        return st;
    }
    mesh->network_running = true;

    (void)thread_network_set_role(THREAD_ROLE_ROUTER);

    st = thread_otbr_init(&mesh->otbr);
    if (st != MTT_OK) {
        return st;
    }

    st = thread_otbr_start();
    if (st != MTT_OK) {
        return st;
    }
    mesh->otbr_running = true;

    if (mesh->topology.node_count > 0U) {
        (void)thread_otbr_attach_device(mesh->topology.nodes[0].eui64);
    }

    printf("[M5] Smart building mesh started — PAN 0x%04X ch=%u\n",
           mesh->network.pan_id, mesh->network.channel);
    return MTT_OK;
}

mtt_status_t smart_building_mesh_simulate_failover(smart_building_mesh_t *mesh,
                                                     uint8_t failed_node_id)
{
    if (mesh == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    for (size_t i = 0U; i < mesh->topology.node_count; ++i) {
        if (mesh->topology.nodes[i].node_id == failed_node_id) {
            mesh->topology.nodes[i].online = false;
            printf("\n=== Mesh Failover Simulation ===\n");
            printf("[WARN] Node %u (%s) offline — routing around failure\n",
                   (unsigned)failed_node_id, mesh->topology.nodes[i].name);

            for (size_t c = 0U; c < mesh->topology.node_count; ++c) {
                thread_topology_node_t *child = &mesh->topology.nodes[c];
                if (child->parent_id == (int8_t)failed_node_id && child->online) {
                    child->parent_id = mesh->topology.nodes[1].node_id;
                    printf("[M5] Failover: %s re-parented to %s\n",
                           child->name, mesh->topology.nodes[1].name);
                }
            }
            return MTT_OK;
        }
    }

    return MTT_ERR_INVALID_ARG;
}

void smart_building_mesh_print_design(const smart_building_mesh_t *mesh)
{
    if (mesh == NULL) {
        return;
    }

    printf("\n=== Smart Building Mesh Design ===\n");
    printf("  Network : %s\n", mesh->network.network_name);
    printf("  PAN ID  : 0x%04X | Channel: %u\n",
           mesh->network.pan_id, mesh->network.channel);
    printf("  OTBR    : %s / %s (NAT64=%s)\n",
           mesh->otbr.backbone_if, mesh->otbr.thread_if,
           mesh->otbr.nat64_enabled ? "on" : "off");
    printf("  Routers : %zu | End Devices: %zu\n",
           thread_topology_lab_count_by_role(&mesh->topology, THREAD_ROLE_ROUTER),
           thread_topology_lab_count_by_role(&mesh->topology, THREAD_ROLE_END_DEVICE));

    thread_topology_lab_print_tree(&mesh->topology);
}
