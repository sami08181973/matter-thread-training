/**
 * @file    matter_cluster_std.c
 * @brief   Standard Matter cluster handlers (On/Off, Level Control, Temperature)
 * @req     MAT-REQ-014
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#include "matter/matter_cluster_std.h"
#include "virtual_hw/vhw_actuator.h"

#include <string.h>

static matter_attribute_t s_on_off_attrs[1];
static matter_attribute_t s_level_attrs[1];
static matter_attribute_t s_temp_attrs[1];

/**
 * @brief   Create and initialize On/Off cluster (0x0006)
 *
 * @param[out] cluster  Cluster structure to populate
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-014
 */
mtt_status_t matter_cluster_on_off_create(matter_cluster_t *cluster)
{
    if (cluster == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    memset(s_on_off_attrs, 0, sizeof(s_on_off_attrs));
    s_on_off_attrs[0].id   = 0x0000U;
    s_on_off_attrs[0].type = MATTER_ATTR_TYPE_BOOL;
    (void)strncpy(s_on_off_attrs[0].name, "OnOff", MATTER_ATTR_NAME_LEN - 1U);
    s_on_off_attrs[0].value.b = false;

    cluster->id          = MATTER_CLUSTER_ID_ON_OFF;
    cluster->name        = "OnOff";
    cluster->attributes  = s_on_off_attrs;
    cluster->attr_count  = 1U;
    return MTT_OK;
}

/**
 * @brief   Handle On/Off cluster commands and update virtual actuator
 *
 * @param[in,out] cluster  On/Off cluster instance
 * @param[in]     cmd      Command ID (On, Off, Toggle)
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-014, MAT-REQ-018
 */
mtt_status_t matter_cluster_on_off_handle_command(matter_cluster_t *cluster,
                                                  matter_command_id_t cmd)
{
    if (cluster == NULL || cluster->attr_count == 0U) {
        return MTT_ERR_INVALID_ARG;
    }

    bool on = cluster->attributes[0].value.b;

    switch (cmd) {
    case MATTER_CMD_ON_OFF_ON:  on = true;  break;
    case MATTER_CMD_ON_OFF_OFF: on = false; break;
    case MATTER_CMD_ON_OFF_TOGGLE: on = !on; break;
    default: return MTT_ERR_CLUSTER;
    }

    cluster->attributes[0].value.b = on;

    vhw_actuator_cmd_t actuator = {
        .type     = VHW_ACTUATOR_RELAY,
        .channel  = 0U,
        .setpoint = on ? 1.0f : 0.0f
    };
    /* Best-effort virtual HW — attribute state is authoritative for data model lab */
    (void)vhw_actuator_execute(&actuator);
    return MTT_OK;
}

/**
 * @brief   Create Level Control cluster (0x0008)
 *
 * @param[out] cluster  Cluster structure to populate
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-014
 */
mtt_status_t matter_cluster_level_control_create(matter_cluster_t *cluster)
{
    if (cluster == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    memset(s_level_attrs, 0, sizeof(s_level_attrs));
    s_level_attrs[0].id   = 0x0000U;
    s_level_attrs[0].type = MATTER_ATTR_TYPE_UINT8;
    (void)strncpy(s_level_attrs[0].name, "CurrentLevel", MATTER_ATTR_NAME_LEN - 1U);

    cluster->id         = MATTER_CLUSTER_ID_LEVEL_CONTROL;
    cluster->name       = "LevelControl";
    cluster->attributes = s_level_attrs;
    cluster->attr_count = 1U;
    return MTT_OK;
}

/**
 * @brief   Create Temperature Measurement cluster (0x0402)
 *
 * @param[out] cluster  Cluster structure to populate
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-014, MAT-REQ-017
 */
mtt_status_t matter_cluster_temp_measurement_create(matter_cluster_t *cluster)
{
    if (cluster == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    memset(s_temp_attrs, 0, sizeof(s_temp_attrs));
    s_temp_attrs[0].id   = 0x0000U;
    s_temp_attrs[0].type = MATTER_ATTR_TYPE_INT16;
    (void)strncpy(s_temp_attrs[0].name, "MeasuredValue", MATTER_ATTR_NAME_LEN - 1U);

    cluster->id         = MATTER_CLUSTER_ID_TEMP_MEASUREMENT;
    cluster->name       = "TemperatureMeasurement";
    cluster->attributes = s_temp_attrs;
    cluster->attr_count = 1U;
    return MTT_OK;
}

/**
 * @brief   Update measured temperature attribute from sensor reading
 *
 * @param[in,out] cluster     Temperature cluster
 * @param[in]     temp_centi  Temperature in 0.01°C units (Matter convention)
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-014, MAT-REQ-017
 */
mtt_status_t matter_cluster_temp_measurement_update(matter_cluster_t *cluster, int16_t temp_centi)
{
    if (cluster == NULL || cluster->attr_count == 0U) {
        return MTT_ERR_INVALID_ARG;
    }

    cluster->attributes[0].value.i16 = temp_centi;
    return MTT_OK;
}
