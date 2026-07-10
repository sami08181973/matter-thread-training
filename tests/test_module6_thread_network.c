/**
 * @file    test_module6_thread_network.c
 * @brief   Unit tests for Module 6 — Thread network formation & communication
 * @req     MAT-REQ-021, MAT-REQ-023, MAT-REQ-024, MAT-REQ-025, MAT-REQ-026
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module6/matter_thread_network.h"
#include "module6/thread_communication_lab.h"
#include "module6/thread_otbr_operations.h"
#include "module6/thread_ipv6_addressing.h"
#include "module6/thread_mesh_troubleshoot.h"

#include "thread/thread_network.h"

#include <stdio.h>
#include <assert.h>

static int test_network_creation_and_join(void)
{
    thread_network_formation_t form;

    assert(matter_thread_network_create_iot_mesh(&form) == MTT_OK);
    assert(form.running);
    assert(matter_thread_network_connect_devices(&form) == MTT_OK);
    assert(form.joined_devices >= 3U);
    assert(thread_network_get_joined_count() >= 3U);

    printf("[PASS] test_network_creation_and_join\n");
    return 0;
}

static int test_unicast_multicast_communication(void)
{
    thread_network_formation_t form;
    uint8_t mesh[THREAD_IPV6_ADDR_LEN];
    uint8_t mcast[THREAD_IPV6_ADDR_LEN];
    uint32_t tx = 0U;
    uint32_t rx = 0U;

    assert(matter_thread_network_create_iot_mesh(&form) == MTT_OK);
    assert(matter_thread_network_connect_devices(&form) == MTT_OK);
    assert(thread_communication_lab_run(&form) == MTT_OK);

    assert(thread_ipv6_build_mesh_local(0x42U, mesh) == MTT_OK);
    assert(mesh[0] == 0xFDU && mesh[15] == 0x42U);

    assert(thread_ipv6_build_multicast_all_nodes(mcast) == MTT_OK);
    assert(mcast[0] == 0xFFU && mcast[1] == 0x02U);

    assert(thread_network_get_packet_counts(&tx, &rx) == MTT_OK);
    assert(tx > 0U);

    printf("[PASS] test_unicast_multicast_communication\n");
    return 0;
}

static int test_otbr_and_troubleshoot(void)
{
    thread_network_formation_t form;

    assert(matter_thread_network_create_iot_mesh(&form) == MTT_OK);
    assert(matter_thread_network_connect_devices(&form) == MTT_OK);
    assert(thread_otbr_operations_lab_run(&form) == MTT_OK);
    assert(thread_mesh_troubleshoot_analyze(&form) == MTT_OK);

    printf("[PASS] test_otbr_and_troubleshoot\n");
    return 0;
}

int main(void)
{
    int failures = 0;
    failures += test_network_creation_and_join();
    failures += test_unicast_multicast_communication();
    failures += test_otbr_and_troubleshoot();
    return (failures == 0) ? 0 : 1;
}
