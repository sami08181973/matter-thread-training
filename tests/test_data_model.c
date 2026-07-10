/**
 * @file    test_data_model.c
 * @brief   Unit tests for Matter data model (Nodes, Endpoints, Clusters)
 * @req     MAT-REQ-005, MAT-REQ-006

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#include "matter/matter_data_model.h"
#include "matter/matter_cluster_std.h"

#include <stdio.h>
#include <assert.h>

/**
 * @brief   Test node initialization and cluster lookup
 *
 * @return  0 on success, 1 on failure
 */
static int test_node_and_cluster_lookup(void)
{
    matter_node_t node;
    assert(matter_node_init(&node, 0x1234ULL) == MTT_OK);

    matter_cluster_t cluster;
    assert(matter_cluster_on_off_create(&cluster) == MTT_OK);

    matter_endpoint_t ep = {
        .id = 1U, .device_type = 0x0100U,
        .clusters = &cluster, .cluster_count = 1U
    };
    assert(matter_node_add_endpoint(&node, &ep) == MTT_OK);

    matter_cluster_t *found = NULL;
    assert(matter_node_find_cluster(&node, 1U, MATTER_CLUSTER_ID_ON_OFF, &found) == MTT_OK);
    assert(found != NULL);

    bool on = true;
    assert(matter_attribute_set(&found->attributes[0], &on, MATTER_ATTR_TYPE_BOOL) == MTT_OK);

    printf("[PASS] test_node_and_cluster_lookup\n");
    return 0;
}

int main(void)
{
    return test_node_and_cluster_lookup();
}
