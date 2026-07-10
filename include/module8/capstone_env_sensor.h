/**
 * @file    capstone_env_sensor.h
 * @brief   Environmental sensor device model (temperature / humidity)
 * @req     MAT-REQ-005, MAT-REQ-014, MAT-REQ-035
 * @module  Module 8
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef CAPSTONE_ENV_SENSOR_H
#define CAPSTONE_ENV_SENSOR_H

#include "matter/matter_data_model.h"

#ifdef __cplusplus
extern "C" {
#endif

#define CAPSTONE_SENSOR_ENDPOINT_ID   1U
#define CAPSTONE_SENSOR_MAX_CLUSTERS  2U

typedef struct {
    matter_node_t     node;
    matter_endpoint_t endpoint;
    matter_cluster_t  clusters[CAPSTONE_SENSOR_MAX_CLUSTERS];
    size_t            cluster_count;
    uint16_t          device_type;
    bool              commissioned;
    int16_t           last_temp_centi;
} capstone_env_sensor_t;

mtt_status_t capstone_env_sensor_design(capstone_env_sensor_t *sensor, uint64_t node_id);
mtt_status_t capstone_env_sensor_read_temperature(capstone_env_sensor_t *sensor, int16_t *temp_centi);
mtt_status_t capstone_env_sensor_update_from_vhw(capstone_env_sensor_t *sensor);
void capstone_env_sensor_print_hierarchy(const capstone_env_sensor_t *sensor);

#ifdef __cplusplus
}
#endif

#endif /* CAPSTONE_ENV_SENSOR_H */
