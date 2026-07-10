/**
 * @file    test_module5_thread_mesh.c
 * @brief   Unit tests for Module 5 — Thread mesh & smart building design
 * @req     MAT-REQ-019, MAT-REQ-022, MAT-REQ-023, MAT-REQ-024, MAT-REQ-026
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module5/smart_building_mesh.h"
#include "module5/thread_routing_lab.h"
#include "module5/thread_packet_analyzer.h"

#include <stdio.h>
#include <assert.h>

static int test_smart_building_topology(void)
{
    thread_topology_model_t topo;

    assert(thread_topology_lab_build(&topo) == MTT_OK);
    assert(topo.node_count >= 6U);
    assert(thread_topology_lab_count_by_role(&topo, THREAD_ROLE_LEADER) == 1U);
    assert(thread_topology_lab_count_by_role(&topo, THREAD_ROLE_END_DEVICE) >= 2U);

    printf("[PASS] test_smart_building_topology\n");
    return 0;
}

static int test_mesh_start_and_routing(void)
{
    smart_building_mesh_t mesh;

    assert(smart_building_mesh_design(&mesh) == MTT_OK);
    assert(smart_building_mesh_start(&mesh) == MTT_OK);
    assert(mesh.network_running);
    assert(mesh.otbr_running);
    assert(thread_routing_lab_run(&mesh.topology) == MTT_OK);

    printf("[PASS] test_mesh_start_and_routing\n");
    return 0;
}

static int test_failover_and_packet_analyzer(void)
{
    smart_building_mesh_t mesh;
    size_t filter_count = 0U;

    assert(smart_building_mesh_design(&mesh) == MTT_OK);
    assert(smart_building_mesh_start(&mesh) == MTT_OK);
    assert(smart_building_mesh_simulate_failover(&mesh, 2U) == MTT_OK);

    assert(!mesh.topology.nodes[2].online);

    assert(thread_packet_analyzer_get_filters(&filter_count) != NULL);
    assert(filter_count >= 4U);

    printf("[PASS] test_failover_and_packet_analyzer\n");
    return 0;
}

int main(void)
{
    int failures = 0;
    failures += test_smart_building_topology();
    failures += test_mesh_start_and_routing();
    failures += test_failover_and_packet_analyzer();
    return (failures == 0) ? 0 : 1;
}
