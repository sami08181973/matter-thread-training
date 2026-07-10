/**
 * @file    matter_custom_capability.c
 * @brief   Custom device capability lab implementation
 * @req     MAT-REQ-015, MAT-REQ-007
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module4/matter_custom_capability.h"

#include "matter/matter_cluster_custom.h"
#include "matter/matter_interaction.h"

#include <stdio.h>

mtt_status_t matter_custom_capability_increment(matter_extended_app_t *app)
{
    matter_cluster_t *custom = NULL;
    mtt_status_t st;

    if (app == NULL || !app->custom_capability_enabled) {
        return MTT_ERR_INVALID_ARG;
    }

    st = matter_node_find_cluster(&app->node, MATTER_EXTENDED_ENDPOINT_ID,
                                  MATTER_CLUSTER_ID_CUSTOM_TRAINING, &custom);
    if (st != MTT_OK || custom == NULL) {
        return MTT_ERR_CLUSTER;
    }

    return matter_cluster_custom_increment(custom);
}

mtt_status_t matter_custom_capability_reset(matter_extended_app_t *app)
{
    if (app == NULL || !app->custom_capability_enabled) {
        return MTT_ERR_INVALID_ARG;
    }

    return matter_interaction_invoke_command(&app->node, MATTER_EXTENDED_ENDPOINT_ID,
                                           MATTER_CLUSTER_ID_CUSTOM_TRAINING,
                                           MATTER_CUSTOM_CMD_RESET_COUNTER,
                                           NULL, 0U);
}

mtt_status_t matter_custom_capability_read_counter(const matter_extended_app_t *app,
                                                   uint32_t *counter)
{
    if (app == NULL || counter == NULL || !app->custom_capability_enabled) {
        return MTT_ERR_INVALID_ARG;
    }

    return matter_interaction_read_attribute((matter_node_t *)&app->node,
                                           MATTER_EXTENDED_ENDPOINT_ID,
                                           MATTER_CLUSTER_ID_CUSTOM_TRAINING,
                                           MATTER_CUSTOM_ATTR_TRAINING_COUNTER,
                                           counter);
}

mtt_status_t matter_custom_capability_lab_run(matter_extended_app_t *app)
{
    uint32_t counter = 0U;
    mtt_status_t st;

    if (app == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    printf("\n=== Custom Cluster Lab (MAT-REQ-015) ===\n");

    st = matter_extended_app_enable_custom_capability(app);
    if (st != MTT_OK) {
        return st;
    }

    for (int i = 0; i < 3; ++i) {
        st = matter_custom_capability_increment(app);
        if (st != MTT_OK) {
            return st;
        }
    }

    st = matter_custom_capability_read_counter(app, &counter);
    if (st != MTT_OK) {
        return st;
    }
    printf("[OK] Read TrainingCounter attribute = %u\n", (unsigned)counter);

    st = matter_custom_capability_reset(app);
    if (st != MTT_OK) {
        return st;
    }

    st = matter_custom_capability_read_counter(app, &counter);
    if (st != MTT_OK || counter != 0U) {
        return (st != MTT_OK) ? st : MTT_ERR_CLUSTER;
    }
    printf("[OK] Invoke ResetCounter — TrainingCounter = 0\n");
    printf("[OK] Custom device capability extension complete\n");
    return MTT_OK;
}
