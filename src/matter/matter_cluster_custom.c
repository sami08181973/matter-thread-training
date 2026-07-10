/**
 * @file    matter_cluster_custom.c
 * @brief   Custom Matter training cluster implementation
 * @req     MAT-REQ-015
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#include "matter/matter_cluster_custom.h"
#include "diagnostics/matter_diagnostics.h"

#include <string.h>

static matter_attribute_t s_custom_attrs[1];
static uint32_t s_event_rollover_count = 0U;

/**
 * @brief   Create custom training cluster (vendor-specific 0xFFF1FC00)
 *
 * @param[out] cluster  Cluster structure to populate
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-015
 */
mtt_status_t matter_cluster_custom_create(matter_cluster_t *cluster)
{
    if (cluster == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    memset(s_custom_attrs, 0, sizeof(s_custom_attrs));
    s_custom_attrs[0].id   = MATTER_CUSTOM_ATTR_TRAINING_COUNTER;
    s_custom_attrs[0].type = MATTER_ATTR_TYPE_UINT32;
    (void)strncpy(s_custom_attrs[0].name, "TrainingCounter", MATTER_ATTR_NAME_LEN - 1U);

    cluster->id         = MATTER_CLUSTER_ID_CUSTOM_TRAINING;
    cluster->name       = "TrainingLab";
    cluster->attributes = s_custom_attrs;
    cluster->attr_count = 1U;
    return MTT_OK;
}

/**
 * @brief   Increment custom training counter attribute
 *
 * @param[in,out] cluster  Custom cluster instance
 *
 * @return  MTT_OK on success; emits rollover Event at UINT32_MAX
 *
 * @req     MAT-REQ-015
 */
mtt_status_t matter_cluster_custom_increment(matter_cluster_t *cluster)
{
    if (cluster == NULL || cluster->attr_count == 0U) {
        return MTT_ERR_INVALID_ARG;
    }

    uint32_t val = cluster->attributes[0].value.u32;
    if (val == UINT32_MAX) {
        cluster->attributes[0].value.u32 = 0U;
        ++s_event_rollover_count;
        MTT_LOG(MTT_LOG_INFO, "MAT-REQ-015", "Custom event CounterRollover (count=%u)",
                s_event_rollover_count);
    } else {
        cluster->attributes[0].value.u32 = val + 1U;
    }

    return MTT_OK;
}

/**
 * @brief   Handle custom cluster commands
 *
 * @param[in,out] cluster  Custom cluster instance
 * @param[in]     cmd      Command identifier
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-015
 */
mtt_status_t matter_cluster_custom_handle_command(matter_cluster_t *cluster,
                                                  matter_command_id_t cmd)
{
    if (cluster == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    if (cmd == MATTER_CUSTOM_CMD_RESET_COUNTER) {
        cluster->attributes[0].value.u32 = 0U;
        MTT_LOG(MTT_LOG_INFO, "MAT-REQ-015", "Training counter reset via Invoke command");
        return MTT_OK;
    }

    return MTT_ERR_CLUSTER;
}
