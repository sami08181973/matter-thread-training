/**
 * @file    capstone_env_sensor.c
 * @brief   Environmental sensor implementation
 * @req     MAT-REQ-005, MAT-REQ-014, MAT-REQ-035
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module8/capstone_env_sensor.h"

#include "matter/matter_cluster_std.h"
#include "matter/matter_interaction.h"
#include "virtual_hw/vhw_sensor.h"

#include <stdio.h>

mtt_status_t capstone_env_sensor_design(capstone_env_sensor_t *sensor, uint64_t node_id)
{
    mtt_status_t st;

    if (sensor == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    for (size_t i = 0U; i < CAPSTONE_SENSOR_MAX_CLUSTERS; ++i) {
        sensor->clusters[i] = (matter_cluster_t){0};
    }
    sensor->cluster_count   = 0U;
    sensor->device_type     = 0x0302U; /* Temperature Sensor */
    sensor->commissioned    = false;
    sensor->last_temp_centi = 2200;    /* 22.00 °C default */

    st = matter_node_init(&sensor->node, node_id);
    if (st != MTT_OK) {
        return st;
    }

    st = matter_cluster_temp_measurement_create(&sensor->clusters[sensor->cluster_count]);
    if (st != MTT_OK) {
        return st;
    }
    sensor->cluster_count++;

    sensor->endpoint.id            = CAPSTONE_SENSOR_ENDPOINT_ID;
    sensor->endpoint.device_type     = sensor->device_type;
    sensor->endpoint.clusters        = sensor->clusters;
    sensor->endpoint.cluster_count   = sensor->cluster_count;

    st = matter_node_add_endpoint(&sensor->node, &sensor->endpoint);
    if (st != MTT_OK) {
        return st;
    }

    return matter_cluster_temp_measurement_update(&sensor->clusters[0],
                                                  sensor->last_temp_centi);
}

mtt_status_t capstone_env_sensor_read_temperature(capstone_env_sensor_t *sensor,
                                                  int16_t *temp_centi)
{
    if (sensor == NULL || temp_centi == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    return matter_interaction_read_attribute(&sensor->node, CAPSTONE_SENSOR_ENDPOINT_ID,
                                             MATTER_CLUSTER_ID_TEMP_MEASUREMENT,
                                             0x0000U, temp_centi);
}

mtt_status_t capstone_env_sensor_update_from_vhw(capstone_env_sensor_t *sensor)
{
    vhw_sensor_reading_t reading;
    mtt_status_t st;

    if (sensor == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    st = vhw_sensor_read(VHW_SENSOR_TEMPERATURE, &reading);
    if (st != MTT_OK) {
        return st;
    }

    sensor->last_temp_centi = (int16_t)(reading.value * 100.0f);
    return matter_cluster_temp_measurement_update(&sensor->clusters[0],
                                                  sensor->last_temp_centi);
}

void capstone_env_sensor_print_hierarchy(const capstone_env_sensor_t *sensor)
{
    if (sensor == NULL) {
        return;
    }

    printf("  Node 0x%016llX — Environmental Sensor\n",
           (unsigned long long)sensor->node.node_id);
    printf("    Endpoint %u — Temperature Measurement cluster\n",
           (unsigned)CAPSTONE_SENSOR_ENDPOINT_ID);
    printf("    Last reading: %d.%02d °C\n",
           (int)(sensor->last_temp_centi / 100),
           (int)(sensor->last_temp_centi % 100));
}
