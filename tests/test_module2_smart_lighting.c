/**
 * @file    test_module2_smart_lighting.c
 * @brief   Unit tests for Module 2 — Smart Lighting Matter architecture
 * @req     MAT-REQ-005, MAT-REQ-006, MAT-REQ-007, MAT-REQ-014
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module2/smart_lighting_system.h"
#include "module2/matter_transport_select.h"
#include "matter/matter_data_model.h"

#include <stdio.h>
#include <assert.h>

/**
 * @brief   Test smart lighting node hierarchy (node, endpoint, clusters)
 */
static int test_smart_lighting_hierarchy(void)
{
    smart_lighting_system_t sys;
    matter_transport_choice_t choice;
    matter_transport_profile_t profile = { true, false, false };

    assert(matter_transport_select(&profile, &choice) == MTT_OK);
    assert(smart_lighting_system_design(&sys, 0xDEADBEEFULL, choice.operational) == MTT_OK);
    assert(sys.node.endpoint_count == 1U);
    assert(sys.endpoint.cluster_count >= 2U);
    assert(sys.device_type == MATTER_DEVICE_TYPE_DIMMABLE_LIGHT);

    matter_cluster_t *on_off = NULL;
    assert(matter_node_find_cluster(&sys.node, SMART_LIGHT_ENDPOINT_ID,
                                    MATTER_CLUSTER_ID_ON_OFF, &on_off) == MTT_OK);

    printf("[PASS] test_smart_lighting_hierarchy\n");
    return 0;
}

/**
 * @brief   Test attribute model — level write updates On/Off state
 */
static int test_smart_lighting_level_attribute(void)
{
    smart_lighting_system_t sys;
    assert(smart_lighting_system_design(&sys, 0x1234ULL, MATTER_TRANSPORT_THREAD) == MTT_OK);

    assert(smart_lighting_set_level(&sys, 128U) == MTT_OK);

    matter_cluster_t *on_off = NULL;
    assert(matter_node_find_cluster(&sys.node, SMART_LIGHT_ENDPOINT_ID,
                                    MATTER_CLUSTER_ID_ON_OFF, &on_off) == MTT_OK);
    assert(on_off->attributes[0].value.b == true);

    assert(smart_lighting_set_level(&sys, 0U) == MTT_OK);
    assert(on_off->attributes[0].value.b == false);

    printf("[PASS] test_smart_lighting_level_attribute\n");
    return 0;
}

/**
 * @brief   Test transport selection for battery vs mains profiles
 */
static int test_transport_selection(void)
{
    matter_transport_choice_t choice;

    matter_transport_profile_t battery = { false, true, false };
    assert(matter_transport_select(&battery, &choice) == MTT_OK);
    assert(choice.operational == MATTER_TRANSPORT_THREAD);

    matter_transport_profile_t wifi_color = { true, false, true };
    assert(matter_transport_select(&wifi_color, &choice) == MTT_OK);
    assert(choice.operational == MATTER_TRANSPORT_WIFI);

    printf("[PASS] test_transport_selection\n");
    return 0;
}

int main(void)
{
    int failures = 0;
    failures += test_smart_lighting_hierarchy();
    failures += test_smart_lighting_level_attribute();
    failures += test_transport_selection();
    return failures;
}
